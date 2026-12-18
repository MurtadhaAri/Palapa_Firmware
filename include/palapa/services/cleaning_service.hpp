#pragma once

#include "palapa/drivers/brush_motor_driver.hpp"
#include "palapa/drivers/pump_relay_driver.hpp"

namespace palapa::services {

// Motor brush dan pompa. Baru menyediakan stop. Urutan pembersihan (kapan
// brush/pompa menyala) belum ada: mekanik dan proses TBD.
class CleaningService {
 public:
  CleaningService();

  // false jika driver brush gagal diinisialisasi.
  bool begin();
  void stop();

  bool isStopped() const { return brush_.duty() == 0 && !pump_.isOn(); }

 private:
  drivers::BrushMotorDriver brush_;
  drivers::PumpRelayDriver pump_;
};

}  // namespace palapa::services
