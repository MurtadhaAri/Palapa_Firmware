# Palapa_Firmware

Firmware PALAPA HME ITB 2026 (Project ECHO): robot pembersih panel surya (PV) berbasis ESP32-S3. Repositori ini juga memuat analisis hardware dan dokumentasi yang menjadi dasar firmware.

## Status

Fondasi firmware: **scaffold aman, belum ada gerak**.

| Bagian | Status |
|---|---|
| Analisis hardware (GPIO, konektor, daya, antarmuka, risiko) | Selesai, di `docs/hardware/` |
| Build firmware (`esp32s3_devkitc`) | Lulus tanpa warning |
| Uji logika di PC (`native`) | 15 tes lulus |
| Input (Start, Stop, E-Stop, limit), encoder, LED status, state machine dasar | Ada |
| Gerak motor, brush, pompa, homing, siklus pembersihan | **Belum** (mekanik TBD, aktuator terkunci di kode) |
| LCD | **Belum** (level I2C 5 V vs 3.3 V belum terselesaikan) |
| Uji pada ESP32/PCB fisik | **Belum dilakukan** |

**Peringatan keselamatan:** E-Stop pada PCB saat ini hanya input GPIO; tidak ada pemutus daya hardware independen. Firmware ini bukan sistem keselamatan. Baca `docs/hardware/analysis/hardware_risks.md` sebelum menyalakan aktuator.

## Hardware target

| | |
|---|---|
| Kontroler | ESP32-S3-DevKitC pada PCB `palapa_controller_board` (desainer: Akira) |
| Aktuator | Motor translasi PG45 via modul BTS7960, motor brush PG36 via IRLZ44N, pompa SEAFLO via relay |
| Input | 2 limit switch, tombol Start, Stop, E-Stop, encoder translasi |
| Sumber hardware | Repo `palapa_controller_board` (read-only), ekspor di `PALAPA_Hardware_Export/` |

## Arsitektur

Empat lapisan; setiap lapisan hanya memanggil lapisan di bawahnya.

```
app        RobotController, StateMachine, RobotStates, IntervalTimer
services   InputService, SafetyService, MotionService, CleaningService
drivers    DebouncedInput, StatusLed, BTS7960Driver, BrushMotorDriver,
           PumpRelayDriver, EncoderDriver
config     board_pins.hpp (semua GPIO), firmware_config.hpp
```

Detail: [`docs/firmware/architecture.md`](docs/firmware/architecture.md).

## Struktur repositori

```
platformio.ini
include/palapa/{config,drivers,services,app}/   header modul dan konfigurasi
src/main.cpp                                    titik masuk kecil
src/{drivers,services,app}/                     implementasi
test/test_logic/                                uji logika murni (PC)
docs/hardware/                                  analisis hardware
docs/firmware/                                  arsitektur, antarmuka, state machine
docs/testing/test_plan.md                       rencana uji
datasheet/                                      datasheet komponen (salinan repo hardware)
PALAPA_Hardware_Export/ (+ .zip)                netlist, DRC, gambar skematik/PCB (jangan diubah)
```

## Lingkungan pengembangan

- PlatformIO Core 6.x. `pio` bawaan distro (4.3.4) terlalu lama; di mesin ini gunakan `~/.platformio/penv/bin/pio`.
- Platform: [pioarduino](https://github.com/pioarduino/platform-espressif32) 54.03.20 (Arduino-ESP32 3.2.0, ESP-IDF 5.4), diunduh otomatis saat build pertama.
- Board: `esp32-s3-devkitc-1` (8 MB flash, tanpa PSRAM). Varian modul pada PCB belum dikonfirmasi.
- Serial/log: UART0 (port UART DevKitC), 115200 baud.

## Build dan uji

```bash
~/.platformio/penv/bin/pio run -e esp32s3_devkitc
```

```bash
~/.platformio/penv/bin/pio test -e native
```

Upload (`pio run -t upload`) belum dianjurkan sebelum membaca risiko R-02 dan R-13. Saat ini firmware hanya menulis LOW ke semua keluaran dan mencetak status ke serial.

## Dokumentasi

| Dokumen | Isi |
|---|---|
| [`docs/hardware/README.md`](docs/hardware/README.md) | Ringkasan hardware dan peta dokumen |
| [`docs/hardware/analysis/gpio_mapping.md`](docs/hardware/analysis/gpio_mapping.md) | Pemetaan GPIO terverifikasi |
| [`docs/hardware/analysis/connector_pinout.md`](docs/hardware/analysis/connector_pinout.md) | Pinout konektor |
| [`docs/hardware/analysis/power_distribution.md`](docs/hardware/analysis/power_distribution.md) | Distribusi daya |
| [`docs/hardware/analysis/electrical_interface.md`](docs/hardware/analysis/electrical_interface.md) | Antarmuka elektrik |
| [`docs/hardware/analysis/hardware_risks.md`](docs/hardware/analysis/hardware_risks.md) | Risiko dan pertanyaan untuk desainer |
| [`docs/hardware/analysis/source_inventory.md`](docs/hardware/analysis/source_inventory.md) | Inventaris sumber dan konflik dokumen |
| [`docs/hardware/validation/drc_report.md`](docs/hardware/validation/drc_report.md) | Ringkasan DRC |
| [`docs/firmware/architecture.md`](docs/firmware/architecture.md) | Arsitektur dan alur data |
| [`docs/firmware/module_interfaces.md`](docs/firmware/module_interfaces.md) | API modul |
| [`docs/firmware/state_machine.md`](docs/firmware/state_machine.md) | State machine dan pertanyaan mekanik |
| [`docs/testing/test_plan.md`](docs/testing/test_plan.md) | Rencana pengujian |

Dokumen memakai label verifikasi (`NETLIST_VERIFIED`, `DATASHEET_VERIFIED`, `UNVERIFIED`, `CONFLICT`, dll.); artinya ada di `docs/hardware/README.md`.

## Aturan kerja

- Satu sumber GPIO: `include/palapa/config/board_pins.hpp`. Perubahan pin harus diikuti `gpio_mapping.md`.
- Jangan mengubah `kActuatorOutputsPermitted` menjadi `true` tanpa menyelesaikan risiko R-01, R-02, R-04, R-06 dan uji bangku (`docs/testing/test_plan.md`).
- Repo hardware (`palapa_controller_board`) hanya dibaca dari sini. Temuan masalah hardware dicatat di `hardware_risks.md` dan disampaikan ke desainer.
