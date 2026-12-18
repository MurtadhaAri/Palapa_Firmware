# Laporan DRC PCB

Ringkasan hasil Design Rule Check PCB `palapa_controller_board` dan batasan maknanya.

**Sumber:** `PALAPA_Hardware_Export/DRC_Report_ForPCBPALAPA.rpt` (dibuat 2026-12-19T04:18:58, KiCad 10.0.0, melaporkan Errors dan Warnings). File asli tidak diubah.

## Hasil

| Item | Nilai |
|---|---|
| Total pelanggaran | 29 |
| Error | 0 |
| Warning | 29 |
| Pad tidak terhubung (unconnected) | 0 |
| Error footprint | 0 |

## Kategori peringatan

| Kategori | Jumlah | Komponen terkait | Arti |
|---|---|---|---|
| `lib_footprint_mismatch` | 20 | `R10`–`R15`, `J1`, `J4`, `J6`, `J7`, `J8`–`J12`, `H1`–`H4`, `Q3` | Footprint pada PCB berbeda dari salinan di pustaka (override lokal). Tidak menunjukkan kesalahan listrik. Perlu dicek bahwa pad/pitch masih sesuai komponen yang dibeli |
| `lib_footprint_issues` | 1 | `U1` | Pustaka `PCM_Espressif` tidak ada di konfigurasi KiCad saat DRC. Footprint DevKitC tidak dapat dibandingkan dengan pustaka |
| `silk_overlap` | 8 | `R10`–`R15`, `R3`/`R4`, `D2` | Tumpang tindih silkscreen (label vs outline/teks). Kosmetik |

## Pemeriksaan yang diabaikan (Ignored checks)

- Footprint tanpa courtyard.
- Ujung track tidak di tengah via.
- Profil tuning geometri track.
- Footprint tidak cocok dengan filter footprint simbol.
- Tipe komponen footprint tidak cocok dengan pad.

Karena "footprint tidak cocok dengan filter simbol" dan "tipe komponen vs pad" diabaikan, kesalahan pemilihan footprint tertentu tidak akan terdeteksi DRC.

## Batas arti DRC

- DRC hanya memeriksa aturan geometri/konektivitas terhadap netlist PCB (clearance, lebar minimum, pad tak terhubung). Tidak memeriksa kebenaran rangkaian atau kecocokan dengan skematik secara fungsional.
- Lulus DRC **tidak** berarti PCB telah divalidasi secara fisik. Tidak ada klaim uji fisik (kontinuitas, daya, beban) pada repositori ini. Papan belum diuji.
- Kapasitas arus trace tidak diperiksa oleh DRC (lihat `../analysis/power_distribution.md`).
- Konektivitas PCB vs netlist diperiksa terpisah dengan skrip: 139 pad cocok (lihat `../analysis/source_inventory.md`). DRC (04:18) dan netlist (04:13) diekspor berdekatan.
- File Gerber tidak diperiksa dalam audit ini (`PCB_VERIFIED` tidak diklaim untuk Gerber).

Status dokumen ini: `PCB_VERIFIED` hanya untuk isi laporan DRC dan lebar trace dari `.kicad_pcb`. Kesimpulan lain pada folder `analysis/` tidak bergantung pada DRC.
