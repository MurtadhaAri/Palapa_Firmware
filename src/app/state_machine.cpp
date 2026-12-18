#include "palapa/app/state_machine.hpp"

namespace palapa::app {

RobotState StateMachine::step(const StateInputs& inputs) {
  if (inputs.estopLatched) {
    state_ = RobotState::EmergencyStop;
    return state_;
  }
  if (inputs.faultActive) {
    state_ = RobotState::Fault;
    return state_;
  }

  switch (state_) {
    case RobotState::Boot:
      state_ = RobotState::Initialization;
      break;
    case RobotState::Initialization:
      state_ = RobotState::Idle;
      break;
    case RobotState::EmergencyStop:
      // E-Stop dilepas: periksa ulang sebelum kembali siap.
      state_ = RobotState::Initialization;
      break;
    case RobotState::Idle:
    case RobotState::Fault:
      break;
  }
  return state_;
}

}  // namespace palapa::app
