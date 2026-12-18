#include "palapa/drivers/pump_relay_driver.hpp"

#include <Arduino.h>

#include "palapa/config/firmware_config.hpp"

namespace palapa::drivers {

void PumpRelayDriver::begin() {
  pinMode(pin_, OUTPUT);
  off();
}

void PumpRelayDriver::off() {
  digitalWrite(pin_, LOW);
  on_ = false;
}

bool PumpRelayDriver::on() {
  if (!config::kActuatorOutputsPermitted) {
    off();
    return false;
  }
  digitalWrite(pin_, HIGH);
  on_ = true;
  return true;
}

}  // namespace palapa::drivers
