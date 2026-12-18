#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

// Sumber tunggal penetapan GPIO PCB palapa_controller_board.
// Sumber: docs/hardware/analysis/gpio_mapping.md (NETLIST_VERIFIED).
namespace palapa::config::pins {

constexpr uint8_t kI2cSda = 4;
constexpr uint8_t kI2cScl = 5;
constexpr uint8_t kTransRpwm = 6;
constexpr uint8_t kTransLpwm = 7;
constexpr uint8_t kBrushPwm = 8;
constexpr uint8_t kPumpTrigger = 9;
constexpr uint8_t kLimitFront = 10;
constexpr uint8_t kLimitBack = 11;
constexpr uint8_t kButtonStart = 12;
constexpr uint8_t kButtonStop = 13;
constexpr uint8_t kButtonEstop = 14;
constexpr uint8_t kTransEnable = 15;
constexpr uint8_t kEncoderA = 17;
constexpr uint8_t kEncoderB = 18;
constexpr uint8_t kStatusLed = 21;
constexpr uint8_t kUartTx = 43;
constexpr uint8_t kUartRx = 44;

// Polaritas input. Pull-up eksternal 10k ke 3.3 V (R5-R9), kontak ke GND.
// Jenis kontak (NO/NC) yang terpasang UNVERIFIED (hardware_risks.md R-07).
// true = level HIGH berarti aktif.
constexpr bool kLimitFrontActiveHigh = false;  // asumsi NO
constexpr bool kLimitBackActiveHigh = false;   // asumsi NO
constexpr bool kButtonStartActiveHigh = false;  // asumsi NO
constexpr bool kButtonStopActiveHigh = false;   // asumsi NO
// Asumsi NC agar kabel putus/konektor lepas terbaca sebagai E-Stop.
constexpr bool kButtonEstopActiveHigh = true;

// Pin keluaran aktuator: dipaksa tidak aktif seawal mungkin saat boot.
constexpr std::array<uint8_t, 6> kActuatorOutputs = {
    kTransRpwm, kTransLpwm, kTransEnable, kBrushPwm, kPumpTrigger, kStatusLed};

constexpr std::array<uint8_t, 17> kAllUsedPins = {
    kI2cSda,       kI2cScl,       kTransRpwm,   kTransLpwm,  kBrushPwm,
    kPumpTrigger,  kLimitFront,   kLimitBack,   kButtonStart, kButtonStop,
    kButtonEstop,  kTransEnable,  kEncoderA,    kEncoderB,   kStatusLed,
    kUartTx,       kUartRx};

constexpr bool allPinsUnique() {
  for (std::size_t i = 0; i < kAllUsedPins.size(); ++i) {
    for (std::size_t j = i + 1; j < kAllUsedPins.size(); ++j) {
      if (kAllUsedPins[i] == kAllUsedPins[j]) return false;
    }
  }
  return true;
}
static_assert(allPinsUnique(), "GPIO ganda di board_pins.hpp");

// Pin strapping ESP32-S3 (GPIO0, 3, 45, 46) tidak boleh dipakai.
constexpr bool noStrappingPins() {
  for (uint8_t pin : kAllUsedPins) {
    if (pin == 0 || pin == 3 || pin == 45 || pin == 46) return false;
  }
  return true;
}
static_assert(noStrappingPins(), "Pin strapping dipakai");

}  // namespace palapa::config::pins
