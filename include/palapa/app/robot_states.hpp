#pragma once

#include <cstdint>

namespace palapa::app {

// Hanya state yang sudah diimplementasikan. State rencana (SELF_TEST, HOMING,
// CLEANING, RETURN_HOME, COMPLETE) ada di docs/firmware/state_machine.md dan
// ditambahkan setelah mekanik dikonfirmasi.
enum class RobotState : uint8_t {
  Boot,
  Initialization,
  Idle,
  Fault,
  EmergencyStop,
};

constexpr const char* toString(RobotState state) {
  switch (state) {
    case RobotState::Boot:
      return "BOOT";
    case RobotState::Initialization:
      return "INITIALIZATION";
    case RobotState::Idle:
      return "IDLE";
    case RobotState::Fault:
      return "FAULT";
    case RobotState::EmergencyStop:
      return "EMERGENCY_STOP";
  }
  return "UNKNOWN";
}

}  // namespace palapa::app
