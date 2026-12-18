#pragma once

#include <cstdint>

namespace palapa::drivers {

// LED status D8 (SYS_STATUS, GPIO21), aktif HIGH lewat R15 470 ohm.
class StatusLed {
 public:
  explicit StatusLed(uint8_t pin) : pin_(pin) {}

  void begin();
  void set(bool on);
  void toggle() { set(!on_); }

 private:
  uint8_t pin_;
  bool on_ = false;
};

}  // namespace palapa::drivers
