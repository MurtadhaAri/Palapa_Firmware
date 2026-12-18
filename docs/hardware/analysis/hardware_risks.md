# Daftar Risiko Hardware

Risiko elektrik, asumsi belum terverifikasi, dan konfirmasi yang dibutuhkan dari desainer hardware (Akira). ID risiko (`R-xx`) dirujuk oleh dokumen dan kode lain.

Tingkat: **Kritis** = bahaya keselamatan/kerusakan nyata bila dioperasikan apa adanya; **Tinggi** = kemungkinan kegagalan fungsi/kerusakan; **Sedang**; **Rendah**.

Firmware ini tidak menyelesaikan risiko perangkat keras. Mitigasi firmware hanya mengurangi dampak dan tidak menggantikan perbaikan hardware. Tidak ada klaim sertifikasi keselamatan.

## Register

| ID | Tingkat | Risiko | Bukti | Mitigasi firmware saat ini | Tindakan hardware / konfirmasi |
|---|---|---|---|---|---|
| R-01 | **Kritis** | **E-Stop hanya input GPIO14.** Tidak ada rangkaian yang memutus daya aktuator secara independen dari firmware. Bila firmware hang atau ESP32 reset, aktuator tidak otomatis mati karena E-Stop. | Netlist: `BTN_ESTOP` hanya ke `J12`, `R9`, `U1.20`. Tidak ada kontaktor/relay pemutus. | E-Stop dibaca terus-menerus, mengunci state `EMERGENCY_STOP` dan mematikan semua keluaran. Ini **bukan** pengaman. | Tambahkan pemutus daya hardware (kontak NC E-Stop seri dengan catu 24 V ke BTS7960, relay pompa, dan motor brush) yang bekerja tanpa firmware. Kebutuhan teknik terbuka (`NOT_PRESENT_IN_CURRENT_DESIGN`). |
| R-02 | Tinggi | **Keluaran tanpa pull-down mengambang saat reset/boot:** `M_TRANS_RPWM` (GPIO6), `M_TRANS_LPWM` (GPIO7), `M_TRANS_EN` (GPIO15). Selama bootloader/ROM (±ratusan ms) status modul BTS7960 tak tentu. Hanya `Q2` (R3) dan `Q3` (R2) yang punya pull-down. | Netlist: tidak ada resistor pada ketiga net. ESP32-S3 Pin Settings: GPIO4–18 tanpa pull saat reset. Bergantung apakah modul BTS7960 punya pull-down sendiri (`UNVERIFIED`). | `initVariant()` + `setup()` langsung menjadikan semua keluaran LOW. Tidak dapat menutup jeda sebelum itu. | Pull-down 10 kΩ pada GPIO6, 7, 15 (atau pastikan modul punya). |
| R-03 | Tinggi | **I2C 3.3 V vs LCD 5 V.** `J5` memberi +5 V ke backpack; tidak ada pull-up di PCB. Bila backpack memiliki pull-up ke 5 V, GPIO4/5 (tidak toleran 5 V) dibebani 5 V. VIH PCF8574 pada 5 V = 3.5 V, di atas level high ESP32. | Netlist (`I2C_SDA/SCL` hanya `J5`, `U1`); PCF8574 TI tabel Recommended Operating Conditions; ESP32-S3 Tabel 5-4. | LCD/I2C **tidak diinisialisasi** (`kLcdI2cElectricallyVerified = false`). | Ukur tegangan SDA/SCL pada backpack yang dipakai; pasang level shifter I2C atau ubah pull-up ke 3.3 V. Konfirmasi alamat dan varian chip (PCF8574/A). |
| R-04 | Tinggi | **Kontak relay di bawah arus pompa.** SRD Form C: 7 A resistif / 3 A induktif @ 28 VDC. Pompa SEAFLO 24 V: 5.5 / 7 / 9 A (3/4/5 GPM), arus start tidak diketahui, tanpa flyback di `J6`. `BOM.md` salah menyebut 10 A. | Songle tabel 7; SEAFLO hal. 4; `BOM.md`. | Relay terkunci OFF (`kActuatorOutputsPermitted = false`). | Konfirmasi varian pompa dan ukur arus start; ganti dengan relay/SSR/kontaktor ≥ arus start dengan margin, tambahkan dioda/snubber pada pompa. Koreksi `BOM.md`. |
| R-05 | Tinggi | **Encoder:** Vcc minimum 4.5 V, `J3.1` = 3.3 V. Keluaran open-collector, tanpa pull-up di PCB. | Datasheet PG45 hal. 6; netlist `+3.3V`, `ENC_TRANS_A/B`. | Pull-up internal ESP32 (default); pembacaan hanya baca. Hasil dianggap `UNVERIFIED`. | Uji encoder pada 3.3 V; bila tidak bekerja, beri 5 V ke encoder dengan pull-up 3.3 V (dari 3.3 V) pada A/B. |
| R-06 | Sedang | **IRLZ44N pada gerbang 3.3 V:** RDS(on) terjamin pada VGS lebih tinggi; pada 3.3 V tidak dijamin (datasheet tidak ada). Panas saat arus tinggi. | Netlist (`R4`, `R3`, `Q2`). Tidak ada datasheet Q2. | Brush terkunci OFF. | Tambahkan datasheet IRLZ44N ke repo; ukur VDS pada arus beban rated; pertimbangkan driver gerbang atau MOSFET dengan VGS(th) lebih rendah. |
| R-07 | Sedang | **Polaritas input tidak terdokumentasi:** NO atau NC pada limit TZ-8108, Start/Stop, dan E-Stop XB2. | `J8`–`J12` dengan pull-up 10k. | Polaritas konfigurable di `board_pins.hpp`. Default E-Stop aktif-HIGH (NC, fail-safe). | Konfirmasi kontak yang dikabelkan. E-Stop wajib NC. |
| R-08 | Tinggi | **Tidak ada proteksi catu:** tanpa sekering, proteksi polaritas terbalik, TVS, atau kapasitor bulk. Jalur 24 V ke modul BTS7960 dan motor translasi tidak melalui PCB (tidak terdokumentasi). BTS7960 mengunci di > 27.6 V (pengisian baterai 24 V bisa melebihi). | BOM/netlist; BTS7960 §4.3.6. | – | Dokumentasikan skema kabel daya penuh; tambahkan sekering dan proteksi; konfirmasi sumber 24 V (baterai/PSU). |
| R-09 | Sedang | **Urutan pin header `J2` vs modul BTS7960 fisik** belum dicocokkan (header 2×4). Salah urut dapat memberi 5 V ke pin salah atau membalik fungsi RPWM/LPWM. | `BOM.csv` (PinHeader_2x04); netlist. | – | Cocokkan label modul dengan `J2` sebelum menyambungkan modul. |
| R-10 | Sedang | **Konflik dokumen:** rasio PG45 (19.2 vs 263), kecepatan PG36 (222 vs 296 rpm, 12 V vs 24 V), buck onboard, rating relay. Parameter gerak (PPR keluaran, jarak per hitungan) tidak boleh dihitung sebelum ini selesai. | `README.md` vs datasheet (lihat `source_inventory.md`). | Tidak ada konstanta rasio di firmware. | Konfirmasi tipe motor yang benar-benar terpasang (label motor) dan perbarui README hardware. |
| R-11 | Sedang | **Trace 24 V / `PUMP_OUT` 2.5 mm** memperkirakan ≈ 4.6–6.3 A (1 oz, kenaikan 10–20 °C). Pompa 4–5 GPM melebihi ini; stall brush 7 A hanya boleh singkat. | `kicad_pcb` (lebar segmen). Tembaga 1 oz `UNVERIFIED`. | – | Konfirmasi tebal tembaga; tebalkan trace, jumper kabel, atau solder tambahan. |
| R-12 | Sedang | **Float switch tidak ada** pada PCB. Pompa dapat berjalan tanpa air. Tidak ada GPIO yang dialokasikan. | Netlist: tidak ada net float/level. | Tidak ada. | Putuskan sensor level dan pilih GPIO bebas (`gpio_mapping.md`). `NOT_PRESENT_IN_CURRENT_DESIGN`. |
| R-13 | Rendah | **UART0 `J13` bersama konsol/USB-UART.** Perangkat aktif di `J13` dapat bentrok saat flashing atau logging. | Datasheet ESP32-S3 (U0TXD/U0RXD); DevKitC `INFERRED`. | Log memakai `Serial` (UART0 atau USB CDC sesuai build flag). | Gunakan port USB native untuk log bila `J13` dipakai. |
| R-14 | Sedang | **Tidak ada pengukuran arus/stall.** Pin `IS` modul BTS7960 `NC` (J2.5/6). Tidak ada deteksi stall selain encoder. | Netlist. | – | Pertimbangkan menyambung `IS` ke ADC (dengan pembagi) atau memakai encoder untuk deteksi stall. |
| R-15 | Rendah | **Varian ESP32-S3-DevKitC (N8/N16R8, dsb.) dan jalur daya 5 V + USB** (backfeed) tidak terdokumentasi. User guide DevKitC tidak ada di repo. | BOM: "ESP32-S3-DevKitC" tanpa varian. | Target PlatformIO `esp32-s3-devkitc-1` (generik). | Konfirmasi varian modul dan jangan mencolok USB bersamaan dengan 5 V `J4` sampai backfeed terverifikasi. |
| R-16 | Rendah | **DRC lulus belum berarti PCB tervalidasi.** DRC memuat 29 peringatan (lib_footprint, silkscreen) dan memeriksa aturan geometri, bukan fungsi. | `DRC_Report_ForPCBPALAPA.rpt`. | – | Pengujian fisik (kontinuitas, daya bertahap) di `docs/testing/test_plan.md`. |
| R-17 | Rendah | **Datasheet tidak ada:** IRLZ44N, PN2222A, 1N4007, 1N5822. Spesifikasi komponen ini `UNVERIFIED`. | `datasheet/`. | – | Tambahkan datasheet ke repo hardware. |

## Pertanyaan untuk desainer hardware (Akira)

1. Bagaimana E-Stop memutus daya aktuator? Apakah akan ada kontaktor/relay pemutus independen? (R-01)
2. Apakah modul BTS7960 yang dipakai memiliki pull-down di RPWM/LPWM/R_EN/L_EN? Tipe modul? Susunan pin `J2` vs label modul? (R-02, R-09)
3. Modul LCD/backpack apa? Apakah SDA/SCL di-pull-up ke 5 V? Adakah level shifter yang direncanakan? (R-03)
4. Varian pompa SEAFLO (3/4/5 GPM) dan arus start terukur? Relay/kontaktor pengganti? (R-04)
5. Jenis encoder terpasang, dicatu 3.3 V atau 5 V, pull-up A/B? (R-05)
6. Kontak limit/tombol/E-Stop yang dikabelkan (NO/NC)? (R-07)
7. Jalur catu 24 V modul BTS7960 dan titik GND bersama; sekering dan proteksi polaritas? (R-08)
8. Tipe motor PG45/PG36 yang terpasang (label), sehingga rasio dan kecepatan benar. (R-10)
9. Apakah float switch akan ditambahkan, dan di GPIO mana? (R-12)
