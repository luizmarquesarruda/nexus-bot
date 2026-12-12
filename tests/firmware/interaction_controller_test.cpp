#include "../../firmware/esp32/src/interaction/InteractionController.h"

#include <assert.h>
#include <stdint.h>

using namespace nexus::interaction;

class FakeBuzzer : public BuzzerOutput {
 public:
  FakeBuzzer() : frequency(0), toneCalls(0), silenceCalls(0) {}
  void tone(uint16_t value) override {
    frequency = value;
    ++toneCalls;
  }
  void silence() override {
    frequency = 0;
    ++silenceCalls;
  }
  uint16_t frequency;
  unsigned toneCalls;
  unsigned silenceCalls;
};

static Event makeEvent(EventType type, EventSource source, Priority priority,
                       uint32_t now, uint32_t correlation = 0,
                       uint32_t ttl = 5000) {
  Event event = {type, source, now, ttl, correlation, priority};
  return event;
}

static void testReadyPatternIsNonBlocking() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);
  assert(controller.post(makeEvent(EventType::SystemReady, EventSource::System,
                                   Priority::Low, 100), 100) == PostResult::Accepted);
  controller.tick(100);
  assert(controller.isPlaying());
  assert(buzzer.frequency == 1800);
  controller.tick(189);
  assert(controller.isPlaying());
  controller.tick(190);
  assert(!controller.isPlaying());
  assert(buzzer.frequency == 0);
}

static void testExpiryAndFutureTimestamp() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);
  assert(controller.post(makeEvent(EventType::SystemReady, EventSource::System,
                                   Priority::Low, 10, 1, 20), 31) == PostResult::Expired);
  assert(controller.post(makeEvent(EventType::SystemReady, EventSource::System,
                                   Priority::Low, 40, 2), 39) == PostResult::Expired);
}

static void testDeduplicationWindow() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);
  Event event = makeEvent(EventType::NfcCheckpoint, EventSource::Nfc,
                          Priority::Medium, 100, 77);
  assert(controller.post(event, 100) == PostResult::Accepted);
  event.timestampMs = 110;
  assert(controller.post(event, 110) == PostResult::Duplicate);
  event.timestampMs = 1700;
  assert(controller.post(event, 1700) == PostResult::Accepted);
}

static void testHighPriorityPreemptsLowPriority() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);
  assert(controller.post(makeEvent(EventType::SystemReady, EventSource::System,
                                   Priority::Low, 0), 0) == PostResult::Accepted);
  controller.tick(0);
  assert(buzzer.frequency == 1800);
  assert(controller.post(makeEvent(EventType::ObstacleDetected, EventSource::Safety,
                                   Priority::High, 10), 10) == PostResult::Accepted);
  controller.tick(10);
  assert(buzzer.frequency == 900);
}

static void testExpiredHighPriorityDoesNotPreempt() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);
  assert(controller.post(makeEvent(EventType::SystemReady, EventSource::System,
                                   Priority::Low, 0), 0) == PostResult::Accepted);
  controller.tick(0);
  assert(buzzer.frequency == 1800);
  assert(controller.post(makeEvent(EventType::EmergencyActivated, EventSource::Safety,
                                   Priority::Critical, 1, 91, 10), 1) ==
         PostResult::Accepted);
  controller.tick(12);
  assert(buzzer.frequency == 1800);
  assert(controller.isPlaying());
}

static void testQueueOverflowKeepsHigherPriority() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);
  for (uint32_t i = 1; i <= Controller::kQueueCapacity; ++i) {
    assert(controller.post(makeEvent(EventType::SystemReady, EventSource::System,
                                     Priority::Low, i, i), i) == PostResult::Accepted);
  }
  assert(controller.queuedCount() == Controller::kQueueCapacity);
  assert(controller.post(makeEvent(EventType::SystemReady, EventSource::System,
                                   Priority::Low, 20, 20), 20) == PostResult::QueueFull);
  assert(controller.post(makeEvent(EventType::EmergencyActivated, EventSource::Safety,
                                   Priority::Critical, 21, 21), 21) == PostResult::Accepted);
  assert(controller.queuedCount() == Controller::kQueueCapacity);
  controller.tick(21);
  assert(buzzer.frequency == 1200);
}

static void testMuteDoesNotSuppressEmergency() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);
  controller.setMuted(true);
  assert(controller.post(makeEvent(EventType::BatteryLow, EventSource::Power,
                                   Priority::High, 0), 0) == PostResult::Muted);
  assert(controller.post(makeEvent(EventType::EmergencyActivated, EventSource::Safety,
                                   Priority::Critical, 1), 1) == PostResult::Accepted);
  controller.tick(1);
  assert(buzzer.frequency == 1200);
}

static void testMuteDiscardsQueuedNonCriticalAndPreservesCritical() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);

  assert(controller.post(makeEvent(EventType::SystemReady, EventSource::System,
                                   Priority::Low, 0, 11), 0) == PostResult::Accepted);
  assert(controller.post(makeEvent(EventType::EmergencyActivated, EventSource::Safety,
                                   Priority::Critical, 1, 12), 1) == PostResult::Accepted);
  assert(controller.queuedCount() == 2);

  controller.setMuted(true);
  assert(controller.queuedCount() == 1);
  controller.setMuted(false);
  controller.tick(2);

  assert(buzzer.frequency == 1200);
  assert(controller.isPlaying());
}

static void testInvalidSourceAndPriorityAreRejected() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);
  assert(controller.post(makeEvent(EventType::BatteryLow, EventSource::Nfc,
                                   Priority::High, 0), 0) == PostResult::Invalid);
  assert(controller.post(makeEvent(EventType::EmergencyActivated, EventSource::Safety,
                                   Priority::High, 0), 0) == PostResult::Invalid);
}

static void testClockWraparound() {
  FakeBuzzer buzzer;
  Controller controller(buzzer);
  const uint32_t start = 0xFFFFFFF0u;
  assert(controller.post(makeEvent(EventType::SystemReady, EventSource::System,
                                   Priority::Low, start, 0, 100), 0x00000010u) ==
         PostResult::Accepted);
  controller.tick(0x00000010u);
  assert(buzzer.frequency == 1800);
}

int main() {
  testReadyPatternIsNonBlocking();
  testExpiryAndFutureTimestamp();
  testDeduplicationWindow();
  testHighPriorityPreemptsLowPriority();
  testExpiredHighPriorityDoesNotPreempt();
  testQueueOverflowKeepsHigherPriority();
  testMuteDoesNotSuppressEmergency();
  testMuteDiscardsQueuedNonCriticalAndPreservesCritical();
  testInvalidSourceAndPriorityAreRejected();
  testClockWraparound();
  return 0;
}
