# Dokumentasi Hardware PALAPA Controller Board

Ringkasan hardware controller untuk robot pembersih panel surya PALAPA (Project ECHO, HME ITB 2026) dan peta dokumen analisisnya.

## Gambaran hardware

| Bagian | Isi | Sumber |
|---|---|---|
| Kontroler | ESP32-S3-DevKitC (`U1`), varian modul `UNVERIFIED` | `BOM.csv` |
| PCB | Carrier board THT, 2 layer, 108 × 100 mm (menurut `BOM.md`) | `BOM.md` |
| Motor translasi | PG45 (RS775) 24 V + encoder magnetik 7 PPR, via modul BTS7960 (di luar PCB) | Datasheet PG45 |
| Motor brush | PG36 24 V, low-side `Q2` IRLZ44N, PWM GPIO8 | Netlist |
| Pompa | SEAFLO 51-Series 24 V, via relay `K1` (SRD-05VDC-SL-C) dan `Q3` PN2222A | Netlist, manual |
| Input | Limit switch depan/belakang, tombol Start, Stop, E-Stop | Netlist |
| Tampilan | LCD 20×4 + PCF8574 (modul di luar PCB) via `J5` | Netlist |
| Indikator | LED 24 V / 5 V / 3.3 V / pompa / brush / status (GPIO21) | Netlist |
| Catu | 24 V (`J1`) dan 5 V (`J4`) **eksternal**. 3.3 V dari DevKitC. Tidak ada konverter onboard | Netlist |

Keselamatan: **E-Stop hanya berupa input GPIO** tanpa pemutus daya independen (`hardware_risks.md`, R-01). Firmware tidak boleh dianggap sebagai pengaman.

## Dokumen

| Dokumen | Isi |
|---|---|
| [`analysis/source_inventory.md`](analysis/source_inventory.md) | Inventaris sumber, datasheet, duplikat, konflik |
| [`analysis/gpio_mapping.md`](analysis/gpio_mapping.md) | Pemetaan GPIO final dan batasan pin |
| [`analysis/connector_pinout.md`](analysis/connector_pinout.md) | Pinout `J1`–`J13` |
| [`analysis/power_distribution.md`](analysis/power_distribution.md) | Distribusi 24 V / 5 V / 3.3 V dan kapasitas |
| [`analysis/electrical_interface.md`](analysis/electrical_interface.md) | PWM, encoder, I2C, relay, MOSFET, UART |
| [`analysis/hardware_risks.md`](analysis/hardware_risks.md) | Register risiko dan pertanyaan untuk desainer |
| [`validation/drc_report.md`](validation/drc_report.md) | Ringkasan DRC dan batasannya |

## Folder referensi

| Lokasi | Isi | Aturan |
|---|---|---|
| `PALAPA_Hardware_Export/` | Netlist `.net`, DRC `.rpt`, PDF skematik, PNG skematik/PCB 2D/3D | Salinan ekspor, **jangan diubah** |
| `PALAPA_Hardware_Export.zip` | Arsip folder di atas | Jangan diekstrak ulang |
| `datasheet/` | Datasheet komponen (14 PDF) | Salinan dari repo hardware |
| `/home/murtadha/Documents/palapa_controller_board` | Sumber KiCad (`.kicad_sch`, `.kicad_pcb`, BOM, Gerber) milik desainer hardware | **Read-only**, tidak boleh diubah dari repo ini |

## Label verifikasi

| Label | Arti |
|---|---|
| `SCHEMATIC_VERIFIED` | Terlihat pada skematik / simbol KiCad |
| `NETLIST_VERIFIED` | Dikonfirmasi oleh netlist (`.net`) |
| `DATASHEET_VERIFIED` | Nilai dari datasheet lokal (sebut halaman/tabel) |
| `PCB_VERIFIED` | Dibaca dari `.kicad_pcb` (layout), bukan uji fisik |
| `INFERRED` | Kesimpulan wajar, bukan fakta langsung dari sumber |
| `UNVERIFIED` | Belum ada bukti, jangan diasumsikan |
| `CONFLICT` | Sumber saling bertentangan |
| `NOT_PRESENT_IN_CURRENT_DESIGN` | Tidak ada pada desain saat ini |

Prioritas sumber: skematik/netlist (konektivitas), PCB (implementasi fisik), BOM (identitas komponen), datasheet (spesifikasi), README (maksud desain). README tidak mengalahkan skematik atau BOM yang berbeda; selisih dicatat sebagai `CONFLICT`.

Tidak ada bagian dari hardware ini yang telah diuji secara fisik oleh pekerjaan ini.
