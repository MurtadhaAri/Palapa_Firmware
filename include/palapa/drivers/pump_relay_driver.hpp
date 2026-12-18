#pragma once

#include <cstdint>

namespace palapa::drivers {

// Relay pompa K1 lewat transistor Q3 (PN2222A). GPIO9 HIGH = koil aktif.
// Kontak relay di bawah arus pompa (hardware_risks.md R-04).
class PumpRelayDriver {
 public:
  explicit PumpRelayDriver(uint8_t triggerPin) : pin_(triggerPin) {}

  void begin();
  void off();

  // Mengembalikan false dan memanggil off() bila interlock
  // kActuatorOutputsPermitted bernilai false.
  bool on();

  bool isOn() const { return on_; }

 private:
  uint8_t pin_;
  bool on_ = false;
};

}  // namespace palapa::drivers
