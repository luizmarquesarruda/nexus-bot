#pragma once

#include <stdint.h>

namespace nexus {
namespace presence {

enum class State : uint8_t {
  Absent,
  Candidate,
  Present,
  Clearing
};

enum class Transition : uint8_t {
  None,
  Detected,
  Cleared
};

// Normalized observation produced by the HLK-LD2410C transport/parser.
// The hardware parser must set valid=true only after a complete, validated frame.
struct RadarObservation {
  bool valid;
  bool targetPresent;
  uint16_t distanceCm;
};

class Controller {
 public:
  // Initial software debounce values. Tune only after tests with the mounted radar.
  static const uint32_t kConfirmMs = 600;
  static const uint32_t kClearMs = 2500;
  static const uint32_t kSampleStaleMs = 1500;

  Controller();

  // Call from the main loop/task with a monotonic millisecond clock.
  // Invalid/incomplete frames never count as absence.
  Transition update(const RadarObservation& observation, uint32_t nowMs);

  State state() const;
  bool isPresent() const;
  bool hasValidSample() const;
  bool isSensorHealthy(uint32_t nowMs) const;
  uint16_t lastDistanceCm() const;

 private:
  static bool elapsed(uint32_t nowMs, uint32_t sinceMs, uint32_t durationMs);

  State state_;
  bool hasValidSample_;
  uint32_t lastValidSampleMs_;
  uint32_t candidateSinceMs_;
  uint32_t clearSinceMs_;
  uint16_t lastDistanceCm_;
};

}  // namespace presence
}  // namespace nexus
