#include "palapa/drivers/safe_outputs.hpp"

#include <Arduino.h>

#include "palapa/config/board_pins.hpp"

namespace palapa::drivers {

void forceActuatorPinsInactive() {
  for (const uint8_t pin : config::pins::kActuatorOutputs) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
}

}  // namespace palapa::drivers
