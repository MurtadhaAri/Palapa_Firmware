#include "palapa/services/cleaning_service.hpp"

#include "palapa/config/board_pins.hpp"

namespace palapa::services {

namespace pins = config::pins;

CleaningService::CleaningService()
    : brush_(pins::kBrushPwm), pump_(pins::kPumpTrigger) {}

bool CleaningService::begin() {
  pump_.begin();
  return brush_.begin();
}

void CleaningService::stop() {
  pump_.off();
  brush_.stop();
}

}  // namespace palapa::services
