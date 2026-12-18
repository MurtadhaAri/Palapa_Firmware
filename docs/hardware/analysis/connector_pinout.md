# Pinout Konektor Eksternal

Pinout `J1`–`J13` hasil verifikasi silang antara netlist dan skematik terhadap daftar awal brief. **Tidak ditemukan selisih.** Nomor pin = nomor pin KiCad pada konektor (pin 1 = penanda bernomor 1 pada footprint).

**Sumber:** `PALAPA_Hardware_Export/palapa_controller_board.net`, `Schematic_Diagram_All.png`, `BOM.csv` (footprint).

Semua baris berstatus `NETLIST_VERIFIED` kecuali disebut lain. Urutan fisik pin pada header 2×4 (`J2`) tidak diverifikasi terhadap modul BTS7960 fisik.

## Daya

| Konektor | Label BOM | Footprint | Pin | Net | Keterangan |
|---|---|---|---|---|---|
| `J1` | `24V_IN` | Terminal 5.08 mm | 1 | `+24V` | Masuk ke kontak relay `K1.1`, motor brush `J7.1`, `D2`, LED `D3`. **Tidak ke modul BTS7960** |
| | | | 2 | `GND` | |
| `J4` | `5V_IN` | Terminal 5.08 mm | 1 | `+5V` | Menyuplai pin 5V DevKitC (`U1.21`), `J2.7`, `J5.2`, koil `K1`, LED |
| | | | 2 | `GND` | |

## Aktuator

| Konektor | Label BOM | Footprint | Pin | Net | Keterangan |
|---|---|---|---|---|---|
| `J2` | `J_BTS7960` | Header 2×4, 2.54 mm | 1 | `M_TRANS_RPWM` | GPIO6 → RPWM |
| | | | 2 | `M_TRANS_LPWM` | GPIO7 → LPWM |
| | | | 3 | `M_TRANS_EN` | GPIO15 → R_EN (pin 3 dan 4 diparalel) |
| | | | 4 | `M_TRANS_EN` | GPIO15 → L_EN |
| | | | 5 | `NC` | Umumnya R_IS, tidak dibaca |
| | | | 6 | `NC` | Umumnya L_IS, tidak dibaca |
| | | | 7 | `+5V` | Catu logika modul |
| | | | 8 | `GND` | |
| `J6` | `RELAY_CON` | Terminal 5.08 mm | 1 | `PUMP_OUT` | +24V tersaklar via kontak `K1` (COM→NO, lihat bawah) |
| | | | 2 | `GND` | Negatif pompa |
| `J7` | `BRUSH_OUT` | Terminal 5.08 mm | 1 | `+24V` | Positif motor brush |
| | | | 2 | `BRUSH_OUT-` | Drain `Q2` (low-side), `D2` anoda |

Catatan `J2`: urutan RPWM, LPWM, R_EN, L_EN, R_IS, L_IS, VCC, GND sesuai konvensi modul BTS7960 umum (mis. IBT-2), tetapi **posisi pin header 2×4 pada modul yang dibeli belum diverifikasi** (`UNVERIFIED`, R-09). Daya motor translasi (B+/B−, M+/M−) tidak melewati PCB ini.

Relay `K1` (skematik, simbol `Relay:SANYOU_SRD_Form_C`): pin 1 = COM (+24V), pin 3 = NO (`PUMP_OUT`), pin 4 = NC (tidak terhubung), pin 2 dan 5 = koil (`PUMP_ACT`, +5V). Simbol menggambar bilah istirahat ke pin 4 (NC), jadi pompa mati saat koil tidak aktif: `SCHEMATIC_VERIFIED`. Pemetaan pad footprint terhadap kaki relay fisik **belum diverifikasi** (diagram pin pada datasheet Songle tidak bernomor), perlu uji kontinuitas.

## Sensor dan antarmuka

| Konektor | Label BOM | Footprint | Pin | Net | Keterangan |
|---|---|---|---|---|---|
| `J3` | `ENC_MTR` | JST-XH 4P | 1 | `+3.3V` | Catu encoder. Datasheet encoder meminta ≥ 4.5 V (R-05) |
| | | | 2 | `GND` | |
| | | | 3 | `ENC_TRANS_A` | GPIO17 |
| | | | 4 | `ENC_TRANS_B` | GPIO18 |
| `J5` | `LCD_I2C` | JST-XH 4P | 1 | `GND` | |
| | | | 2 | `+5V` | Catu modul LCD/PCF8574 |
| | | | 3 | `I2C_SDA` | GPIO4 |
| | | | 4 | `I2C_SCL` | GPIO5 |
| `J13` | `J_UART` | JST-XH 4P | 1 | `+3.3V` | Keluaran 3.3 V dari regulator DevKitC |
| | | | 2 | `UART_TX` | TX ESP32 (GPIO43) |
| | | | 3 | `UART_RX` | RX ESP32 (GPIO44) |
| | | | 4 | `GND` | |

## Input pengguna dan limit

Semua konektor JST-XH 2P: pin 1 = sinyal (dengan pull-up 10k ke +3.3V), pin 2 = `GND`.

| Konektor | Label BOM | Net pin 1 | GPIO | Pull-up |
|---|---|---|---|---|
| `J8` | `LIM_SW_F` | `LIM_SW_FRONT` | 10 | `R5` |
| `J9` | `LIM_SW_B` | `LIM_SW_BACK` | 11 | `R6` |
| `J10` | `BTN_START` | `BTN_START` | 12 | `R7` |
| `J11` | `BTN_STOP` | `BTN_STOP` | 13 | `R8` |
| `J12` | `BTN_ESTOP` | `BTN_ESTOP` | 14 | `R9` |

Limit switch TZ-8108 (seri TZ-8) memiliki kontak NO dan NC (11-12 NC, 13-14 NO; datasheet CNTD). Kontak yang dikabelkan ke `J8`/`J9` belum didokumentasikan.
