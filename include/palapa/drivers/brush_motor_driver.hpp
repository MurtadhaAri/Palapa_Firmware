#pragma once

#include <cstdint>

namespace palapa::drivers {

// Motor brush PG36 lewat MOSFET low-side Q2 (IRLZ44N), PWM GPIO8.
// Kemampuan gerbang MOSFET pada 3.3 V UNVERIFIED (hardware_risks.md R-06).
class BrushMotorDriver {
 public:
  explicit BrushMotorDriver(uint8_t pwmPin) : pwmPin_(pwmPin) {}

  // Keluaran dibuat tidak aktif. false jika PWM gagal dikonfigurasi.
  bool begin();
  void stop();

  // duty 0..kPwmMaxDuty. Mengembalikan false dan memanggil stop() bila
  // interlock kActuatorOutputsPermitted bernilai false.
  bool setDuty(uint32_t duty);

  uint32_t duty() const { return duty_; }

 private:
  uint8_t pwmPin_;
  bool ready_ = false;
  uint32_t duty_ = 0;
};

}  // namespace palapa::drivers
