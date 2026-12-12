#include "../../firmware/esp32/src/presence/PresenceController.h"

#include <assert.h>
#include <stdint.h>

using namespace nexus::presence;

static RadarObservation sample(bool valid, bool present, uint16_t distanceCm) {
  RadarObservation observation = {valid, present, distanceCm};
  return observation;
}

static void testRequiresStablePresenceBeforeDetecting() {
  Controller controller;
  assert(controller.update(sample(true, true, 180), 100) == Transition::None);
  assert(controller.state() == State::Candidate);
  assert(controller.update(sample(true, true, 180), 699) == Transition::None);
  assert(controller.update(sample(true, true, 180), 700) == Transition::Detected);
  assert(controller.state() == State::Present);
  assert(controller.isPresent());
}

static void testTransientDetectionDoesNotTrigger() {
  Controller controller;
  controller.update(sample(true, true, 100), 100);
  assert(controller.update(sample(true, false, 0), 250) == Transition::None);
  assert(controller.state() == State::Absent);
}

static void testAbsenceUsesGracePeriod() {
  Controller controller;
  controller.update(sample(true, true, 200), 100);
  assert(controller.update(sample(true, true, 200), 700) == Transition::Detected);
  assert(controller.update(sample(true, false, 0), 800) == Transition::None);
  assert(controller.state() == State::Clearing);
  assert(controller.isPresent());
  assert(controller.update(sample(true, false, 0), 3299) == Transition::None);
  assert(controller.update(sample(true, false, 0), 3300) == Transition::Cleared);
  assert(controller.state() == State::Absent);
}

static void testPresenceReturningCancelsClear() {
  Controller controller;
  controller.update(sample(true, true, 200), 100);
  controller.update(sample(true, true, 200), 700);
  assert(controller.update(sample(true, false, 0), 800) == Transition::None);
  assert(controller.update(sample(true, true, 190), 1200) == Transition::None);
  assert(controller.state() == State::Present);
  assert(controller.isPresent());
}

static void testInvalidFrameNeverMeansRoomIsEmpty() {
  Controller controller;
  controller.update(sample(true, true, 200), 100);
  controller.update(sample(true, true, 200), 700);
  assert(controller.state() == State::Present);
  assert(controller.update(sample(false, false, 0), 900) == Transition::None);
  assert(controller.state() == State::Present);
  assert(controller.isPresent());
}

static void testSensorStaleIsReportedSeparatelyFromPresence() {
  Controller controller;
  assert(!controller.isSensorHealthy(0));
  controller.update(sample(true, true, 200), 100);
  assert(controller.isSensorHealthy(100));
  assert(!controller.isSensorHealthy(1601));
  // Stale communications must not silently clear the last presence state.
  controller.update(sample(false, false, 0), 1700);
  assert(controller.state() == State::Candidate);
}

static void testDistanceIsTelemetryOnly() {
  Controller controller;
  controller.update(sample(true, true, 175), 100);
  assert(controller.lastDistanceCm() == 175);
  controller.update(sample(true, true, 0), 200);
  assert(controller.lastDistanceCm() == 175);
}

static void testMillisRollover() {
  Controller controller;
  const uint32_t start = 0xFFFFFF00u;
  controller.update(sample(true, true, 120), start);
  assert(controller.update(sample(true, true, 120), start + 600u) ==
         Transition::Detected);
}

int main() {
  testRequiresStablePresenceBeforeDetecting();
  testTransientDetectionDoesNotTrigger();
  testAbsenceUsesGracePeriod();
  testPresenceReturningCancelsClear();
  testInvalidFrameNeverMeansRoomIsEmpty();
  testSensorStaleIsReportedSeparatelyFromPresence();
  testDistanceIsTelemetryOnly();
  testMillisRollover();
  return 0;
}
