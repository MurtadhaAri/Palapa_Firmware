#include "palapa/drivers/bts7960_driver.hpp"

#include <Arduino.h>

#include <algorithm>

#include "palapa/config/firmware_config.hpp"

namespace palapa::drivers {

BTS7960Driver::BTS7960Driver(uint8_t rpwmPin, uint8_t lpwmPin,
                             uint8_t enablePin)
    : rpwmPin_(rpwmPin), lpwmPin_(lpwmPin), enablePin_(enablePin) {}

bool BTS7960Driver::begin() {
  pinMode(enablePin_, OUTPUT);
  digitalWrite(enablePin_, LOW);
  pinMode(rpwmPin_, OUTPUT);
  digitalWrite(rpwmPin_, LOW);
  pinMode(lpwmPin_, OUTPUT);
  digitalWrite(lpwmPin_, LOW);

  ready_ = ledcAttach(rpwmPin_, config::kTransPwmFrequencyHz,
                      config::kPwmResolutionBits) &&
           ledcAttach(lpwmPin_, config::kTransPwmFrequencyHz,
                      config::kPwmResolutionBits);
  stop();
  return ready_;
}

void BTS7960Driver::stop() {
  digitalWrite(enablePin_, LOW);
  enabled_ = false;
  if (ready_) {
    ledcWrite(rpwmPin_, 0);
    ledcWrite(lpwmPin_, 0);
  } else {
    digitalWrite(rpwmPin_, LOW);
    digitalWrite(lpwmPin_, LOW);
  }
}

bool BTS7960Driver::drive(BridgeSide side, uint32_t duty) {
  if (!config::kActuatorOutputsPermitted || !ready_ || duty == 0) {
    stop();
    return false;
  }
  const uint8_t active = (side == BridgeSide::Right) ? rpwmPin_ : lpwmPin_;
  const uint8_t idle = (side == BridgeSide::Right) ? lpwmPin_ : rpwmPin_;

  // Sisi lawan dimatikan lebih dulu agar kedua sisi tidak aktif bersamaan.
  ledcWrite(idle, 0);
  ledcWrite(active, std::min<uint32_t>(duty, config::kPwmMaxDuty));
  digitalWrite(enablePin_, HIGH);
  enabled_ = true;
  return true;
}

}  // namespace palapa::drivers
