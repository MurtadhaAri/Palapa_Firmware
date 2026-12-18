# Antarmuka Elektrik

Analisis antarmuka ESP32-S3 ke driver, sensor, dan aktuator berdasarkan netlist dan datasheet yang tersedia. Fokus: apa yang harus dijaga firmware dan apa yang belum aman.

Label verifikasi dijelaskan di `README.md` folder ini. Angka yang tidak berasal dari datasheet lokal ditandai `UNVERIFIED`.

## Ringkasan

| Antarmuka | Kesimpulan | Status |
|---|---|---|
| PWM/EN ke BTS7960 | Level 3.3 V memenuhi VIH BTS7960. Tidak ada pull-down di PCB, pin mengambang saat boot. | `DATASHEET_VERIFIED` / lihat R-02 |
| PWM brush (IRLZ44N) | Penguatan gerbang pada 3.3 V tidak terjamin oleh datasheet yang tersedia. | `UNVERIFIED` (R-06) |
| Relay pompa | Driver `Q3` memadai untuk koil. Kontak relay di bawah arus pompa. | `CONFLICT` (R-04) |
| Encoder | Vcc 3.3 V di bawah minimum 4.5 V; keluaran open-collector tanpa pull-up di PCB. | `CONFLICT` (R-05) |
| I2C LCD | Pull-up modul ke 5 V mungkin menekan pin 3.3 V. VIH PCF8574 pada 5 V = 3.5 V > 3.3 V. | `UNVERIFIED` (R-03) |
| Input digital | Pull-up 10k ke 3.3 V. Aman untuk kontak kering. | `NETLIST_VERIFIED` |
| UART | 3.3 V, tanpa level shifter. Berbagi pin dengan konsol DevKitC. | `INFERRED` |

## 1. PWM dan enable ke BTS7960 (`J2`)

| Parameter | Nilai | Sumber |
|---|---|---|
| Tegangan logika IN/INH | abs. max 5.3 V; VIH max 2.0 V (IN) / 2.15 V (INH); VIL min 1.1 V | BTS7960 §3.0.2, §4.4 |
| Level ESP32 | VOH ≥ 0.8·VDD ≈ 2.64 V | ESP32-S3 Tabel 5-4 |
| Frekuensi PWM | hingga 25 kHz dengan active freewheeling | BTS7960 §1 |
| Dead time | Dibangkitkan di IC | BTS7960 §4.4.2 |
| Tegangan suplai VS | 5.5–27.5 V operasi, 45 V abs. max; overvoltage lockout 27.6–30 V | BTS7960 §4.1, §4.3.6 |
| Pembatas arus | 43 A tipikal; motor PG45 stall 22.87 A masih di bawah batas, tetapi arus stall terus-menerus membebani modul/PCB motor | BTS7960 §1; PG45 |

Implikasi firmware:
- `R_EN` dan `L_EN` dipaku ke satu GPIO (`M_TRANS_EN`). Menurunkan EN = mematikan kedua sisi (jalur stop paling bersih).
- Jangan menaikkan EN sebelum PWM kedua kanal bernilai 0, dan jangan menyalakan RPWM dan LPWM bersamaan (tembus arah). Dead time IC melindungi transisi, bukan perintah ganda.
- Tidak ada pull-down: saat reset GPIO6/7/15 mengambang (datasheet ESP32-S3, Pin Settings). Firmware hanya dapat mengamankan pin setelah `initVariant()`/`setup()`; selang waktu sebelum itu hanya bisa ditutup oleh perangkat keras (R-02).
- Pin 5/6 (`IS`) tidak terhubung: tidak ada pembacaan arus/diagnosis. Tidak ada deteksi stall dari perangkat keras.
- Pemetaan pin header `J2` pada modul fisik `UNVERIFIED` (R-09).

## 2. PWM motor brush (Q2 IRLZ44N)

Rangkaian (skematik/netlist): `GPIO8 → R4 100 Ω → gerbang Q2`; `R3 10k` gerbang ke GND; `Q2` source ke GND, drain ke `BRUSH_OUT-`; `D2 1N5822` katoda ke +24V, anoda ke `BRUSH_OUT-` (flyback melintasi motor, orientasi benar): `SCHEMATIC_VERIFIED`.

| Hal | Analisis | Status |
|---|---|---|
| Penguatan gerbang pada 3.3 V | Datasheet IRLZ44N tidak ada di repo. IRLZ44N adalah MOSFET logic-level, tetapi RDS(on) yang dijamin pabrikan ditetapkan pada VGS ≥ 4 V (pengetahuan umum, bukan dari datasheet lokal). Pada 3.3 V belum ada jaminan. Verifikasi: ukur VDS pada arus beban nyata. | `UNVERIFIED` |
| Disipasi | P = I²·RDS(on). Untuk beban rated 0.75 A (TSL-36GP-555) disipasi sangat kecil dengan RDS(on) realistis, tetapi stall 7 A tanpa heatsink tidak aman. `BOM.md` menyarankan heatsink. | `INFERRED` |
| Flyback | Tegangan balik `D2` 40 V melebihi 24 V nominal (28.8 V saat pengisian). Rating 3 A rata-rata berlaku (nilai umum 1N5822, tanpa datasheet lokal). Motor induktif PG36 memadai pada beban rated. | `UNVERIFIED` |
| Rise time gerbang | `R4` 100 Ω membatasi arus puncak gerbang pada 3.3 V ke ≤ 33 mA; frekuensi PWM brush tidak dibatasi oleh rangkaian pada kisaran kHz. | `INFERRED` |
| Boot | `R3` menarik gerbang LOW saat GPIO mengambang: aman. | `NETLIST_VERIFIED` |

Frekuensi PWM brush belum ditentukan dari mekanik. Default firmware 20 kHz (di atas pendengaran, di bawah 25 kHz), perlu dikonfirmasi saat uji bangku.

## 3. Relay pompa (`PUMP_TRIG`, `Q3`, `K1`)

| Hal | Analisis | Sumber / status |
|---|---|---|
| Rangkaian | `GPIO9 → R1 1k → basis Q3`, `R2 10k` pull-down basis, emitor GND, kolektor `PUMP_ACT`, koil `K1` (+5V ↔ `PUMP_ACT`), `D1 1N4007` flyback (katoda +5V), LED `D6` via `R13` | `NETLIST_VERIFIED` |
| Arus basis | ≈ (3.3 V − Vbe) / 1k ≈ 2.6 mA (Vbe ≈ 0.7 V diasumsikan) | `INFERRED` |
| Arus kolektor | 71.4 mA koil + ≈ 3 mA LED ≈ 75 mA. Datasheet PN2222A tidak ada di repo; arus ini jauh di bawah rating umum transistor ini. | `INFERRED`, rating `UNVERIFIED` |
| Koil | SRD-05VDC-SL-C: 5 V, 71.4 mA, 70 Ω, tarik ≤ 3.75 V, lepas ≥ 0.5 V | Songle tabel 6 |
| Waktu | Operate ≤ 10 ms, release ≤ 5 ms | Songle tabel 8 |
| Kontak | Form C: **7 A @ 28 VDC resistif, 3 A @ 28 VDC induktif**. `BOM.md` menulis 10 A @ 28 VDC: itu rating Form A | Songle tabel 7; `CONFLICT` |
| Beban | Pompa 24 V: 5.5 A (3 GPM), 7 A (4 GPM), 9 A (5 GPM), arus start tidak tercantum; beban motor DC (induktif). Tidak ada flyback/snubber pada `J6`. | SEAFLO hal. 4 |
| Kontak diam | Pompa OFF jika koil tidak aktif (COM ke NC yang kosong) | `SCHEMATIC_VERIFIED` |
| Boot | `R2` menahan `Q3` OFF saat GPIO9 mengambang | `NETLIST_VERIFIED` |

Kesimpulan: sisi driver koil aman. Sisi kontak relay **tidak boleh dianggap memadai** untuk pompa 4–5 GPM (R-04). Sistem pompa ini berisi pressure switch 60 PSI sendiri, sehingga arus berubah sesuai tekanan tangki dan pompa dapat menyala/mati sendiri saat relay ON.

## 4. Encoder (`J3`)

| Parameter (encoder magnetik seri PG45) | Nilai | Sumber |
|---|---|---|
| Vcc | 4.5–24 V | Datasheet PG45 hal. 6 |
| Arus suplai | 14 mA tipikal, 20 mA maks | idem |
| Keluaran | Open-collector NPN dengan pull-up 1–4.7 kΩ ke Vcc (resistor digambar di luar blok encoder) | idem (gambar rangkaian keluaran) |
| Resolusi | 7 pulsa/rev (7 PPR) per kanal, dua kanal A/B (kuadratur) | idem |
| Kecepatan edge | tr 0.5 µs, tf 0.2 µs (RL = 820 Ω) | idem |

- PPR 7 adalah resolusi **poros motor** (encoder dipasang pada motor RS-775, sebelum gearbox): `INFERRED` dari keterangan "installed on the motor of RS-545, 565, 775". Jumlah pulsa per putaran keluaran bergantung rasio gearbox. Datasheet PG45 lokal menyebut rasio 19.2; `README.md` hardware menyebut 1:263 (`CONFLICT`, R-10). Tidak ada angka PPR keluaran yang boleh dihardcode.
- `J3.1` memberi 3.3 V: di bawah Vcc minimum 4.5 V (`CONFLICT`, R-05). Perilaku Hall IC pada 3.3 V tidak dijamin.
- Output open-collector tanpa pull-up di PCB. Firmware default memakai pull-up internal ESP32 (≈ 45 kΩ tipikal, nilai umum) agar input tidak mengambang. Keputusan akhir (pull-up eksternal di PCB atau Vcc 5 V dengan pembagi/level shifter) milik desainer hardware. Frekuensi sinyal tanpa beban ≈ 1 kHz per kanal (`INFERRED`: 463 rpm × 19.2 ≈ 8.9 krpm di poros motor × 7 PPR; dengan rasio 263 dan 34 rpm hasilnya sama), jauh di bawah kemampuan interrupt ESP32.

## 5. Input digital (limit, tombol, E-Stop)

- Pull-up 10 kΩ ke 3.3 V (`R5`–`R9`), sisi lain ke GND lewat kontak kering: arus kontak ≈ 0.33 mA. Aman bagi kontak TZ-8 (rating 30 VDC / 3 A; arus basah minimum tidak ditentukan datasheet).
- Tidak ada kapasitor/RC debouncing di PCB, maka debounce di firmware (default 20 ms).
- Kabel panjang ke limit/tombol dengan pull-up 10 kΩ rentan terhadap derau dari motor. Tidak ada proteksi ESD/TVS di konektor `J8`–`J12`.
- Jenis kontak (NO/NC) tidak terdokumentasi. Default firmware: Start/Stop/limit aktif-LOW (NO), **E-Stop aktif-HIGH (NC)** agar kabel putus atau konektor lepas terbaca sebagai E-Stop. Konfigurasi di `board_pins.hpp`, perlu dikonfirmasi (R-07).

## 6. I2C LCD (`J5`)

| Hal | Analisis | Sumber / status |
|---|---|---|
| Pull-up | **Tidak ada resistor SDA/SCL di PCB.** Pull-up hanya ada jika backpack LCD memasangnya. | `NETLIST_VERIFIED` |
| Catu backpack | `J5.2` = +5 V | `NETLIST_VERIFIED` |
| Jika backpack punya pull-up ke 5 V | Pin ESP32-S3 (VIH maks VDD+0.3 V, tidak toleran 5 V) akan dibebani 5 V melalui pull-up: melanggar batas | `DATASHEET_VERIFIED` (batas); keberadaan pull-up `UNVERIFIED` |
| VIH PCF8574 | 0.7 × VCC. Pada VCC 5 V = 3.5 V; level high ESP32 ≈ 3.3 V berada di bawah VIH min | PCF8574 TI, tabel Recommended Operating Conditions |
| Kecepatan | I2C 100 kHz (standar) | PCF8574 |
| Alamat | 0x20–0x27 (PCF8574) atau 0x38–0x3F (PCF8574A); varian chip `UNVERIFIED` | PCF8574 |

Keputusan: firmware **tidak menginisialisasi I2C/LCD** (`kLcdI2cElectricallyVerified = false`). Opsi untuk desainer: (a) level shifter dua arah (tipe BSS138) antara 3.3 V dan 5 V, (b) hapus pull-up 5 V pada backpack dan beri pull-up 3.3 V, dengan PCF8574 dicatu 3.3 V dan LCD tetap 5 V (perlu verifikasi tegangan kontras/enable HD44780), atau (c) lanjut tanpa LCD memakai log serial. LCD tidak diimplementasikan sampai salah satu opsi dikonfirmasi.

## 7. UART (`J13`)

TX/RX adalah UART0 (GPIO43/44) pada level 3.3 V, dengan `J13.1` = 3.3 V. Perangkat luar 5 V harus memakai level shifter. UART0 juga menjadi konsol default dan pin jembatan USB-UART DevKitC (`INFERRED`). Jangan menyambungkan perangkat aktif ke `J13` saat memprogram lewat port UART DevKitC.

## 8. LED status

`GPIO21 → R15 470 Ω → D8`: arus ≈ 3 mA (Vf ≈ 2 V diasumsikan). Dipakai sebagai heartbeat firmware. `D7` (LED brush) langsung di `M_BRUSH_PWM` lewat `R14` 1k (≈ 1.3 mA).
