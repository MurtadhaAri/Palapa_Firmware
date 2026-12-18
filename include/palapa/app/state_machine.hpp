#pragma once

#include "palapa/app/robot_states.hpp"

namespace palapa::app {

struct StateInputs {
  bool estopLatched = false;
  bool faultActive = false;
};

// Logika transisi murni (tanpa hardware) agar dapat diuji di PC.
// Aturan lengkap: docs/firmware/state_machine.md.
class StateMachine {
 public:
  RobotState state() const { return state_; }

  // Menghitung dan menerapkan transisi, mengembalikan state baru.
  RobotState step(const StateInputs& inputs);

 private:
  RobotState state_ = RobotState::Boot;
};

}  // namespace palapa::app
