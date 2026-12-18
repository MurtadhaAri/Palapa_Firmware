# Arsitektur Firmware PALAPA

Pembagian lapisan, ketergantungan antar-modul, dan alur data firmware ESP32-S3. Tujuannya: pengembang baru tahu di mana menaruh kode.

## Keputusan utama

| Keputusan | Alasan |
|---|---|
| PlatformIO + Arduino (Arduino-ESP32 3.2.0 / ESP-IDF 5.4) | Tidak ada persyaratan framework lain. Arduino paling mudah bagi tim; API LEDC (`ledcAttach`) dan `attachInterruptArg` sesuai core 3.x. Platform pioarduino dipakai karena sudah terpasang di mesin pengembangan (54.03.20 → Arduino core 3.2.0) dan paket espressif32 resmi PlatformIO setahu kami masih memakai core 2.x (`INFERRED`, tidak dicek) |
| Board `esp32-s3-devkitc-1` (8 MB, tanpa PSRAM) | Varian modul DevKitC pada PCB belum diketahui (R-15). Target generik cukup karena firmware tidak memakai PSRAM |
| Tanpa library eksternal | Semua kebutuhan (debounce, kuadratur, LEDC) kecil. LCD sengaja belum ada |
| Interlock kompilasi `kActuatorOutputsPermitted = false` | Driver aktuator menolak perintah. Mencegah aktuator menyala sebelum risiko R-01/02/04/06 selesai |
| Logika murni dipisah dari Arduino | `Debouncer`, `quadratureStep`, `IntervalTimer`, `StateMachine`, `SafetyService` dapat diuji di PC |

## Lapisan

```
 app        RobotController ── StateMachine ── RobotStates ── IntervalTimer
              │
 services   InputService   SafetyService   MotionService   CleaningService
              │                                 │                │
 drivers    DebouncedInput                BTS7960Driver     BrushMotorDriver
            (Debouncer)                   EncoderDriver     PumpRelayDriver
            StatusLed  safe_outputs       (quadrature)
              │
 config     board_pins.hpp   firmware_config.hpp
```

Aturan: lapisan hanya memanggil lapisan di bawahnya. Hanya `drivers/` yang memanggil `digitalWrite`, `ledc*`, `attachInterrupt`. `app/` tidak menyentuh GPIO.

| Lapisan | Tanggung jawab |
|---|---|
| `config` | Semua nomor GPIO (`board_pins.hpp`, dengan `static_assert` anti-ganda dan anti-strapping), konstanta PWM/waktu/debounce/interlock (`firmware_config.hpp`) |
| `drivers` | Satu driver per antarmuka fisik. Aman saat `begin()`; tidak mengambil keputusan aplikasi |
| `services` | Mengkoordinasikan driver. Satu tanggung jawab per service |
| `app` | Keputusan tingkat robot: state machine, penjadwalan, logging |

## Modul

| Modul | Lapisan | Peran | Status |
|---|---|---|---|
| `Debouncer` | drivers (murni) | Debounce berbasis waktu | Implementasi, diuji |
| `DebouncedInput` | drivers | Satu pin input terdebounce (tombol dan limit) | Implementasi |
| `StatusLed` | drivers | LED D8 (GPIO21) | Implementasi |
| `BTS7960Driver` | drivers | RPWM/LPWM/EN. `drive()` terkunci interlock | Implementasi, **tidak diuji hardware** |
| `BrushMotorDriver` | drivers | PWM MOSFET brush. Terkunci interlock | Implementasi, **tidak diuji hardware** |
| `PumpRelayDriver` | drivers | Trigger relay pompa. Terkunci interlock | Implementasi, **tidak diuji hardware** |
| `EncoderDriver` | drivers | Dekoder kuadratur x4 (ISR). Hanya baca | Implementasi, **tidak diuji hardware**; elektrik `CONFLICT` (R-05) |
| `quadrature.hpp` | drivers (murni) | Tabel langkah kuadratur | Implementasi, diuji |
| `safe_outputs` | drivers | Paksa pin aktuator LOW dari `initVariant()` | Implementasi |
| `InputService` | services | Mengumpulkan input menjadi `InputSnapshot` | Implementasi |
| `SafetyService` | services | Kunci E-Stop dan fault | Implementasi, diuji |
| `MotionService` | services | Stop + pembacaan encoder. Tanpa API gerak | Parsial (TBD mekanik) |
| `CleaningService` | services | Stop brush dan pompa. Tanpa urutan pembersihan | Parsial (TBD mekanik) |
| `StateMachine`, `RobotStates` | app (murni) | Transisi 5 state | Implementasi, diuji |
| `RobotController` | app | Siklus kontrol, heartbeat, log | Implementasi |
| `IntervalTimer` | app (murni) | Penjadwal periodik non-blocking | Implementasi, diuji |
| `LCDDriver`, `DisplayService` | – | **Tidak dibuat**: level I2C 5 V vs 3.3 V belum terselesaikan (R-03) | Diblokir |
| Float switch | – | **Tidak dibuat**: tidak ada di PCB (R-12) | `NOT_PRESENT_IN_CURRENT_DESIGN` |

`Button` dan `LimitSwitch` dari rencana awal digabung menjadi `DebouncedInput`: keduanya kontak kering dengan pull-up yang sama, hanya polaritas yang berbeda (`board_pins.hpp`).

## Alur data (satu siklus kontrol, 10 ms)

```
millis ─► RobotController::update
            └► controlTick
                 1. InputService.update      ── GPIO ─► InputSnapshot
                 2. SafetyService.update     ── InputSnapshot ─► SafetyStatus (kunci E-Stop)
                 3. (EMERGENCY_STOP + Start) ─► SafetyService.requestEstopReset
                 4. StateMachine.step        ── SafetyStatus ─► RobotState
                 5. enforceSafeOutputs       ── MotionService.stop + CleaningService.stop
            └► heartbeat (LED, periode tergantung state)
            └► log status 1 s ke Serial
```

Boot: `initVariant()` (pin aktuator LOW) → `setup()`: Serial → `RobotController::begin` (driver `begin()`, input, pelaporan fault) → `loop()`.

## Konvensi

- Namespace `palapa::{config,drivers,services,app}`. File `snake_case`, kelas `PascalCase`, konstanta `kPascalCase`.
- Tanpa alokasi dinamis dan tanpa `delay()`. Waktu lewat `IntervalTimer`.
- Satu sumber GPIO. Menambah pin: ubah `board_pins.hpp` dan `docs/hardware/analysis/gpio_mapping.md` bersamaan.
- Komentar hanya untuk hal yang tidak jelas; rujuk ID risiko `R-xx` untuk asumsi hardware.
