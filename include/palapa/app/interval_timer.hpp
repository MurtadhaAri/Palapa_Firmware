#pragma once

#include <cstdint>

namespace palapa::app {

// Penjadwal periodik non-blocking. Aman terhadap overflow millis() (~49 hari).
class IntervalTimer {
 public:
  explicit IntervalTimer(uint32_t periodMs) : periodMs_(periodMs) {}

  void setPeriod(uint32_t periodMs) { periodMs_ = periodMs; }

  // true sekali tiap periode; jadwal berikutnya dihitung dari saat ini.
  bool due(uint32_t nowMs) {
    if (!started_) {
      started_ = true;
      lastMs_ = nowMs;
      return true;
    }
    if (nowMs - lastMs_ >= periodMs_) {
      lastMs_ = nowMs;
      return true;
    }
    return false;
  }

 private:
  uint32_t periodMs_;
  uint32_t lastMs_ = 0;
  bool started_ = false;
};

}  // namespace palapa::app
