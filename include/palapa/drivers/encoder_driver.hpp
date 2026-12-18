#pragma once

#include <cstdint>

namespace palapa::drivers {

// Dekoder kuadratur x4 untuk encoder translasi (A=GPIO17, B=GPIO18).
// Arah positif = kanal A mendahului B. Hubungannya dengan arah gerak fisik
// belum ditentukan. Satuan: hitungan x4, bukan putaran atau jarak (PPR
// keluaran dan rasio gearbox UNVERIFIED, R-05/R-10).
class EncoderDriver {
 public:
  EncoderDriver(uint8_t pinA, uint8_t pinB) : pinA_(pinA), pinB_(pinB) {}

  void begin(bool internalPullup);

  int32_t count() const { return count_; }
  void reset() { count_ = 0; }

 private:
  static void onEdge(void* self);
  void handleEdge();

  uint8_t pinA_;
  uint8_t pinB_;
  uint8_t previous_ = 0;
  volatile int32_t count_ = 0;
};

}  // namespace palapa::drivers
