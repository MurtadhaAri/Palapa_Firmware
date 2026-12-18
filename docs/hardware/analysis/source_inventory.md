# Inventaris Sumber Hardware

Daftar sumber hardware yang diperiksa langsung (bukan dari ringkasan), lokasi aslinya, dan status. Dibuat dari audit 2026-12-19.

Repositori referensi (read-only): `/home/murtadha/Documents/palapa_controller_board` (desainer: Akira).
Repositori kerja: `/home/murtadha/Documents/Palapa_Firmware`.

## Inventaris

| Sumber | Lokasi aktual | Fungsi | Status |
|---|---|---|---|
| Skematik (KiCad 10.0.0) | `palapa_controller_board/palapa_controller_board/palapa_controller_board.kicad_sch` (repo hardware) | Desain elektrik | Tersedia |
| Netlist | `PALAPA_Hardware_Export/palapa_controller_board.net` (repo firmware, juga di dalam ZIP repo hardware) | Konektivitas | Tersedia |
| PCB | `palapa_controller_board/palapa_controller_board/palapa_controller_board.kicad_pcb` (repo hardware) | Layout fisik, lebar trace | Tersedia |
| Proyek KiCad | `palapa_controller_board.kicad_pro`, `.kicad_prl` (repo hardware) | Konfigurasi proyek | Tersedia |
| BOM (ringkas) | `BOM.md` (repo hardware) | Identitas komponen, catatan belanja | Tersedia |
| BOM (CSV) | `palapa_controller_board/palapa_controller_board/BOM.csv` (repo hardware) | Ekspor KiCad (40 baris) | Tersedia |
| Gerber | `palapa_controller_board/palapa_controller_board/gerber/` dan `..._gerber_spectra.zip` (repo hardware) | Produksi PCB | Tersedia (tidak diperiksa) |
| Datasheet | `datasheet/` (identik di kedua repo, 14 PDF) | Spesifikasi komponen | Sebagian (lihat bawah) |
| DRC | `PALAPA_Hardware_Export/DRC_Report_ForPCBPALAPA.rpt` | Validasi PCB | Tersedia |
| Gambar ekspor | `PALAPA_Hardware_Export/*.png`, `palapa_controller_board.pdf` | Visualisasi skematik, PCB 2D/3D | Tersedia |
| ZIP ekspor | `PALAPA_Hardware_Export.zip` (kedua repo) | Arsip ekspor | Tersedia, MD5 identik dengan folder hasil ekstrak |

Folder `PALAPA_Hardware_Export/` di repo firmware identik byte-per-byte dengan isi ZIP (dibandingkan dengan `diff -r`). ZIP tidak diekstrak ulang ke lokasi kerja.

Isi `PALAPA_Hardware_Export/`: netlist `.net`, DRC `.rpt`, `palapa_controller_board.pdf` (skematik), `Schematic_Diagram_{1,2,3,All}.png`, `ESP32_PCB_PIN.png`, `PCB_Editor_Kicad_View.png` (PCB 2D), `PCB3D_Top.png`, `PCB3D_Bottom.png`.

## Datasheet yang tersedia vs komponen di BOM

| Komponen (BOM) | Datasheet lokal | Catatan |
|---|---|---|
| U1 ESP32-S3-DevKitC | `ESP32-S3/esp32-s3_datasheet_en.pdf`, `esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf` | User guide DevKitC-1 (skematik board, jalur USB/5V) **tidak ada** |
| K1 SANYOU SRD Form C | `MODUL-RELAY_MOSFET/Songle_SRD_Relay_Datasheet.pdf` | Diagram pin tidak bernomor |
| Q2 IRLZ44N | **Tidak ada** | Spesifikasi `UNVERIFIED` |
| Q3 PN2222A | **Tidak ada** | Spesifikasi `UNVERIFIED` |
| D1 1N4007, D2 1N5822 | **Tidak ada** | `UNVERIFIED` |
| Modul BTS7960 (di luar PCB) | `DRIVER-MOTOR_BTS7960/BTS7960_Infineon_Datasheet.pdf` | Datasheet IC, bukan modul. Varian modul `UNVERIFIED` |
| LCD 2004 + PCF8574 (di luar PCB) | `DISPLAY_LCD2004_I2C/` (PCF8574 TI, HD44780U) | Skematik backpack tidak ada |
| Motor translasi PG45 | `MOTOR-DC_PG45/dataheet pg45 www.brontoseno.pdf` | Termasuk encoder 7 PPR |
| Motor brush PG36 | `MOTOR-DC_PG36/FAPG36.pdf`, `TSL-36GP-555_Product_Specification.pdf` | Dua vendor, varian pasti `UNVERIFIED` |
| Pompa | `POMPA-AIR_SEAFLO/SEAFLO_51-Series_Manual.pdf` | PDF berupa gambar (tanpa teks), dibaca visual |
| Limit switch | `LIMIT-SWITCH_TZ-8108/TZ-8108_Limit_Switch_Datasheet.pdf` | PDF berupa gambar, dibaca visual (seri TZ-8) |
| Tombol/E-Stop | `TOMBOL_START-STOP-ESTOP/Schneider_Easy_Harmony_XB2_Datasheet.pdf` | Katalog seri, tipe tombol/kontak pasti `UNVERIFIED` |
| Buck 24V→5V (eksternal) | `STEP-DOWN_CONVERTER/LM2596_StepDown_Voltage_Regulator_TI.pdf` | Tidak ada di BOM/netlist. Modul yang dipakai `UNVERIFIED` |
| Optocoupler PC817 | `OPTOCOUPLER_PC817/Sharp_PC817_Datasheet.pdf` | `NOT_PRESENT_IN_CURRENT_DESIGN` (tidak ada di netlist/BOM) |

## Duplikat, konflik, dan kekurangan

| # | Temuan | Status |
|---|---|---|
| 1 | Datasheet dan ZIP ekspor duplikat di kedua repo (identik). Repo firmware memegang salinan kerja. | Informasi |
| 2 | `README.md` hardware menyebut buck converter 24V→5V onboard. Netlist/BOM tidak memuatnya; 5V masuk lewat konektor `J4`. | `CONFLICT` (netlist menang) |
| 3 | `README.md` hardware: PG45 rasio 1:263, 34 RPM. Datasheet PG45 lokal: rasio 19.2, 463 RPM tanpa beban. | `CONFLICT` |
| 4 | `README.md` hardware: PG36 222 RPM @24V rasio 1:27. FAPG36: 222 RPM adalah beban nol di **12 V**. TSL-36GP: 296 RPM beban nol di 24 V. | `CONFLICT` |
| 5 | `BOM.md`: relay "10A @ 28VDC". Datasheet SRD Form C: 7A 28VDC (10A 28VDC hanya Form A). | `CONFLICT` (datasheet menang) |
| 6 | Encoder PG45 butuh Vcc 4.5–24 V, `J3` memberi +3.3 V. | `CONFLICT` |
| 7 | Datasheet Q2, Q3, D1, D2 tidak ada di repo. | Kekurangan |
| 8 | Tidak ada dokumen mekanik (arah gerak, posisi home, panjang lintasan). | Kekurangan |
| 9 | `.gitignore` repo hardware mengabaikan `*.rpt`, namun ZIP ekspor memuat DRC. | Informasi |
| 10 | Skematik tidak memiliki title block (judul/revisi/tanggal kosong). Versi desain tidak dapat dilacak dari file. | Kekurangan |

## Konsistensi antar-sumber (diperiksa dengan skrip, hasil dapat diulang)

| Pemeriksaan | Hasil |
|---|---|
| Referensi dan nilai komponen: `.kicad_sch` vs netlist | 40 komponen, identik (tanpa `H1`–`H4` lubang baut yang hanya ada di PCB) |
| Net setiap pad: `.kicad_pcb` vs netlist | 139 pad, 0 selisih: `PCB_VERIFIED` untuk konektivitas |
| Komponen: `BOM.csv` vs netlist | 40 baris, identik |
| Waktu ekspor netlist (2026-12-19 04:13) vs commit hardware terakhir (2026-12-18 12:07 +0700) | Ekspor lebih baru dari commit terakhir; konsisten (`INFERRED`). Netlist berasal dari path Windows `C:\PALAPA\...`, bukan dari checkout ini |

## Status Git (saat audit)

- Repo firmware: branch `main`, 1 commit (`efb5f79 Initial commit`). Untracked: `PALAPA_Hardware_Export/`, `PALAPA_Hardware_Export.zip`, `datasheet/`. Tidak ada pekerjaan sebelumnya yang harus dipertahankan selain `README.md` (2 baris).
- Repo hardware: branch `main`, hanya `PALAPA_Hardware_Export.zip` yang untracked. Tidak dimodifikasi sama sekali oleh pekerjaan ini.
