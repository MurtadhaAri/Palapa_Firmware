#pragma once

namespace palapa::services {

// Keadaan input terdebounce pada satu siklus kontrol.
struct InputSnapshot {
  bool startActive = false;
  bool stopActive = false;
  bool estopActive = false;
  bool limitFrontActive = false;
  bool limitBackActive = false;

  // Benar hanya pada siklus saat tombol baru ditekan.
  bool startPressed = false;
  bool stopPressed = false;
};

}  // namespace palapa::services
