# State Machine Robot PALAPA

Rancangan awal finite state machine robot pembersih panel surya. State yang sudah diimplementasikan di kode ditandai **Implementasi**; sisanya **Rencana (TBD)** karena bukti mekanik belum ada.

Kode: `include/palapa/app/state_machine.hpp`, `src/app/state_machine.cpp`, `include/palapa/app/robot_states.hpp`. Uji: `test/test_logic`.

## Bukti mekanik yang tersedia

Tidak ada dokumen mekanik di kedua repositori. Yang diketahui hanya dari hardware:

| Pertanyaan | Jawaban saat ini |
|---|---|
| Arah gerak translasi (RPWM vs LPWM ke maju/mundur) | `TBD` |
| Posisi home dan posisi akhir | `TBD` (dua limit switch: `LIM_SW_FRONT`, `LIM_SW_BACK`; mana yang home tidak diketahui) |
| Panjang lintasan, jarak per hitungan encoder | `TBD` (rasio gearbox `CONFLICT`, R-10) |
| Fungsi limit switch (batas, atau home) dan jenis kontak | `TBD` (R-07) |
| Urutan brush/pompa dan kecepatan | `TBD` |
| Perilaku saat Stop ditekan | `TBD` (berhenti di tempat atau kembali home) |
| Respons fault | `TBD` |

Karena itu tidak ada homing, gerak, atau siklus pembersihan yang diimplementasikan.

## State

| State | Status | Deskripsi | Keluaran aktuator |
|---|---|---|---|
| `BOOT` | Implementasi | Tepat setelah reset. Satu siklus kontrol. | Semua OFF |
| `INITIALIZATION` | Implementasi | Pemeriksaan ulang setelah boot atau setelah E-Stop dilepas. Saat ini hanya satu siklus kontrol. Kegagalan inisialisasi driver dilaporkan sebagai fault lewat `SafetyService`. | Semua OFF |
| `IDLE` | Implementasi | Siap. Tombol Start diterima dan dicatat ke serial, tetapi belum memicu apa pun. | Semua OFF |
| `FAULT` | Implementasi | Kegagalan terkunci. Tidak ada jalan keluar selain reset perangkat. | Semua OFF |
| `EMERGENCY_STOP` | Implementasi | E-Stop aktif atau terkunci. | Semua OFF |
| `SELF_TEST` | Rencana (TBD) | Uji mandiri input/driver. Diisi setelah ada kriteria lulus yang terukur. | – |
| `HOMING` | Rencana (TBD) | Mencari posisi home. Perlu arah, limit home, kecepatan aman. | – |
| `CLEANING` | Rencana (TBD) | Translasi dengan brush dan pompa. Perlu jalur, kecepatan, urutan, deteksi stall, float switch. | – |
| `RETURN_HOME` | Rencana (TBD) | Kembali ke home setelah selesai atau Stop. | – |
| `COMPLETE` | Rencana (TBD) | Siklus selesai, aktuator OFF. | – |

Selama `kActuatorOutputsPermitted = false`, driver menolak perintah apa pun, dan `RobotController` mematikan semua keluaran di setiap siklus kontrol.

## Transisi (implementasi)

Dievaluasi setiap siklus kontrol (10 ms) dengan prioritas dari atas:

| # | Kondisi | Dari | Ke |
|---|---|---|---|
| 1 | E-Stop terkunci (`estopLatched`) | Semua state | `EMERGENCY_STOP` |
| 2 | Fault aktif (`faultActive`) | Semua state kecuali `EMERGENCY_STOP` | `FAULT` |
| 3 | – | `BOOT` | `INITIALIZATION` |
| 4 | – | `INITIALIZATION` | `IDLE` |
| 5 | E-Stop sudah tidak terkunci | `EMERGENCY_STOP` | `INITIALIZATION` |
| 6 | – | `IDLE`, `FAULT` | tetap |

Kunci E-Stop (`SafetyService`):
- Terpasang segera saat input E-Stop aktif (setelah debounce 20 ms).
- Dilepas hanya bila input E-Stop sudah tidak aktif **dan** tombol Start ditekan saat berada di `EMERGENCY_STOP` (`requestEstopReset()`). Tombol Start di sini hanya pengakuan reset; kebijakan akhir `TBD`.
- Setelah dilepas, robot melewati `INITIALIZATION` sebelum `IDLE`, tidak langsung ke `IDLE`.

Fault (`FaultCode`): saat ini hanya `InitializationFailed` (driver `begin()` gagal). Fault pertama dipertahankan.

## Perilaku keselamatan

- Semua pin aktuator dipaksa LOW dari `initVariant()` sebelum `setup()`, lalu dikonfigurasi di `begin()` driver. Jeda sebelum itu hanya dapat ditutup perangkat keras (R-02).
- E-Stop diasumsikan kontak NC (aktif-HIGH): kabel putus atau konektor lepas dibaca sebagai E-Stop (fail-safe). Konfirmasi di R-07.
- Ini logika perangkat lunak. **Bukan** sistem keselamatan dan tidak memutus daya aktuator (R-01). Tidak ada klaim sertifikasi.
- Tombol Stop belum punya efek selain dicatat (perilaku `TBD`).

## Diagram (implementasi)

```
        ┌──────┐   ┌────────────────┐   ┌──────┐
reset──►│ BOOT ├──►│ INITIALIZATION ├──►│ IDLE │
        └──────┘   └───────▲────────┘   └──────┘
                           │ E-Stop dilepas + Start
                   ┌───────┴────────┐
 (E-Stop aktif) ──►│ EMERGENCY_STOP │   dari semua state
                   └────────────────┘
 (fault aktif)  ──► FAULT (terkunci sampai reset)   dari semua state kecuali EMERGENCY_STOP
```

## Pertanyaan untuk tim mekanik

1. Arah gerak: RPWM menggerakkan robot ke arah mana? Di sisi mana posisi home?
2. Apa fungsi `LIM_SW_FRONT` dan `LIM_SW_BACK` (batas jalan, home, atau pengaman)? Kontak NO atau NC?
3. Panjang lintasan, diameter roda/sprocket, rasio gearbox PG45 yang benar.
4. Urutan proses: apakah brush dan pompa menyala selama translasi maju, mundur, atau keduanya? Berapa lintasan per siklus?
5. Aksi tombol Stop dan respons ketika limit tersentuh tidak terduga.
6. Perlukah deteksi stall (arus atau encoder)? Level air minimum (float switch)?
