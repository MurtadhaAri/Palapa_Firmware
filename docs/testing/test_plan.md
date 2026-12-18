# Rencana Pengujian

Strategi uji firmware dan hardware PALAPA. Tiga tingkat: uji logika di PC, pemeriksaan hardware tanpa daya aktuator, dan uji bangku bertahap.

## Status saat ini

| Tingkat | Status |
|---|---|
| A. Uji logika di PC (`native`) | **Ada, 15 tes lulus** |
| B. Build firmware | **Lulus** (`esp32s3_devkitc`, tanpa warning `-Wall -Wextra`) |
| C. Pemeriksaan hardware tanpa aktuator | Belum dilakukan |
| D. Uji bangku bertahap | Belum dilakukan. Dikunci interlock |

Tidak ada pengujian pada ESP32 atau PCB fisik yang dilakukan sejauh ini. Firmware belum pernah di-upload.

## A. Uji logika di PC

```bash
~/.platformio/penv/bin/pio test -e native
```

Berkas `test/test_logic/test_main.cpp` (Unity). Hanya modul tanpa dependensi Arduino.

| Modul | Yang diuji |
|---|---|
| `Debouncer` | Glitch pendek diabaikan, perubahan stabil diterima, overflow `millis()` |
| `quadratureStep` | Maju (A mendahului B) +4 per siklus, mundur −4, lompatan tidak valid 0 |
| `IntervalTimer` | Periode dan panggilan pertama |
| `StateMachine` | Boot→Init→Idle, E-Stop mengalahkan semua, E-Stop lepas lewat Init, fault terkunci |
| `SafetyService` | Kunci E-Stop sampai reset, reset ditolak saat E-Stop ditekan, fault pertama dipertahankan |

Belum tercakup: semua driver yang memanggil `digitalWrite`/`ledc*`/ISR, `InputService`, `RobotController` (bergantung Arduino). Menambahnya memerlukan abstraksi GPIO atau uji di perangkat.

## B. Build

```bash
~/.platformio/penv/bin/pio run -e esp32s3_devkitc
```

Kriteria: sukses tanpa warning (`-Wall -Wextra` aktif). `pio check` (cppcheck) **gagal dijalankan** di mesin ini: paket `tool-cppcheck` di `~/.platformio/packages` tidak berisi biner `cppcheck`. Analisis statis hanya berupa peringatan kompilator sampai alat itu diperbaiki.

## C. Pemeriksaan hardware (tanpa daya 24 V, ESP32 dilepas)

| # | Uji | Kriteria |
|---|---|---|
| C-1 | Kontinuitas netlist: tiap pin `J1`–`J13` ke pin `U1` sesuai `connector_pinout.md` | Sama dengan netlist |
| C-2 | Resistansi: `+5V`↔`GND`, `+24V`↔`GND`, `+3.3V`↔`GND` | Tidak hubung singkat |
| C-3 | Pad relay `K1`: pin mana COM/NO/NC terhadap kaki fisik | NO ke `PUMP_OUT`, pompa mati bila koil mati |
| C-4 | Urutan pin header `J2` vs label modul BTS7960 | Cocok (R-09) |
| C-5 | Orientasi dioda `D1`, `D2`, LED, `Q2`, `Q3` | Sesuai skematik |
| C-6 | Backpack LCD: ukur level SDA/SCL dan keberadaan pull-up | Keputusan R-03 |
| C-7 | Kontak limit/tombol/E-Stop: NO atau NC | Isi R-07 |

## D. Uji bangku bertahap (setelah R-01, R-02, R-04, R-06 ditangani)

Urutan; berhenti di langkah yang gagal. Selalu dengan catu terbatas arus dan seseorang menjaga pemutus daya. Langkah D-6 sampai D-10 memerlukan sketsa uji bangku terpisah yang memanggil driver (belum ada): `RobotController` tidak pernah menyalakan aktuator.

| # | Uji | Syarat sebelumnya | Kriteria |
|---|---|---|---|
| D-1 | Daya 5 V saja, ESP32 menyala | C-2 | Log boot, state `IDLE`, LED heartbeat 1 Hz |
| D-2 | Pin aktuator saat reset dengan osiloskop/multimeter | D-1 | GPIO6/7/8/9/15 rendah segera setelah boot; catat lonjakan saat reset (R-02) |
| D-3 | Input: tekan Start, Stop, E-Stop, tiap limit | C-7 | Log `[STATUS]` sesuai; kabel E-Stop dicabut = `EMERGENCY_STOP` |
| D-4 | Reset E-Stop | D-3 | Lepas E-Stop + Start → `INITIALIZATION` → `IDLE` |
| D-5 | Encoder diputar tangan (motor tanpa daya) | – | Hitungan bertambah/berkurang sesuai arah, tidak ada hitungan liar (R-05) |
| D-6 | Relay pompa: set `kActuatorOutputsPermitted` pada build uji, **beban pengganti** (lampu 24 V, bukan pompa) | C-3 | Relay klik; kontak menutup ke `J6` |
| D-7 | Brush: beban pengganti, ukur VDS `Q2` pada VGS 3.3 V | D-6 | VDS rendah pada arus rated (R-06) |
| D-8 | BTS7960 tanpa motor, 12 V dulu, kedua sisi bergantian | C-4 | Tidak ada tembus arah; EN rendah = keluaran mati |
| D-9 | Motor translasi tanpa beban, duty kecil, tangan di pemutus daya | D-8 | Arah terpetakan; catat RPWM = arah mana (mekanik) |
| D-10 | Pompa nyata, ukur arus start dan arus operasi | R-04 selesai | Di bawah rating kontak dengan margin |

Hasil uji dicatat di dokumen baru `docs/testing/results/` (belum ada). Setiap kolom "Kriteria" yang lulus boleh dipakai untuk meningkatkan status `UNVERIFIED` menjadi terverifikasi di dokumen hardware.
