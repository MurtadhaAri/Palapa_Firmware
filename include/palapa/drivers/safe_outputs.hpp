#pragma once

namespace palapa::drivers {

// Memaksa semua pin aktuator ke level tidak aktif (LOW). Dipanggil dari
// initVariant() agar berjalan sebelum setup(). Tidak menggantikan pull-down
// perangkat keras untuk jeda sebelum kode ini jalan (R-02).
void forceActuatorPinsInactive();

}  // namespace palapa::drivers
