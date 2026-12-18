#pragma once

#include <cstdint>

namespace palapa::drivers {

// Sisi jembatan H BTS7960. Hubungan RPWM/LPWM dengan arah gerak fisik belum
// ditentukan (mekanik TBD), maka namanya mengikuti pin, bukan "maju/mundur".
enum class BridgeSide : uint8_t { Right, Left };

// Driver modul BTS7960 lewat J2: RPWM, LPWM, dan satu EN untuk R_EN+L_EN.
class BTS7960Driver {
 public:
  BTS7960Driver(uint8_t rpwmPin, uint8_t lpwmPin, uint8_t enablePin);

  // Keluaran dibuat tidak aktif (EN rendah, duty 0). false jika PWM gagal.
  bool begin();

  // Selalu aman dipanggil: EN rendah dan kedua PWM 0.
  void stop();

  // Menjalankan satu sisi dengan duty 0..kPwmMaxDuty. Mengembalikan false dan
  // memanggil stop() bila interlock kActuatorOutputsPermitted bernilai false
  // atau driver belum berhasil begin().
  bool drive(BridgeSide side, uint32_t duty);

  bool isEnabled() const { return enabled_; }

 private:
  uint8_t rpwmPin_;
  uint8_t lpwmPin_;
  uint8_t enablePin_;
  bool ready_ = false;
  bool enabled_ = false;
};

}  // namespace palapa::drivers
