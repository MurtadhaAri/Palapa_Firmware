# Pemetaan GPIO ESP32-S3

Pemetaan final GPIO `U1` (ESP32-S3-DevKitC) hasil verifikasi terhadap netlist dan skematik. Sumber tunggal di firmware: `include/palapa/config/board_pins.hpp`.

**Sumber:** `PALAPA_Hardware_Export/palapa_controller_board.net` (diparse seluruhnya), skematik `.kicad_sch`, `ESP32_PCB_PIN.png`. Datasheet: `esp32-s3_datasheet_en.pdf` (Tabel 3-1 strapping, tabel Pin Settings, Tabel 5-1).

Ketiga nomor yang berbeda:
- **GPIO** = nomor GPIO chip (yang dipakai firmware).
- **Pin simbol** = nomor pin `U1` di KiCad (1–44). Ini bukan posisi header fisik.
- **Posisi header fisik** DevKitC `INFERRED` dari urutan simbol; belum diverifikasi karena user guide DevKitC tidak ada di repo.

## Pemetaan terpakai

Arah dilihat dari ESP32. Semua level logika 3.3 V di sisi ESP32.

| GPIO | Pin simbol | Net | Tujuan (komponen / konektor) | Arah | Pull di PCB | Aktif | Status |
|---|---|---|---|---|---|---|---|
| 4 | 4 | `I2C_SDA` | `J5.3` (LCD) | I/O open-drain | **Tidak ada** | – | `NETLIST_VERIFIED` |
| 5 | 5 | `I2C_SCL` | `J5.4` (LCD) | Output open-drain | **Tidak ada** | – | `NETLIST_VERIFIED` |
| 6 | 6 | `M_TRANS_RPWM` | `J2.1` (BTS7960 RPWM) | Output PWM | **Tidak ada** | High = duty | `NETLIST_VERIFIED` |
| 7 | 7 | `M_TRANS_LPWM` | `J2.2` (BTS7960 LPWM) | Output PWM | **Tidak ada** | High = duty | `NETLIST_VERIFIED` |
| 8 | 12 | `M_BRUSH_PWM` | `R4` (100 Ω) → gerbang `Q2`; `R14` → LED `D7` | Output PWM | `R3` 10k pull-down di gerbang | High = MOSFET ON | `NETLIST_VERIFIED` |
| 9 | 15 | `PUMP_TRIG` | `R1` (1k) → basis `Q3` | Output | `R2` 10k pull-down di basis | High = relay ON | `NETLIST_VERIFIED` |
| 10 | 16 | `LIM_SW_FRONT` | `J8.1`, `R5` | Input | `R5` 10k pull-up 3.3 V | Polaritas `UNVERIFIED` | `NETLIST_VERIFIED` |
| 11 | 17 | `LIM_SW_BACK` | `J9.1`, `R6` | Input | `R6` 10k pull-up 3.3 V | Polaritas `UNVERIFIED` | `NETLIST_VERIFIED` |
| 12 | 18 | `BTN_START` | `J10.1`, `R7` | Input | `R7` 10k pull-up 3.3 V | Polaritas `UNVERIFIED` | `NETLIST_VERIFIED` |
| 13 | 19 | `BTN_STOP` | `J11.1`, `R8` | Input | `R8` 10k pull-up 3.3 V | Polaritas `UNVERIFIED` | `NETLIST_VERIFIED` |
| 14 | 20 | `BTN_ESTOP` | `J12.1`, `R9` | Input | `R9` 10k pull-up 3.3 V | Polaritas `UNVERIFIED` | `NETLIST_VERIFIED` |
| 15 | 8 | `M_TRANS_EN` | `J2.3` dan `J2.4` (R_EN, L_EN) | Output | **Tidak ada** | High = driver enable | `NETLIST_VERIFIED` |
| 17 | 10 | `ENC_TRANS_A` | `J3.3` | Input | **Tidak ada** | – | `NETLIST_VERIFIED` |
| 18 | 11 | `ENC_TRANS_B` | `J3.4` | Input | **Tidak ada** | – | `NETLIST_VERIFIED` |
| 21 | 27 | `SYS_STATUS` | `R15` (470 Ω) → LED `D8` | Output | – | High = LED ON | `NETLIST_VERIFIED` |
| 43 | 43 | `UART_TX` | `J13.2` | Output (U0TXD) | – | – | `NETLIST_VERIFIED` |
| 44 | 42 | `UART_RX` | `J13.3` | Input (U0RXD) | – | – | `NETLIST_VERIFIED` |

Pemetaan awal dari brief sama persis dengan netlist: **tidak ada selisih** pada 17 GPIO ini. Net pada pad `U1` di `.kicad_pcb` juga sama dengan netlist (semua 139 pad diperiksa), jadi konektivitas ini juga `PCB_VERIFIED`; arti fisik tetap belum diuji.

Polaritas input: pull-up ke 3.3 V berarti kontak NO ke GND menghasilkan LOW saat ditekan. Jenis kontak yang benar-benar terpasang (NO/NC) tidak terdokumentasi, jadi polaritas dibuat konfigurable di firmware (lihat `hardware_risks.md`, R-07).

## Pembatasan pin ESP32-S3 dan konflik

| Topik | Temuan | Status |
|---|---|---|
| Strapping pin (GPIO0, 3, 45, 46) | Tidak ada yang dipakai. Semua `unconnected` di netlist. | `DATASHEET_VERIFIED` (Tabel 3-1) |
| Kondisi reset GPIO4–18, 21 | Tabel Pin Settings: tanpa pull-up/pull-down internal saat reset (floating). Hanya GPIO43/44 (U0TXD/U0RXD) punya WPU. Artinya output tanpa pull-down eksternal (GPIO6, 7, 15) mengambang saat boot. | `DATASHEET_VERIFIED` |
| GPIO43/44 | Pin UART0 yang sama dengan konsol/log boot. Di DevKitC kedua pin ini umumnya juga terhubung ke chip USB-UART. Colokan `J13` dan kabel USB-UART bersamaan dapat berbenturan. | `INFERRED` (skematik DevKitC tidak ada di repo) |
| GPIO11–14, 17, 18 (ADC2) | Net tidak dipakai sebagai analog, jadi batasan ADC2 + Wi-Fi tidak berlaku. | `DATASHEET_VERIFIED` |
| GPIO19/20 | USB D-/D+ native, tidak terhubung. Bebas untuk USB CDC. | `NETLIST_VERIFIED` |
| GPIO35–37 | Dipakai PSRAM octal pada varian N8R8/N16R8. Tidak terpakai di PCB. Varian modul pada U1 belum diketahui. | `UNVERIFIED` |
| Tegangan pin | Input maks VDD+0.3 V (VIH min 0.75×VDD; abs. max pin daya 3.6 V, Tabel 5-1). Tidak toleran 5 V. | `DATASHEET_VERIFIED` (Tabel 5-4) |
| Arus pin | IOH 40 mA / IOL 28 mA per pin (kondisi uji datasheet), akumulasi maks 1500 mA. Semua beban GPIO di PCB < 5 mA. | `DATASHEET_VERIFIED` |
| Konflik antar-GPIO | Tidak ada net yang berbagi GPIO. Tidak ada peripheral (LEDC/PCNT/I2C/UART) yang bentrok pada pin terpilih. | `NETLIST_VERIFIED` |

## GPIO tersedia (tidak terhubung)

`GPIO1, 2, 3, 16, 19, 20, 35–42, 45–48`, `GPIO0`, `CHIP_PU` (net `unconnected`). Kandidat untuk float switch (lihat `hardware_risks.md`, R-12): **bukan alokasi**, hanya daftar bebas. Hindari GPIO0/3/45/46 (strapping).

## Perbedaan nama net vs fungsi

- `J13` pin 2 berlabel `UART_TX` = TX milik ESP32. Perangkat luar harus menyambung RX-nya ke pin 2 (jangan disilang ulang di kabel).
- `M_TRANS_EN` mengikat `R_EN` dan `L_EN` sekaligus; keduanya tidak dapat dikontrol terpisah.
