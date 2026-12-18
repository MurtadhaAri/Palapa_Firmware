#include "palapa/drivers/debounced_input.hpp"

#include <Arduino.h>

namespace palapa::drivers {

DebouncedInput::DebouncedInput(uint8_t pin, bool activeHigh,
                               uint32_t debounceMs)
    : pin_(pin), activeHigh_(activeHigh), debouncer_(debounceMs) {}

void DebouncedInput::begin(uint32_t nowMs) {
  pinMode(pin_, INPUT);
  debouncer_.reset(readRawActive(), nowMs);
  activated_ = false;
}

void DebouncedInput::update(uint32_t nowMs) {
  const bool changed = debouncer_.update(readRawActive(), nowMs);
  activated_ = changed && debouncer_.active();
}

bool DebouncedInput::readRawActive() const {
  const bool high = digitalRead(pin_) == HIGH;
  return activeHigh_ ? high : !high;
}

}  // namespace palapa::drivers
