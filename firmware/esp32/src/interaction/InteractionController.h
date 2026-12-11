#pragma once

#include <stddef.h>
#include <stdint.h>

namespace nexus {
namespace interaction {

enum class EventType : uint8_t {
  BootComplete,
  SystemReady,
  NfcCheckpoint,
  ObstacleDetected,
  BatteryLow,
  PeripheralFault,
  EmergencyActivated
};

enum class EventSource : uint8_t {
  System,
  Navigation,
  Nfc,
  Safety,
  Power,
  Diagnostics
};

enum class Priority : uint8_t {
  Low = 1,
  Medium = 2,
  High = 3,
  Critical = 4
};

enum class PostResult : uint8_t {
  Accepted,
  Invalid,
  Expired,
  Duplicate,
  Muted,
  QueueFull
};

class BuzzerOutput {
 public:
  virtual ~BuzzerOutput() {}
  virtual void tone(uint16_t frequencyHz) = 0;
  virtual void silence() = 0;
};

struct Event {
  EventType type;
  EventSource source;
  uint32_t timestampMs;
  uint32_t ttlMs;
  uint32_t correlationId;  // 0 disables correlation-based deduplication.
  Priority priority;
};

class Controller {
 public:
  static const size_t kQueueCapacity = 8;
  static const size_t kDedupeCapacity = 8;
  static const uint32_t kDedupeWindowMs = 1500;

  explicit Controller(BuzzerOutput& output);

  // timestampMs must use the same monotonic millisecond clock as tick().
  PostResult post(const Event& event, uint32_t nowMs);
  void tick(uint32_t nowMs);
  void setMuted(bool muted);
  bool isMuted() const;
  bool isPlaying() const;
  size_t queuedCount() const;

 private:
  struct Step {
    uint16_t frequencyHz;
    uint16_t durationMs;
  };

  struct Pattern {
    const Step* steps;
    uint8_t count;
  };

  struct QueuedEvent {
    Event event;
    bool occupied;
  };

  struct DedupeEntry {
    EventType type;
    uint32_t correlationId;
    uint32_t seenAtMs;
    bool occupied;
  };

  static bool isKnownEvent(EventType type);
  static bool isKnownSource(EventSource source);
  static bool sourceMatchesEvent(EventSource source, EventType type);
  static bool isValidPriority(Priority priority);
  static bool isExpired(const Event& event, uint32_t nowMs);
  static bool isHigher(Priority lhs, Priority rhs);
  static Pattern patternFor(EventType type);
  static bool sameKey(const Event& lhs, const Event& rhs);

  bool wasRecentlySeen(const Event& event, uint32_t nowMs) const;
  void remember(const Event& event, uint32_t nowMs);
  bool enqueue(const Event& event);
  bool dequeue(Event& event);
  void startNext(uint32_t nowMs);
  void stopActive();
  void startStep(uint32_t nowMs);

  BuzzerOutput& output_;
  QueuedEvent queue_[kQueueCapacity];
  DedupeEntry dedupe_[kDedupeCapacity];
  size_t dedupeWriteIndex_;
  bool muted_;
  bool active_;
  Event activeEvent_;
  Pattern activePattern_;
  uint8_t activeStep_;
  uint32_t stepDeadlineMs_;
};

}  // namespace interaction
}  // namespace nexus
