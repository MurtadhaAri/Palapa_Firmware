# Distribusi Daya

Jalur +24 V, +5 V, dan +3.3 V pada PCB `palapa_controller_board`, siapa yang memakainya, dan asumsi yang belum terselesaikan.

**Sumber:** netlist (`+24V`, `+5V`, `+3.3V`, `GND`), `BOM.csv`, `kicad_pcb` (lebar trace), datasheet Songle SRD, SEAFLO 51, PG45, PG36, BTS7960, LM2596.

## Arsitektur (sesuai netlist)

```
 Baterai/PSU 24V ──J1──► +24V ──► K1.1 (COM relay) ──► K1.3 (NO) ──► PUMP_OUT ──J6.1──► pompa (+)
                          ├────► J7.1 ──► motor brush (+) ... (−) ──J7.2──► drain Q2 (low-side) ──► GND
                          ├────► D2 katoda (flyback)
                          └────► R10 ──► LED D3
 (24V ke modul BTS7960 + motor translasi: TIDAK lewat PCB ini)

 Modul buck eksternal 5V ──J4──► +5V ──► U1.21 (pin 5V DevKitC)
                          ├────► J2.7 (VCC modul BTS7960)
                          ├────► J5.2 (LCD + PCF8574)
                          ├────► K1.5 (koil relay, + D1 katoda)
                          └────► R11, R13 (LED 5V, LED pompa)

 DevKitC (regulator onboard) ──U1.1/U1.2 (3V3)──► +3.3V ──► J3.1 (encoder), J13.1 (UART), R5–R9 (pull-up), R12 (LED)
 GND: satu net GND bersama untuk 24V, 5V, 3.3V (zona tembaga)
```

## Rel daya

| Rel | Masuk dari | Pemakai di PCB | Pemakai di luar PCB | Status |
|---|---|---|---|---|
| `+24V` | `J1` (eksternal) | Kontak `K1`, `J7` (motor brush), `D2`, `R10`/`D3` | Pompa melalui `J6`. Modul BTS7960 dan motor translasi disuplai terpisah | `NETLIST_VERIFIED` |
| `+5V` | `J4` (eksternal) | `U1` pin 5V, koil `K1` (71.4 mA), `D4`, `D6`, `J2.7`, `J5.2` | Logika modul BTS7960, LCD + backpack PCF8574 | `NETLIST_VERIFIED` |
| `+3.3V` | Pin 3V3 `U1` (regulator DevKitC) | Pull-up `R5`–`R9`, LED `D5`, `J3.1`, `J13.1` | Encoder, perangkat UART eksternal | `NETLIST_VERIFIED`; sumber regulator `INFERRED` |
| `GND` | – | Semua | – | `NETLIST_VERIFIED` |

## Tidak ada konverter onboard

Netlist dan BOM **tidak memuat** buck converter, regulator 3.3 V, sekering, TVS, dioda proteksi polaritas, atau kapasitor bulk. `README.md` hardware menyebut buck 24V→5V onboard: itu `CONFLICT`, netlist yang berlaku. `J4` adalah **input** 5 V dari modul buck eksternal (LED `D4` berlabel "Buck Converter" di `BOM.md`). Datasheet `LM2596` ada di repo (3 A, Vin ≤ 40 V) tetapi modul buck yang dibeli `UNVERIFIED`.

`NOT_PRESENT_IN_CURRENT_DESIGN`: sekering di `J1`, proteksi polaritas terbalik, TVS/bulk capacitor, pemutus daya aktuator terkait E-Stop.

## Pemakai dan batas arus

| Pemakai | Rel | Arus | Sumber | Status |
|---|---|---|---|---|
| Pompa SEAFLO 51 (8 L boost system, 24 V) | +24V via relay | 5.5 A (3 GPM), 7 A (4 GPM), 9 A (5 GPM); sekering yang disarankan vendor 8.5 / 10.5 / 13.5 A. Arus start tidak tercantum. Varian dipakai: README hardware menyebut 5 GPM | Manual SEAFLO hal. 4 | `DATASHEET_VERIFIED`; varian `UNVERIFIED` |
| Relay `K1` kontak | – | 7 A @ 28 VDC resistif (Form C), 3 A @ 28 VDC induktif (L/R = 7 ms) | Songle SRD, tabel 7 | `DATASHEET_VERIFIED` |
| Motor brush PG36 | +24V via `Q2` | Rated 0.75 A, stall 7 A (TSL-36GP-555, rasio 27, 24 V) | TSL-36GP-555 spec hal. 3 | `DATASHEET_VERIFIED`; varian `UNVERIFIED` |
| Motor translasi PG45 (RS775) | +24V via modul BTS7960 | Beban nol 0.61 A, rated 6.5 A, stall 22.87 A (uji 24 V) | Datasheet PG45 | `DATASHEET_VERIFIED` |
| BTS7960 (IC) | – | Batas arus 43 A tipikal (fitur §1; `I_CLL0` 43 A / `I_CLH0` 60 A), VS 5.5–27.5 V, abs. max 45 V | BTS7960 §1, §3, §4.1, §4.3 | `DATASHEET_VERIFIED` |
| Koil `K1` (SRD-05VDC-SL-C) | +5V | 71.4 mA, 70 Ω, tarik ≤ 75 % (3.75 V) | Songle SRD tabel 6 | `DATASHEET_VERIFIED` |
| Encoder PG45 | +3.3V (J3) | 14 mA tipikal, 20 mA maks pada Vcc 4.5–24 V | Datasheet PG45 hal. 6 | Vcc `CONFLICT` |
| LCD 2004 + PCF8574 | +5V | Tidak diketahui (backlight dominan) | – | `UNVERIFIED` |
| DevKitC (5V) | +5V | Tidak diukur; konsumsi chip/Wi-Fi tidak dihitung di sini | – | `UNVERIFIED` |

Konsumsi 5 V yang diketahui dari datasheet: koil 71.4 mA + ±3 mA tiap LED (perkiraan `INFERRED`, arus LED dihitung dengan asumsi Vf ≈ 2 V). Modul buck 3 A (jika LM2596) tidak diperkirakan kekurangan kapasitas, tetapi total beban LCD/DevKitC belum terukur.

## Kapasitas jalur tembaga (kicad_pcb)

Lebar trace dibaca dari `.kicad_pcb` (segmen). Ketebalan tembaga tidak tercatat di file; perhitungan memakai 1 oz (35 µm) dan IPC-2221 untuk lapisan luar: `INFERRED`.

| Net | Lebar trace | Perkiraan IPC-2221 (1 oz, naik 10 °C / 20 °C) | Arus desain | Catatan |
|---|---|---|---|---|
| `+24V` | 2.5 mm | ≈ 4.6 A / 6.3 A | Pompa 5.5–9 A (via `+24V`→`K1`) | Pompa 4–5 GPM melebihi kapasitas trace |
| `PUMP_OUT` | 2.5 mm | ≈ 4.6 A / 6.3 A | 5.5–9 A | Sama |
| `BRUSH_OUT-` | 2.5 mm (sebagian 1.5 mm, 5 mm panjang) | ≈ 4.6 A / 6.3 A | 0.75 A, stall 7 A | Cukup untuk beban rated; stall tidak boleh berlangsung lama |
| `+5V`, `+3.3V` | 0.8 mm | ≈ 2 A / 2.8 A | < 1 A | Cukup |
| Sinyal | 0.3 mm | – | mA | Cukup |
| `GND` | Zona tembaga (5 zona) | – | Arus balik semua rel | Arus balik 24 V dan logika berbagi satu zona |

## Asumsi yang belum selesai

| # | Asumsi / pertanyaan | Status |
|---|---|---|
| P-1 | Modul buck 5 V: tipe, arus, ripple, apakah terisolasi dari 24 V | `UNVERIFIED` |
| P-2 | Pin 5V DevKitC saat USB juga tercolok (backfeed ke modul buck, atau sebaliknya). User guide DevKitC tidak ada di repo | `UNVERIFIED` |
| P-3 | Catu 24 V: baterai (tegangan pengisian bisa > 27.5 V) atau PSU. BTS7960 mengunci (overvoltage lockout) pada 27.6–30 V | `UNVERIFIED` |
| P-4 | Daya modul BTS7960 dan motor translasi (B+/B−) berasal dari titik mana, dan ground-nya bertemu di mana | `UNVERIFIED` |
| P-5 | Sekering dan proteksi polaritas pada `J1` ditambahkan di luar PCB atau tidak sama sekali | `NOT_PRESENT_IN_CURRENT_DESIGN` |
| P-6 | Regulator 3.3 V DevKitC cukup untuk encoder + perangkat UART eksternal | `UNVERIFIED` |
| P-7 | Ketebalan tembaga PCB (1 oz?) dan arus puncak start pompa | `UNVERIFIED` |
