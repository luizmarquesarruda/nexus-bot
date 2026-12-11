#include "InteractionController.h"

namespace nexus {
namespace interaction {
namespace {

Priority requiredPriority(EventType type) {
  switch (type) {
    case EventType::BootComplete:
    case EventType::SystemReady:
      return Priority::Low;
    case EventType::NfcCheckpoint:
      return Priority::Medium;
    case EventType::ObstacleDetected:
    case EventType::BatteryLow:
    case EventType::PeripheralFault:
      return Priority::High;
    case EventType::EmergencyActivated:
      return Priority::Critical;
  }
  return static_cast<Priority>(0);
}

}  // namespace

Controller::Controller(BuzzerOutput& output)
    : output_(output),
      dedupeWriteIndex_(0),
      muted_(false),
      active_(false),
      activeStep_(0),
      stepDeadlineMs_(0) {
  for (size_t i = 0; i < kQueueCapacity; ++i) {
    queue_[i].occupied = false;
  }
  for (size_t i = 0; i < kDedupeCapacity; ++i) {
    dedupe_[i].occupied = false;
  }
  activeEvent_.type = EventType::SystemReady;
  activeEvent_.source = EventSource::System;
  activeEvent_.timestampMs = 0;
  activeEvent_.ttlMs = 0;
  activeEvent_.correlationId = 0;
  activeEvent_.priority = Priority::Low;
  activePattern_.steps = 0;
  activePattern_.count = 0;
  output_.silence();
}

bool Controller::isKnownEvent(EventType type) {
  switch (type) {
    case EventType::BootComplete:
    case EventType::SystemReady:
    case EventType::NfcCheckpoint:
    case EventType::ObstacleDetected:
    case EventType::BatteryLow:
    case EventType::PeripheralFault:
    case EventType::EmergencyActivated:
      return true;
  }
  return false;
}

bool Controller::isKnownSource(EventSource source) {
  switch (source) {
    case EventSource::System:
    case EventSource::Navigation:
    case EventSource::Nfc:
    case EventSource::Safety:
    case EventSource::Power:
    case EventSource::Diagnostics:
      return true;
  }
  return false;
}

bool Controller::sourceMatchesEvent(EventSource source, EventType type) {
  switch (type) {
    case EventType::BootComplete:
    case EventType::SystemReady:
      return source == EventSource::System;
    case EventType::NfcCheckpoint:
      return source == EventSource::Nfc;
    case EventType::ObstacleDetected:
    case EventType::EmergencyActivated:
      return source == EventSource::Safety;
    case EventType::BatteryLow:
      return source == EventSource::Power;
    case EventType::PeripheralFault:
      return source == EventSource::Diagnostics;
  }
  return false;
}

bool Controller::isValidPriority(Priority priority) {
  return priority == Priority::Low || priority == Priority::Medium ||
         priority == Priority::High || priority == Priority::Critical;
}

bool Controller::isExpired(const Event& event, uint32_t nowMs) {
  if (event.ttlMs == 0 || event.ttlMs > 60000) {
    return true;
  }
  const int32_t age = static_cast<int32_t>(nowMs - event.timestampMs);
  if (age < 0) {
    return true;  // Reject timestamps that appear to be in the future.
  }
  return static_cast<uint32_t>(age) > event.ttlMs;
}

bool Controller::isHigher(Priority lhs, Priority rhs) {
  return static_cast<uint8_t>(lhs) > static_cast<uint8_t>(rhs);
}

Controller::Pattern Controller::patternFor(EventType type) {
  static const Step boot[] = {{1500, 80}, {0, 60}, {1900, 100}};
  static const Step ready[] = {{1800, 90}};
  static const Step nfc[] = {{1350, 70}, {0, 60}, {2100, 100}};
  static const Step obstacle[] = {{900, 90}, {0, 130}, {900, 90}};
  static const Step battery[] = {
      {700, 120}, {0, 100}, {700, 120}, {0, 100}, {700, 180}};
  static const Step fault[] = {
      {600, 100}, {0, 100}, {600, 100}, {0, 100}, {600, 100}};
  static const Step emergency[] = {
      {1200, 150}, {0, 70}, {1200, 150}, {0, 70}, {1200, 150}};
  switch (type) {
    case EventType::BootComplete:
      return Pattern{boot, static_cast<uint8_t>(sizeof(boot) / sizeof(boot[0]))};
    case EventType::SystemReady:
      return Pattern{ready, static_cast<uint8_t>(sizeof(ready) / sizeof(ready[0]))};
    case EventType::NfcCheckpoint:
      return Pattern{nfc, static_cast<uint8_t>(sizeof(nfc) / sizeof(nfc[0]))};
    case EventType::ObstacleDetected:
      return Pattern{obstacle, static_cast<uint8_t>(sizeof(obstacle) / sizeof(obstacle[0]))};
    case EventType::BatteryLow:
      return Pattern{battery, static_cast<uint8_t>(sizeof(battery) / sizeof(battery[0]))};
    case EventType::PeripheralFault:
      return Pattern{fault, static_cast<uint8_t>(sizeof(fault) / sizeof(fault[0]))};
    case EventType::EmergencyActivated:
      return Pattern{emergency, static_cast<uint8_t>(sizeof(emergency) / sizeof(emergency[0]))};
  }
  return Pattern{0, 0};
}

bool Controller::wasRecentlySeen(const Event& event, uint32_t nowMs) const {
  if (event.correlationId == 0) {
    return false;
  }
  for (size_t i = 0; i < kDedupeCapacity; ++i) {
    if (!dedupe_[i].occupied || dedupe_[i].type != event.type ||
        dedupe_[i].correlationId != event.correlationId) {
      continue;
    }
    const uint32_t age = nowMs - dedupe_[i].seenAtMs;
    if (age <= kDedupeWindowMs) {
      return true;
    }
  }
  return false;
}

void Controller::remember(const Event& event, uint32_t nowMs) {
  if (event.correlationId == 0) {
    return;
  }
  DedupeEntry& entry = dedupe_[dedupeWriteIndex_];
  entry.type = event.type;
  entry.correlationId = event.correlationId;
  entry.seenAtMs = nowMs;
  entry.occupied = true;
  dedupeWriteIndex_ = (dedupeWriteIndex_ + 1) % kDedupeCapacity;
}

bool Controller::enqueue(const Event& event) {
  for (size_t i = 0; i < kQueueCapacity; ++i) {
    if (!queue_[i].occupied) {
      queue_[i].event = event;
      queue_[i].occupied = true;
      return true;
    }
  }

  size_t lowestIndex = kQueueCapacity;
  Priority lowestPriority = Priority::Critical;
  for (size_t i = 0; i < kQueueCapacity; ++i) {
    if (lowestIndex == kQueueCapacity ||
        isHigher(lowestPriority, queue_[i].event.priority)) {
      lowestIndex = i;
      lowestPriority = queue_[i].event.priority;
    }
  }

  if (lowestIndex == kQueueCapacity ||
      !isHigher(event.priority, lowestPriority)) {
    return false;
  }

  queue_[lowestIndex].event = event;
  return true;
}

bool Controller::dequeue(Event& event) {
  size_t bestIndex = kQueueCapacity;
  for (size_t i = 0; i < kQueueCapacity; ++i) {
    if (!queue_[i].occupied) {
      continue;
    }
    if (bestIndex == kQueueCapacity ||
        isHigher(queue_[i].event.priority, queue_[bestIndex].event.priority)) {
      bestIndex = i;
    }
  }
  if (bestIndex == kQueueCapacity) {
    return false;
  }
  event = queue_[bestIndex].event;
  queue_[bestIndex].occupied = false;
  return true;
}

PostResult Controller::post(const Event& event, uint32_t nowMs) {
  if (!isKnownEvent(event.type) || !isKnownSource(event.source) ||
      !sourceMatchesEvent(event.source, event.type) ||
      !isValidPriority(event.priority) ||
      event.priority != requiredPriority(event.type)) {
    return PostResult::Invalid;
  }
  if (isExpired(event, nowMs)) {
    return PostResult::Expired;
  }
  if (muted_ && event.priority != Priority::Critical) {
    return PostResult::Muted;
  }
  if (wasRecentlySeen(event, nowMs)) {
    return PostResult::Duplicate;
  }
  if (!enqueue(event)) {
    return PostResult::QueueFull;
  }
  remember(event, nowMs);
  return PostResult::Accepted;
}

void Controller::startStep(uint32_t nowMs) {
  if (!active_ || activeStep_ >= activePattern_.count) {
    stopActive();
    return;
  }
  const Step& step = activePattern_.steps[activeStep_];
  if (step.frequencyHz == 0) {
    output_.silence();
  } else {
    output_.tone(step.frequencyHz);
  }
  stepDeadlineMs_ = nowMs + step.durationMs;
}

void Controller::startNext(uint32_t nowMs) {
  Event next;
  while (dequeue(next)) {
    if (isExpired(next, nowMs)) {
      continue;
    }
    if (muted_ && next.priority != Priority::Critical) {
      continue;
    }
    activeEvent_ = next;
    activePattern_ = patternFor(next.type);
    activeStep_ = 0;
    active_ = activePattern_.steps != 0 && activePattern_.count > 0;
    if (active_) {
      startStep(nowMs);
      return;
    }
  }
  stopActive();
}

void Controller::stopActive() {
  active_ = false;
  activeStep_ = 0;
  activePattern_.steps = 0;
  activePattern_.count = 0;
  output_.silence();
}

void Controller::tick(uint32_t nowMs) {
  if (active_) {
    bool higherWaiting = false;
    for (size_t i = 0; i < kQueueCapacity; ++i) {
      if (queue_[i].occupied && !isExpired(queue_[i].event, nowMs) &&
          isHigher(queue_[i].event.priority, activeEvent_.priority)) {
        higherWaiting = true;
        break;
      }
    }
    if (higherWaiting) {
      stopActive();
      startNext(nowMs);
      return;
    }

    if (static_cast<int32_t>(nowMs - stepDeadlineMs_) >= 0) {
      ++activeStep_;
      if (activeStep_ >= activePattern_.count) {
        stopActive();
      } else {
        startStep(nowMs);
      }
    }
  }

  if (!active_) {
    startNext(nowMs);
  }
}

void Controller::setMuted(bool muted) {
  muted_ = muted;
  if (!muted_) {
    return;
  }

  if (active_ && activeEvent_.priority != Priority::Critical) {
    stopActive();
  }

  // Muting discards queued non-critical feedback instead of replaying it
  // later if the user unmutes before the next tick.
  for (size_t i = 0; i < kQueueCapacity; ++i) {
    if (queue_[i].occupied &&
        queue_[i].event.priority != Priority::Critical) {
      queue_[i].occupied = false;
    }
  }
}

bool Controller::isMuted() const { return muted_; }
bool Controller::isPlaying() const { return active_; }

size_t Controller::queuedCount() const {
  size_t count = 0;
  for (size_t i = 0; i < kQueueCapacity; ++i) {
    if (queue_[i].occupied) {
      ++count;
    }
  }
  return count;
}

}  // namespace interaction
}  // namespace nexus
