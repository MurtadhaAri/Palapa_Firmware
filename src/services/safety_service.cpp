#include "palapa/services/safety_service.hpp"

namespace palapa::services {

void SafetyService::update(const InputSnapshot& inputs) {
  status_.estopInputActive = inputs.estopActive;
  if (inputs.estopActive) {
    status_.estopLatched = true;
  }
}

void SafetyService::reportFault(FaultCode code) {
  if (status_.fault == FaultCode::None) {
    status_.fault = code;
  }
}

bool SafetyService::requestEstopReset() {
  if (status_.estopInputActive) {
    return false;
  }
  status_.estopLatched = false;
  return true;
}

}  // namespace palapa::services
