#pragma once

#include <cstdint>

#include "palapa/drivers/debounced_input.hpp"
#include "palapa/services/input_snapshot.hpp"

namespace palapa::services {

// Membaca semua input kontak kering dan menyajikannya sebagai InputSnapshot.
class InputService {
 public:
  InputService();

  void begin(uint32_t nowMs);
  void update(uint32_t nowMs);

  const InputSnapshot& snapshot() const { return snapshot_; }

 private:
  drivers::DebouncedInput start_;
  drivers::DebouncedInput stop_;
  drivers::DebouncedInput estop_;
  drivers::DebouncedInput limitFront_;
  drivers::DebouncedInput limitBack_;
  InputSnapshot snapshot_;
};

}  // namespace palapa::services
