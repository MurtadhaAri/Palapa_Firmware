#include "palapa/services/input_service.hpp"

#include "palapa/config/board_pins.hpp"
#include "palapa/config/firmware_config.hpp"

namespace palapa::services {

namespace pins = config::pins;

InputService::InputService()
    : start_(pins::kButtonStart, pins::kButtonStartActiveHigh,
             config::kInputDebounceMs),
      stop_(pins::kButtonStop, pins::kButtonStopActiveHigh,
            config::kInputDebounceMs),
      estop_(pins::kButtonEstop, pins::kButtonEstopActiveHigh,
             config::kInputDebounceMs),
      limitFront_(pins::kLimitFront, pins::kLimitFrontActiveHigh,
                  config::kInputDebounceMs),
      limitBack_(pins::kLimitBack, pins::kLimitBackActiveHigh,
                 config::kInputDebounceMs) {}

void InputService::begin(uint32_t nowMs) {
  start_.begin(nowMs);
  stop_.begin(nowMs);
  estop_.begin(nowMs);
  limitFront_.begin(nowMs);
  limitBack_.begin(nowMs);
  update(nowMs);
}

void InputService::update(uint32_t nowMs) {
  start_.update(nowMs);
  stop_.update(nowMs);
  estop_.update(nowMs);
  limitFront_.update(nowMs);
  limitBack_.update(nowMs);

  snapshot_.startActive = start_.isActive();
  snapshot_.stopActive = stop_.isActive();
  snapshot_.estopActive = estop_.isActive();
  snapshot_.limitFrontActive = limitFront_.isActive();
  snapshot_.limitBackActive = limitBack_.isActive();
  snapshot_.startPressed = start_.activatedThisUpdate();
  snapshot_.stopPressed = stop_.activatedThisUpdate();
}

}  // namespace palapa::services
