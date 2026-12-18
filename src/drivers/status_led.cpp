#include "palapa/drivers/status_led.hpp"

#include <Arduino.h>

namespace palapa::drivers {

void StatusLed::begin() {
  pinMode(pin_, OUTPUT);
  set(false);
}

void StatusLed::set(bool on) {
  on_ = on;
  digitalWrite(pin_, on ? HIGH : LOW);
}

}  // namespace palapa::drivers
