#include "palapa/drivers/encoder_driver.hpp"

#include <Arduino.h>

#include "palapa/drivers/quadrature.hpp"

namespace palapa::drivers {

void EncoderDriver::begin(bool internalPullup) {
  pinMode(pinA_, internalPullup ? INPUT_PULLUP : INPUT);
  pinMode(pinB_, internalPullup ? INPUT_PULLUP : INPUT);
  previous_ = static_cast<uint8_t>((digitalRead(pinA_) << 1) | digitalRead(pinB_));
  count_ = 0;
  attachInterruptArg(pinA_, &EncoderDriver::onEdge, this, CHANGE);
  attachInterruptArg(pinB_, &EncoderDriver::onEdge, this, CHANGE);
}

void IRAM_ATTR EncoderDriver::onEdge(void* self) {
  static_cast<EncoderDriver*>(self)->handleEdge();
}

void IRAM_ATTR EncoderDriver::handleEdge() {
  const uint8_t current =
      static_cast<uint8_t>((digitalRead(pinA_) << 1) | digitalRead(pinB_));
  count_ = count_ + quadratureStep(previous_, current);
  previous_ = current;
}

}  // namespace palapa::drivers
