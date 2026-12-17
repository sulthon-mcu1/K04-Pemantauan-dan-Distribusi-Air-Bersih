# Laporan Teknis K04 — Pemantauan dan Distribusi Air Bersih

Tanggal: 2026-12-17

## 1. Masalah dan tujuan

K04 menyimulasikan bagaimana 30 wilayah fiktif diberi peringkat prioritas berdasarkan dua aspek: pemantauan sumber/kualitas/kontinuitas air (M1) dan distribusi kebutuhan/defisit/jarak (M2). Tujuannya bukan menentukan kebijakan air nyata, melainkan mendemonstrasikan algoritma, struktur data, validasi, dan skor simulasi yang reproducible.

Ruang lingkup:

- Input: 30 record CSV sintetis fiktif (seed 42) dan input CRUD dari console.
- Proses: validasi, linked list, perhitungan M1/M2/S, sorting manual, searching manual, stack riwayat, dan jejak call stack.
- Output: ringkasan status, skor dua desimal, ranking, CSV hasil, dan demo web statis.

Non-fitur: data nyata, backend, database, API key, layanan berbayar, standar laboratorium/klinis/agronomi, dan klaim empiris.

## 2. Kebutuhan

### Fungsional

- Memuat dan menyimpan 30 record dari/ke CSV.
- Menambah, mengubah, menghapus, menampilkan, dan mencari record.
- Mengklasifikasikan `VALID`, `DATA_INCOMPLETE`, dan `INVALID`.
- Menghitung skor indikator, M1, M2, dan S tanpa membulatkan nilai internal.
- Menampilkan ranking dan sorting manual dengan tie-break `S`, `M1`, `kode`.
- Menampilkan riwayat aksi LIFO dan jejak pemanggilan fungsi bertingkat.
- Menyediakan demo web statis yang mencerminkan rumus dan status C++17.

### Nonfungsional

- C++17, `g++`, standard library; tanpa `std::sort`, `std::find`, `std::list`, `std::stack`.
- Reproducible dengan seed 42 dan algoritma generator yang sama.
- Presisi internal `double`; tampilan dua desimal.
- Tidak ada dependency berbayar atau data pribadi.
- Build dan test dapat dijalankan di GitHub Codespaces.

## 3. Desain IPO dan alur

IPO utama:

| Tahap | Input | Proses | Output |
|---|---|---|---|
| Load | `data/dataset_synthetic.csv` | Parser CSV + validasi + linked list | 30 record, ringkasan status |
| Validasi | Field Candidate | Cek missing/range/kategori + turunan defisit | Status dan alasan |
| Skor | Record `VALID` | Normalisasi min–maks per skenario, agregasi M1/M2/S | Skor indikator dan skor akhir |
| Ranking | Daftar `VALID` | Selection Sort manual | Urutan S menurun |
| Cari | Kode/wilayah | Linear Search manual | Record ditemukan/tidak |
| Riwayat | Aksi menu | Stack LIFO manual | Daftar aksi terbaru lebih dulu |
| Simpan/Muat | Path CSV | Penulisan escaping + load transaksional | File CSV atau pembatalan aman |

Alur ringkas:

```mermaid
flowchart TD
  A[Mulai] --> B[Muat CSV 30 record]
  B --> C[Validasi record]
  C --> D{Menu}
  D -->|CRUD| E[Linked list + stack riwayat]
  D -->|Hitung| F[calculateM1 -> calculateM2]
  D -->|Ranking| G[showRanking -> buildRanking -> selectionSort]
  D -->|Cari| H[linearSearchByKode/Wilayah]
  D -->|Simpan/Muat| I[file_handler transaksional]
  D -->|Trace| J[TraceLog enter/leave]
  D -->|0| K[Selesai]
  F --> D
  G --> D
  H --> D
  I --> D
  J --> D
```

Detail IPO, pseudocode, enam flowchart, dan kompleksitas ada di `docs/design.md`.

## 4. Struktur data

- `Candidate` menyimpan field identitas, enam indikator, status, alasan, dan skor (`src/models.hpp`).
- `Node` memiliki `Candidate data` dan `Node* next`; pointer digunakan untuk traversal dan relasi (`src/models.hpp`).
- `CandidateList` mengelola `head`, `tail`, dan `nodeCount` secara manual (`src/linked_list.hpp`).
- `ActionStack` memakai array tetap dan `top_` untuk LIFO manual (`src/action_stack.hpp`).
- `TraceLog` menyimpan garis masuk/keluar fungsi beserta kedalaman (`src/call_trace.hpp`).
- `std::vector<Candidate>` dipakai hanya sebagai workspace sorting/agregasi; sorting tetap implementasi manual.

## 5. Formula M1, M2, dan akhir

| Modul | Indikator | Bobot | Arah | Normalisasi |
|---|---|---:|---|---|
| M1 | Volume air tersedia | 40% | BENEFIT | min–maks per skenario |
| M1 | Indeks kualitas simulasi | 35% | BENEFIT | min–maks per skenario |
| M1 | Kontinuitas pasokan | 25% | BENEFIT | min–maks per skenario |
| M2 | Kebutuhan air penerima | 45% | URGENCY | min–maks per skenario |
| M2 | Defisit kebutuhan | 30% | URGENCY | `max(0, kebutuhan - volume)` |
| M2 | Jarak distribusi | 25% | COST | min–maks per skenario |

`M1 = 0.40 volume + 0.35 kualitas + 0.25 kontinuitas`

`M2 = 0.45 kebutuhan + 0.30 defisit + 0.25 jarak`

`S = 0.50 M1 + 0.50 M2`

BENEFIT dan URGENCY: `100*(x-min)/(max-min)`. COST: `100*(max-x)/(max-min)`. Jika `max == min`, skor 50. Skor indikator tidak dibulatkan sebelum agregasi; hanya tampilan yang dua desimal.

## 6. Generator data

`tools/generate_data.cpp` adalah generator C++17 dengan `mt19937` dan seed default 42. Generator menghasilkan tepat 30 record, tiga skenario fiktif, field `data_origin=SYNTHETIC`, `status=VALID`, dan defisit yang konsisten dengan kebutuhan/volume. Uji reproduktibilitas dan statistik tercatat di `PROGRESS.md` tahap 03 serta `docs/validation_report.md`.

## 7. Enam materi RPS

| Materi | Implementasi | Bukti |
|---|---|---|
| Sorting manual | `selectionSort` di `src/algorithms.cpp` | test sort/search/trace 34 PASS; menu 8–11 |
| Searching manual | `linearSearchByKode`/`linearSearchByWilayah` | test 34 PASS; menu 2 dan 12 |
| Pointer | `Node* next`, `CandidateList::head/tail` | `src/models.hpp`, `src/linked_list.cpp` |
| Linked List manual | `insertBack`, `find`, `removeByKode`, `clear` | test linked list 92 PASS |
| Stack LIFO manual | `ActionStack::push/pop/peek/print` | test integrasi; menu 13 |
| Call Stack | `mainMenu -> showRanking -> buildRanking -> calculateM1/M2 -> selectionSort` | menu 16 dan `src/call_trace.cpp` |

Pemetaan lengkap dengan nomor baris ada di `docs/rps_mapping.md`.

## 8. Implementasi

Modul-source dipisahkan menurut tanggung jawab: model, validasi, loader/penulis CSV, linked list, algoritma, skor M1/M2, scoring, stack, console input, report, dan menu utama. Menu memakai teks numerik 0–16 dan otomatis memuat dataset saat startup. Save/load CSV transaksional: perubahan aktif hanya disalin jika seluruh baris berhasil dimuat.

Demo web statis berada di `web/index.html`, `web/style.css`, dan `web/app.js`, dengan salinan identik di `docs/` untuk GitHub Pages. JavaScript mencerminkan validasi, normalisasi, bobot, sorting, searching, dan ranking C++17.

## 9. Pengujian

Build final memakai `g++ -std=c++17 -Wall -Wextra -pedantic` tanpa warning/error. Hasil aktual tahap 12:

- App build: PASS.
- `test_linked_list`: PASS=92 FAIL=0.
- `test_sort_search_trace`: PASS=34 FAIL=0.
- `test_m1`: PASS=46 FAIL=0.
- `test_m2`: PASS=54 FAIL=0.
- `test_final_integration`: PASS=40 FAIL=0.
- ASan/UBSan integrasi: PASS=40 FAIL=0, exit 0.
- Validator C++17: `RESULT: PASS`, `FAIL=0`.
- Parity C++ vs web: 5 vektor numerik, 5 posisi ranking, dan 2 kasus status identik; `OVERALL PASS`.
- E2E console: load 30, hitung skor, ranking, pencarian kode/wilayah, riwayat LIFO, jejak call stack, simpan 30, muat 30: PASS.

Bukti perintah dan log ada di `docs/stage12_test_log.txt`, `TEST_PARITY.md`, dan log tahap sebelumnya.

## 10. Validasi

Validator `tools/validate_data.cpp` memeriksa header, 30 baris, ID unik, tipe numerik, rentang, kategori skenario, status, origin/seed, dan konsistensi defisit. Hasil: 30 record valid, 0 findings, M1/M2/S dapat dihitung, constant indicator cases 0, dan dua skenario WHAT-IF tidak mengubah bobot baseline. Detail di `docs/validation_report.md`.

## 11. Keterbatasan

- Rubrik kategori/ordinal selain skenario masih asumsi terbuka karena workbook data dictionary tidak ditemukan; tidak dipakai diam-diam pada dataset utama.
- Render Mermaid tahap 02 `NOT RUN` karena renderer tidak tersedia; struktur blok diperiksa secara tekstual.
- GitHub Pages belum dipublikasikan/diverifikasi tanpa login; status `DEPLOY_BLOCKED` sampai persetujuan eksplisit dan verifikasi URL nyata.
- Demo web bukan eksekusi C++17 dan tidak dapat menggantikan audit source/test C++17.
- Formula/rubrik adalah simulasi UAS, bukan standar resmi atau rekomendasi dunia nyata.
