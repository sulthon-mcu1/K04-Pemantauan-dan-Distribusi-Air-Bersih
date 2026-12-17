# Test Plan & Hasil Aktual — K04 (Tahap 10)

Tanggal uji: 2026-12-17  
Lingkungan: GitHub Codespaces (Linux), `g++` C++17, flag `-Wall -Wextra -pedantic` (dan ASan/UBSan pada uji terpilih).  
Data uji utama: `data/dataset_synthetic.csv` (30 record fiktif, seed 42, semua `VALID`).

## Ringkasan eksekusi aktual

| Suite/perintah | Hasil aktual |
|---|---|
| Clean build app (`g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp ... -o /tmp/stage10/app`) | PASS (exit 0, tanpa warning/error) |
| `tests/test_linked_list.cpp` | PASS (`PASS=92 FAIL=0`) |
| `tests/test_sort_search_trace.cpp` | PASS (`PASS=34 FAIL=0`) |
| `tests/test_m1.cpp` | PASS (`PASS=46 FAIL=0`) |
| `tests/test_m2.cpp` | PASS (`PASS=54 FAIL=0`) |
| `tests/test_final_integration.cpp` | PASS (`PASS=40 FAIL=0`) |
| `tests/test_final_integration.cpp` + ASan/UBSan | PASS (`PASS=40 FAIL=0`, exit 0, tanpa leak/UB) |
| Kasus terarah tahap 10 (`/tmp/stage10_cases.cpp`, harness lokal sementara) | PASS (`PASS=16 FAIL=0`) |
| E2E menu (tahap 08/09, log `docs/stage08_test_log.txt`, `docs/stage09_test_log.txt`) | PASS (bukti log aktual) |
| Demo web/parity (`web/` / `TEST_PARITY.md`) | NOT RUN (folder `web/` belum ada; tahap 12) |

## Test plan (fungsional + algoritma)

| ID | Tujuan | Prasyarat | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|---|
| T01 | Clean build C++17 strict | Source tersedia | Build app + semua test dengan `-Wall -Wextra -pedantic` | Kompilasi sukses tanpa warning/error | Semua target dikompilasi exit 0 | PASS |
| T02 | Load dataset 30 record | `data/dataset_synthetic.csv` ada | Load CSV | 30 record dimuat, `VALID=30`, error 0 | Loader/integrasi menunjukkan 30 VALID, 0 error | PASS |
| T03 | ID unik & asal data sintetis | CSV tersedia | Cek kode/origin/seed | 30 ID unik, origin `SYNTHETIC`, seed `42` | Unik 30/30; origin/seed sesuai | PASS |
| T04 | Rentang & relasi sintetis | CSV tersedia | Cek rentang volume/kualitas/kontinuitas/kebutuhan/jarak + defisit | Semua dalam rentang; defisit = max(0,kebutuhan-volume) | 0 pelanggaran rentang/relasi | PASS |
| T05 | CRUD tambah normal | List aktif | Tambah K04-031 valid | Node bertambah, data tersimpan | E2E: "Record ditambahkan. Jumlah node: 31" | PASS |
| T06 | CRUD duplikat | Kode sudah ada | Tambah kode sama | Ditolak, tidak ada node ganda | Linked list test + kasus terarah: insert duplikat false | PASS |
| T07 | CRUD cari ada/tidak ada | Data termuat | Cari K04-015, K04-999 | Ada ditemukan; tidak ada pesan tidak ditemukan | E2E: K04-015 ditemukan, K04-999 tidak ditemukan | PASS |
| T08 | CRUD ubah | Record ada | Ubah K04-031 | Data terbarui | E2E: "Record diperbarui." lalu pencarian menampilkan nilai baru | PASS |
| T09 | CRUD hapus ada/tidak ada | Record ada/tidak ada | Hapus K04-031, hapus K04-999 | Ada terhapus; tidak ada ditolak | E2E: terhapus node 30; "Record tidak ditemukan." | PASS |
| T10 | Validasi batas normal | Validator | Nilai batas bawah/atas (0..max) | VALID, defisit benar | Kasus terarah: batas bawah/atas VALID | PASS |
| T11 | Validasi invalid (di luar rentang) | Validator | kualitas=100.1 | INVALID + alasan | Kasus terarah: INVALID, alasan kualitas | PASS |
| T12 | Validasi incomplete (NA/kosong) | Validator | volume=NaN/missing | DATA_INCOMPLETE + alasan, bukan 0 | Kasus terarah: DATA_INCOMPLETE, alasan volume; defisit NaN | PASS |
| T13 | Validasi skenario tak dikenal | Validator | skenario="Kota" | INVALID + alasan skenario | Kasus terarah: INVALID alasan skenario | PASS |
| T14 | Input nonangka/EOF/luar menu | App berjalan | `abc`, `99`, EOF | Pesan error, tidak crash/loop | Test integrasi + E2E tahap 08: ditolak aman | PASS |
| T15 | M1 formula/bobot/arah | Modul M1 | Data per skenario | Bobot 40/35/25, BENEFIT, normalisasi per skenario, max==min=50 | `test_m1` 46 PASS; contoh K04-022 M1=91.90 | PASS |
| T16 | M2 formula/bobot/arah + defisit | Modul M2 | Data per skenario | Bobot 45/30/25, URGENCY/COST, defisit=max(0,kebutuhan-volume) dihitung ulang | `test_m2` 54 PASS; contoh K04-015 M2=86.23 | PASS |
| T17 | Skor akhir | M1/M2 valid | Record VALID | `S=0.50*M1+0.50*M2`, hanya VALID dihitung/diranking | Integrasi+kasus: S benar (K04-015 50.26, K04-022 63.04) | PASS |
| T18 | Sorting manual Selection Sort | Data VALID | Sort kode/volume/M1/S | Urutan benar, swap seluruh record | `test_sort_search_trace` 34 PASS; E2E menu 8/9/10/11 | PASS |
| T19 | Tie-break | K04-029/K04-030 (nilai sama) | Ranking S | Tie S lalu M1 lalu kode menaik | Kasus terarah: 029 sebelum 030 (pos 16/17) | PASS |
| T20 | Searching manual Linear Search | List terisi | Cari kode/wilayah ada-tidak ada | Node ditemukan / nullptr/pesan tidak ditemukan | `test_sort_search_trace` + E2E + kasus terarah PASS | PASS |
| T21 | Pointer/linked list manual | List operasi | Insert depan/belakang/tengah, delete head/mid/tail, clear | Pointer/head/tail/next konsisten, tidak leak | `test_linked_list` 92 PASS; ASan sebelumnya PASS | PASS |
| T22 | Stack LIFO manual | ActionStack | push/peek/pop kosong/penuh | LIFO benar, overflow ditolak, kosong aman | Integrasi + kasus tahap 09: PASS | PASS |
| T23 | Save/load round-trip | 30 record VALID | Save lalu load | Data identik (awal/akhir), skor bisa dihitung ulang | Integrasi: 30 record round-trip PASS | PASS |
| T24 | Load gagal/tidak mengganti data (transaksional) | File rusak/hilang/duplikat | Muat file bermasalah | Error baris dilaporkan, dataset aktif tetap | Kasus tahap 09/E2E bad-load: PASS, data lama tetap | PASS |
| T25 | Call Stack trace | Ranking/hitung skor | Jalankan ranking | Trace menunjukkan rantai nyata `showRanking -> buildRanking -> ...` | `test_sort_search_trace` + menu 16/E2E: PASS | PASS |
| T26 | Kategori/rubrik lengkap | Spesifikasi | Cek rubrik kategori | Kategori eksplisit harus ada; bila belum, asumsi dicatat | Skenario (3 kategori) teruji; rubrik kategori skor/ordinal selain pemetaan 0–4 belum disetujui di workbook → dicatat sebagai asumsi terbuka | NOT RUN (asumsi terbuka) |
| T27 | Demo web / parity C++ vs web | `web/` | Jalankan browser + bandingkan vektor | M1/M2/S/ranking/search/status sama | Folder `web/` belum ada (tahap 12) | NOT RUN |

## Defect yang ditemukan dan diperbaiki (tanpa ubah formula)

- **D10-01 (minor, UI/validasi):** `validateCandidate()` mengisi `candidate.alasanStatus` tetapi mengosongkan parameter `reason`; menu tambah/ubah menampilkan alasan kosong. **Perbaikan:** set `reason = candidate.alasanStatus` pada cabang DATA_INCOMPLETE/INVALID dan clear pada VALID (`src/validation.cpp`). **Bukti setelah fix:** build ulang + `test_final_integration` `PASS=40 FAIL=0` + kasus terarah `PASS=16 FAIL=0`.

## Catatan batasan

- Tidak ada kategori skor eksplisit di workbook; hanya skenario yang merupakan kategori data. Mapping ordinal 0–4 ada di kode sebagai fungsi uji (tahap 07) tetapi tidak dipakai dataset.
- Tidak ada `web/`/`TEST_PARITY.md` karena tahap 12 belum dikerjakan; tidak diklaim PASS.
- Semua hasil di atas adalah hasil eksekusi aktual pada tanggal uji.
