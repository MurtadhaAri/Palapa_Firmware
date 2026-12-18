#pragma once

#include <cstdint>

#include "palapa/services/input_snapshot.hpp"

namespace palapa::services {

enum class FaultCode : uint8_t {
  None,
  InitializationFailed,
};

struct SafetyStatus {
  bool estopLatched = false;
  bool estopInputActive = false;
  FaultCode fault = FaultCode::None;

  bool actuationAllowed() const {
    return !estopLatched && fault == FaultCode::None;
  }
};

// Mengunci kondisi E-Stop dan fault. Ini logika perangkat lunak saja dan bukan
// pengaman: E-Stop belum memutus daya aktuator secara hardware (R-01).
class SafetyService {
 public:
  void update(const InputSnapshot& inputs);

  // Fault pertama dipertahankan sampai reset.
  void reportFault(FaultCode code);

  // Melepas kunci E-Stop hanya jika input E-Stop sudah tidak aktif.
  bool requestEstopReset();

  const SafetyStatus& status() const { return status_; }

 private:
  SafetyStatus status_;
};

}  // namespace palapa::services
