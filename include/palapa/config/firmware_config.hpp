#pragma once

#include <cstdint>

// Konstanta firmware. Nilai bertanda UNVERIFIED belum didukung bukti hardware
// atau mekanik (lihat docs/hardware/analysis/hardware_risks.md).
namespace palapa::config {

// --- Interlock kompilasi ---------------------------------------------------
// false: semua driver aktuator menolak perintah dan memaksa keluaran OFF.
// Ubah ke true hanya setelah R-01, R-02, R-04, R-06 ditangani dan uji bangku
// docs/testing/test_plan.md selesai.
constexpr bool kActuatorOutputsPermitted = false;

// false: I2C dan LCD tidak diinisialisasi. Lihat R-03 (level 5 V vs 3.3 V).
constexpr bool kLcdI2cElectricallyVerified = false;

// --- Serial / UART ---------------------------------------------------------
// Serial = UART0 (GPIO43/44) pada build default board esp32-s3-devkitc-1.
constexpr uint32_t kSerialBaud = 115200;

// --- I2C (belum dipakai, menunggu kLcdI2cElectricallyVerified) -------------
constexpr uint32_t kI2cClockHz = 100000;

// --- Penjadwalan -----------------------------------------------------------
constexpr uint32_t kControlPeriodMs = 10;
constexpr uint32_t kStatusLogPeriodMs = 1000;
constexpr uint32_t kHeartbeatNormalMs = 500;
constexpr uint32_t kHeartbeatAlarmMs = 100;

// --- Input digital ---------------------------------------------------------
constexpr uint32_t kInputDebounceMs = 20;

// --- PWM (LEDC) ------------------------------------------------------------
constexpr uint8_t kPwmResolutionBits = 10;
constexpr uint32_t kPwmMaxDuty = (1UL << kPwmResolutionBits) - 1;
// BTS7960 mendukung hingga 25 kHz (datasheet). Nilai awal, belum diuji.
constexpr uint32_t kTransPwmFrequencyHz = 20000;
// UNVERIFIED: frekuensi brush belum ditentukan dari uji bangku.
constexpr uint32_t kBrushPwmFrequencyHz = 20000;

// --- Encoder ---------------------------------------------------------------
// Keluaran encoder open-collector tanpa pull-up di PCB (R-05). Pull-up
// internal dipakai agar input tidak mengambang. UNVERIFIED.
constexpr bool kEncoderInternalPullup = true;
// PPR poros motor = 7 (datasheet PG45). Rasio gearbox sengaja tidak
// didefinisikan: CONFLICT 19.2 vs 263 (R-10).
constexpr uint8_t kEncoderPprMotorShaft = 7;

}  // namespace palapa::config
