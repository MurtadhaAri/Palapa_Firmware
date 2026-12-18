#pragma once

#include <cstdint>

namespace palapa::drivers {

// Debounce murni (tanpa akses hardware) agar dapat diuji di PC.
// Status stabil berubah hanya jika pembacaan mentah konsisten selama stableMs.
class Debouncer {
 public:
  explicit Debouncer(uint32_t stableMs) : stableMs_(stableMs) {}

  void reset(bool rawActive, uint32_t nowMs) {
    stable_ = rawActive;
    lastRaw_ = rawActive;
    sinceMs_ = nowMs;
  }

  // Mengembalikan true jika status stabil berubah pada pembaruan ini.
  bool update(bool rawActive, uint32_t nowMs) {
    if (rawActive != lastRaw_) {
      lastRaw_ = rawActive;
      sinceMs_ = nowMs;
      return false;
    }
    if (rawActive != stable_ && (nowMs - sinceMs_) >= stableMs_) {
      stable_ = rawActive;
      return true;
    }
    return false;
  }

  bool active() const { return stable_; }

 private:
  uint32_t stableMs_;
  uint32_t sinceMs_ = 0;
  bool stable_ = false;
  bool lastRaw_ = false;
};

}  // namespace palapa::drivers
