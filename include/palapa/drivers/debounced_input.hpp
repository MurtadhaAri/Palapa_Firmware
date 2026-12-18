#pragma once

#include <cstdint>

#include "palapa/drivers/debouncer.hpp"

namespace palapa::drivers {

// Input digital ber-debounce. Dipakai untuk tombol Start/Stop/E-Stop dan
// limit switch: keempatnya sama-sama kontak kering dengan pull-up eksternal.
class DebouncedInput {
 public:
  DebouncedInput(uint8_t pin, bool activeHigh, uint32_t debounceMs);

  // Pull-up sudah ada di PCB (R5-R9), maka pin dikonfigurasi INPUT biasa.
  void begin(uint32_t nowMs);
  void update(uint32_t nowMs);

  bool isActive() const { return debouncer_.active(); }
  // true hanya pada update() saat input berpindah ke aktif.
  bool activatedThisUpdate() const { return activated_; }

 private:
  bool readRawActive() const;

  uint8_t pin_;
  bool activeHigh_;
  Debouncer debouncer_;
  bool activated_ = false;
};

}  // namespace palapa::drivers
