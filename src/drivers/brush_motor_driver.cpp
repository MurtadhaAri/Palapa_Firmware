#include "palapa/drivers/brush_motor_driver.hpp"

#include <Arduino.h>

#include <algorithm>

#include "palapa/config/firmware_config.hpp"

namespace palapa::drivers {

bool BrushMotorDriver::begin() {
  pinMode(pwmPin_, OUTPUT);
  digitalWrite(pwmPin_, LOW);
  ready_ = ledcAttach(pwmPin_, config::kBrushPwmFrequencyHz,
                      config::kPwmResolutionBits);
  stop();
  return ready_;
}

void BrushMotorDriver::stop() {
  duty_ = 0;
  if (ready_) {
    ledcWrite(pwmPin_, 0);
  } else {
    digitalWrite(pwmPin_, LOW);
  }
}

bool BrushMotorDriver::setDuty(uint32_t duty) {
  if (!config::kActuatorOutputsPermitted || !ready_ || duty == 0) {
    stop();
    return false;
  }
  duty_ = std::min<uint32_t>(duty, config::kPwmMaxDuty);
  ledcWrite(pwmPin_, duty_);
  return true;
}

}  // namespace palapa::drivers
