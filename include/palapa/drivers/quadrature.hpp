#pragma once

#include <cstdint>

namespace palapa::drivers {

// Langkah dekoder kuadratur x4 (logika murni, dapat diuji di PC).
// status = (A << 1) | B. Urutan +1: 00 -> 10 -> 11 -> 01 -> 00 (A mendahului B).
// Transisi tidak valid (dua bit berubah sekaligus) mengembalikan 0.
constexpr int8_t quadratureStep(uint8_t previous, uint8_t current) {
  constexpr int8_t kTable[16] = {0, -1, 1, 0, 1,  0, 0, -1,
                                 -1, 0, 0, 1, 0,  1, -1, 0};
  return kTable[((previous & 0x3) << 2) | (current & 0x3)];
}

}  // namespace palapa::drivers
