#pragma once

#include <cstdint>

#include "palapa/drivers/bts7960_driver.hpp"
#include "palapa/drivers/encoder_driver.hpp"

namespace palapa::services {

// Motor translasi (BTS7960 + encoder). Baru menyediakan stop dan pembacaan
// encoder. API gerak belum ada: arah, posisi home, dan jarak lintasan masih
// TBD (docs/firmware/state_machine.md).
class MotionService {
 public:
  MotionService();

  // false jika driver jembatan gagal diinisialisasi.
  bool begin();
  void stop();

  int32_t encoderCount() const { return encoder_.count(); }
  bool isStopped() const { return !bridge_.isEnabled(); }

 private:
  drivers::BTS7960Driver bridge_;
  drivers::EncoderDriver encoder_;
};

}  // namespace palapa::services
