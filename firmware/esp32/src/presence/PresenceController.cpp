#include "PresenceController.h"

namespace nexus {
namespace presence {

Controller::Controller()
    : state_(State::Absent),
      hasValidSample_(false),
      lastValidSampleMs_(0),
      candidateSinceMs_(0),
      clearSinceMs_(0),
      lastDistanceCm_(0) {}

bool Controller::elapsed(uint32_t nowMs, uint32_t sinceMs,
                         uint32_t durationMs) {
  return static_cast<uint32_t>(nowMs - sinceMs) >= durationMs;
}

Transition Controller::update(const RadarObservation& observation,
                              uint32_t nowMs) {
  if (!observation.valid) {
    // A corrupt, partial or missing frame is not evidence that the room is empty.
    return Transition::None;
  }

  hasValidSample_ = true;
  lastValidSampleMs_ = nowMs;
  if (observation.distanceCm > 0) {
    lastDistanceCm_ = observation.distanceCm;
  }

  if (observation.targetPresent) {
    switch (state_) {
      case State::Absent:
        state_ = State::Candidate;
        candidateSinceMs_ = nowMs;
        break;
      case State::Candidate:
        if (elapsed(nowMs, candidateSinceMs_, kConfirmMs)) {
          state_ = State::Present;
          return Transition::Detected;
        }
        break;
      case State::Present:
        break;
      case State::Clearing:
        // Presence returned during the clear grace period.
        state_ = State::Present;
        break;
    }
    return Transition::None;
  }

  switch (state_) {
    case State::Absent:
      break;
    case State::Candidate:
      // A short/unconfirmed detection is discarded without emitting an event.
      state_ = State::Absent;
      break;
    case State::Present:
      state_ = State::Clearing;
      clearSinceMs_ = nowMs;
      break;
    case State::Clearing:
      if (elapsed(nowMs, clearSinceMs_, kClearMs)) {
        state_ = State::Absent;
        return Transition::Cleared;
      }
      break;
  }

  return Transition::None;
}

State Controller::state() const { return state_; }

bool Controller::isPresent() const {
  return state_ == State::Present || state_ == State::Clearing;
}

bool Controller::hasValidSample() const { return hasValidSample_; }

bool Controller::isSensorHealthy(uint32_t nowMs) const {
  return hasValidSample_ &&
         !elapsed(nowMs, lastValidSampleMs_, kSampleStaleMs + 1);
}

uint16_t Controller::lastDistanceCm() const { return lastDistanceCm_; }

}  // namespace presence
}  // namespace nexus
