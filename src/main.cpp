#include <Arduino.h>

#include "palapa/app/robot_controller.hpp"
#include "palapa/config/firmware_config.hpp"
#include "palapa/drivers/safe_outputs.hpp"

namespace {
palapa::app::RobotController robot;
}

// Dipanggil Arduino core sebelum setup(): amankan keluaran seawal mungkin.
void initVariant() { palapa::drivers::forceActuatorPinsInactive(); }

void setup() {
  Serial.begin(palapa::config::kSerialBaud);
  Serial.println("PALAPA firmware: boot");
  robot.begin(millis());
}

void loop() { robot.update(millis()); }
