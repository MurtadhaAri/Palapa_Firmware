#pragma once

#include <cstdint>

#include "palapa/app/interval_timer.hpp"
#include "palapa/app/state_machine.hpp"
#include "palapa/config/firmware_config.hpp"
#include "palapa/drivers/status_led.hpp"
#include "palapa/services/cleaning_service.hpp"
#include "palapa/services/input_service.hpp"
#include "palapa/services/motion_service.hpp"
#include "palapa/services/safety_service.hpp"

namespace palapa::app {

// Menyatukan service dan state machine. Tidak menyentuh GPIO secara langsung.
class RobotController {
 public:
  RobotController();

  void begin(uint32_t nowMs);
  void update(uint32_t nowMs);

 private:
  void controlTick(uint32_t nowMs);
  void enforceSafeOutputs();
  void updateHeartbeat(uint32_t nowMs);
  void logStatus() const;

  services::InputService inputs_;
  services::SafetyService safety_;
  services::MotionService motion_;
  services::CleaningService cleaning_;
  StateMachine machine_;
  drivers::StatusLed statusLed_;

  IntervalTimer controlTimer_{config::kControlPeriodMs};
  IntervalTimer statusLogTimer_{config::kStatusLogPeriodMs};
  IntervalTimer heartbeatTimer_{config::kHeartbeatNormalMs};
};

}  // namespace palapa::app
