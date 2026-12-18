#include "palapa/app/robot_controller.hpp"

#include <Arduino.h>

#include "palapa/config/board_pins.hpp"

namespace palapa::app {

RobotController::RobotController() : statusLed_(config::pins::kStatusLed) {}

void RobotController::begin(uint32_t nowMs) {
  statusLed_.begin();
  const bool motionOk = motion_.begin();
  const bool cleaningOk = cleaning_.begin();
  inputs_.begin(nowMs);

  if (!motionOk || !cleaningOk) {
    safety_.reportFault(services::FaultCode::InitializationFailed);
    Serial.println("[FAULT] Inisialisasi driver aktuator gagal");
  }
  if (!config::kActuatorOutputsPermitted) {
    Serial.println("[INFO] Keluaran aktuator TERKUNCI (kActuatorOutputsPermitted=false)");
  }
  if (!config::kLcdI2cElectricallyVerified) {
    Serial.println("[INFO] LCD/I2C tidak diinisialisasi (R-03 belum selesai)");
  }
}

void RobotController::update(uint32_t nowMs) {
  if (controlTimer_.due(nowMs)) {
    controlTick(nowMs);
  }
  updateHeartbeat(nowMs);
  if (statusLogTimer_.due(nowMs)) {
    logStatus();
  }
}

void RobotController::controlTick(uint32_t nowMs) {
  inputs_.update(nowMs);
  const services::InputSnapshot& in = inputs_.snapshot();
  safety_.update(in);

  if (machine_.state() == RobotState::EmergencyStop && in.startPressed &&
      safety_.requestEstopReset()) {
    Serial.println("[SAFETY] E-Stop dilepas dan di-reset dengan tombol Start");
  }

  const RobotState previous = machine_.state();
  const services::SafetyStatus& safety = safety_.status();
  const RobotState current = machine_.step(
      {safety.estopLatched, safety.fault != services::FaultCode::None});

  if (current != previous) {
    Serial.printf("[STATE] %s -> %s\n", toString(previous), toString(current));
  }
  if (current == RobotState::Idle && in.startPressed) {
    Serial.println("[INFO] Start diterima, siklus pembersihan belum diimplementasikan (TBD)");
  }

  enforceSafeOutputs();
}

// Belum ada state yang boleh menggerakkan aktuator, jadi semua keluaran
// dimatikan di setiap siklus (juga bila ada kode lain yang menyalakannya).
void RobotController::enforceSafeOutputs() {
  motion_.stop();
  cleaning_.stop();
}

void RobotController::updateHeartbeat(uint32_t nowMs) {
  const RobotState state = machine_.state();
  const bool alarm =
      state == RobotState::Fault || state == RobotState::EmergencyStop;
  heartbeatTimer_.setPeriod(alarm ? config::kHeartbeatAlarmMs
                                  : config::kHeartbeatNormalMs);
  if (heartbeatTimer_.due(nowMs)) {
    statusLed_.toggle();
  }
}

void RobotController::logStatus() const {
  const services::InputSnapshot& in = inputs_.snapshot();
  Serial.printf(
      "[STATUS] state=%s estop=%d start=%d stop=%d limF=%d limB=%d enc=%ld\n",
      toString(machine_.state()), in.estopActive, in.startActive, in.stopActive,
      in.limitFrontActive, in.limitBackActive,
      static_cast<long>(motion_.encoderCount()));
}

}  // namespace palapa::app
