#include "palapa/services/motion_service.hpp"

#include "palapa/config/board_pins.hpp"
#include "palapa/config/firmware_config.hpp"

namespace palapa::services {

namespace pins = config::pins;

MotionService::MotionService()
    : bridge_(pins::kTransRpwm, pins::kTransLpwm, pins::kTransEnable),
      encoder_(pins::kEncoderA, pins::kEncoderB) {}

bool MotionService::begin() {
  const bool bridgeOk = bridge_.begin();
  encoder_.begin(config::kEncoderInternalPullup);
  return bridgeOk;
}

void MotionService::stop() { bridge_.stop(); }

}  // namespace palapa::services
