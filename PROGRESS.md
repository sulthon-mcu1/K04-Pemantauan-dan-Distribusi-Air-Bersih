# PROGRESS.md — K04 Pemantauan dan Distribusi Air Bersih

> Log progres per tahap. Status hanya diisi berdasarkan bukti aktual: `PASS`, `FAIL`, atau `NOT RUN`.
> Aturan model/biaya: hanya Big Pickle gratis di OpenCode dan layanan gratis; jika limit/biaya/izin bermasalah → FULL STOP.

## Ringkasan tahap

| Tahap | Prompt | Status | Catatan |
|---|---|---|---|
| 01 | `01_analisis_spesifikasi.md` | PASS | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` dibuat dan diverifikasi; catatan terbuka: workbook data dictionary tidak ditemukan. |
| 02 | `02_desain_ipo_flowchart.md` | PASS | `docs/design.md` dibuat dan diverifikasi struktur; render Mermaid `NOT RUN` (mmdc/mermaid tidak tersedia). |
| 03 | `03_generator_30_data_cpp17.md` | PASS | Generator C++17 dibuat, dikompilasi tanpa warning, menghasilkan 30 record VALID; validasi CSV dan reproduktibilitas PASS. |
| 04 | `04_pointer_linked_list_crud.md` | PASS | `Candidate`/`Node`/singly linked list manual + CRUD + loader CSV; test 92 PASS, ASan/UBSan exit 0. |
| 05 | `05_sort_search_callstack.md` | PASS | Selection Sort manual, Linear Search ID/wilayah, jejak Call Stack runtime; test 34 PASS, ASan/UBSan exit 0. |
| 06 | `06_implementasi_m1.md` | PASS | M1 40/35/25%, normalisasi per skenario, kategori eksplisit; test 46 PASS, ASan/UBSan exit 0, regresi 34+92 PASS. |
| 07 | `07_implementasi_m2.md` | PASS | M2 45/30/25%, defisit turunan, URGENCY/COST, ordinal teruji, `S=0.50M1+0.50M2`; test 54 PASS, ASan/UBSan exit 0, regresi 46+34+92 PASS. |
| 08 | `08_integrasi_menu_ranking.md` | NOT RUN | Belum dimulai. |
| 09 | `09_stack_filehandling.md` | NOT RUN | Belum dimulai. |
| 10 | `10_pengujian.md` | NOT RUN | Belum dimulai. |
| 11 | `11_validasi_sensitivitas.md` | NOT RUN | Belum dimulai. |
| 12 | `12_dokumentasi_demo_audit.md` | NOT RUN | Belum dimulai. |

## Tahap 01 — Analisis kebutuhan dan spesifikasi

- Tanggal: 2026-12-17
- Status: PASS (verifikasi dokumen tahap 01; belum ada build/test kode karena tahap ini tidak melakukan coding)
- File dibuat:
  - `PROJECT_SPEC.md` — masalah, tujuan, aktor, ruang lingkup, fitur inti, non-fitur, kebutuhan fungsional/nonfungsional, input-proses-output, status data, pemetaan enam materi RPS, risiko, batasan, acceptance criteria.
  - `AGENTS.md` — aturan kerja OpenCode (Big Pickle gratis saja, Full Stop, C++17, enam materi manual, larangan secret, larangan commit/push tanpa izin).
  - `PROGRESS.md` — log 12 tahap.
- File diubah: tidak ada file proyek lain yang diubah.
- Perintah yang dijalankan: `ls -la`, `git status --short`, `git log --oneline -10`, `git ls-files`, `git show HEAD:README.md`, `git branch -a`, pencarian glob file sumber (`**/*.{xlsx,xls,csv,md,pdf,docx}`), `ls -l PROJECT_SPEC.md AGENTS.md PROGRESS.md`, `wc -l ...`, `grep` pemeriksaan bagian/istilah kunci, `git status --short`.
- Hasil aktual: PASS — ketiga file ada (PROJECT_SPEC.md 209 baris, AGENTS.md 33 baris, PROGRESS.md 45 baris); bagian 1–13 `PROJECT_SPEC.md` terdeteksi; formula `S = 0.50M1 + 0.50M2`, bobot M1 40/35/25%, M2 45/30/25%, arah BENEFIT/URGENCY/COST, status VALID/DATA_INCOMPLETE/INVALID, dan keenam materi RPS terverifikasi ada di teks. `git status` menunjukkan hanya file prompt + 3 file tahap 01 sebagai untracked, tanpa perubahan source coding. Catatan: `rg` tidak tersedia di environment sehingga pemeriksaan memakai `grep`.
- Masalah belum selesai:
  - Dokumen sumber pembagian kelompok dan workbook data dictionary tidak ditemukan di workspace/repository; rentang valid numerik dan rubrik kategori ordinal ditandai sebagai asumsi terbuka di `PROJECT_SPEC.md` Bagian 9 dan wajib dicocokkan sebelum simulasi.
- Kepatuhan batas: tidak ada coding fitur, tidak ada commit/push, tidak ada secret.

## Tahap 02 — IPO, pseudocode, flowchart, dan kompleksitas

- Tanggal: 2026-12-17
- Status: PASS untuk kelengkapan/struktur dokumen desain; validasi render Mermaid: NOT RUN
- File dibuat: `docs/design.md` (384 baris) — IPO keseluruhan, IPO M1/M2, struktur `Candidate` dan `Node`, pointer/linked list manual, Stack LIFO manual, Call Stack, pseudocode, menu, validasi, error handling, aturan ranking, 6 flowchart Mermaid, dan analisis kompleksitas.
- File diubah: `PROGRESS.md` (pembaruan status tahap 02). Tidak ada source code aplikasi yang dibuat/diubah.
- Perintah yang dijalankan: `ls -la`, `ls -la docs`, `mkdir -p docs`, `wc -l docs/design.md`, `grep` pemeriksaan fence Mermaid, heading bagian 9, istilah struktur data, dan kompleksitas, `command -v mmdc`, `command -v mermaid`, `git status --short`.
- Hasil aktual: PASS struktur — `docs/design.md` ada (384 baris), 6 blok `flowchart` Mermaid (9.1 alur utama, 9.2 input/validasi, 9.3 hitung skor, 9.4 sorting/ranking, 9.5 searching, 9.6 penyimpanan), 7 blok pseudocode, `Candidate`/`Node` terdefinisi, kompleksitas Selection Sort O(n²), Linear Search O(n), Stack push/pop/peek O(1), traversal linked list O(n). `git status` menunjukkan `docs/` untracked dan tidak ada source code aplikasi. Render Mermaid: NOT RUN karena `mmdc`/`mermaid` tidak tersedia di environment; validitas sintaks hanya diperiksa struktural.
- Masalah belum selesai: render grafik Mermaid belum dieksekusi; asumsi terbuka rentang valid tetap menunggu workbook data dictionary.
- Kepatuhan batas: tidak ada source code aplikasi ditulis, tidak ada commit/push, tidak ada secret.

## Tahap 03 — Generator 30 data sintetis C++17

- Tanggal: 2026-12-17
- Status: PASS (kompilasi, eksekusi, validasi CSV, reproducibilitas)
- File dibuat:
  - `tools/generate_data.cpp` — generator C++17 (standard library; `mt19937` seed default 42, tanpa Python), `Candidate`, validasi internal, tulis CSV.
  - `data/dataset_synthetic.csv` — 31 baris (1 header + tepat 30 record fiktif `VALID`), header lengkap, kolom `data_origin=SYNTHETIC`, `seed=42`.
  - `docs/data_dictionary.md` — definisi kolom, satuan, rentang, distribusi, hubungan yang dibangun, edge case, seed, asumsi, keterbatasan.
  - `docs/stage03_test_log.txt` — log ringkas aktual kompilasi/eksekusi/validasi.
- File diubah: `PROGRESS.md`.
- Perintah yang dijalankan: `mkdir -p tools data docs`, `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data && ./generate_data`, `wc -l data/dataset_synthetic.csv`, `head -1`, `awk` validasi status/origin/seed/rentang/defisit/skenario/statistik, `sort -u | wc -l`, `sha256sum` uji seed 42 dua kali dan seed 43, `rm -f generate_data`, `ls -l`, `git status --short`.
- Hasil aktual:
  - Kompilasi: exit 0, tanpa warning/error.
  - Eksekusi: `Generated synthetic dataset: 30 records`, `seed=42`, `data_origin=SYNTHETIC`, `status=VALID count=30`, `validation=PASS`.
  - CSV: 31 baris; 30 data row; ID unik 30; `badStatus=0 badOrigin=0 badSeed=0`; `range_violations=0 deficit_mismatch=0`; skenario Pinggiran 9, Perkotaan 12, Perdesaan 9.
  - Reproduktibilitas: hash seed 42 dua kali identik `ce9cb49802bdf3e960c74c5d2f54e46466d2e75cdf52269f5f4f2232be62b6f5`; seed 43 berbeda `e4b22ecb24a0961b9a03f33d7a6870d780b4ea6a61d72ce95f60e5c6a0d3461e`; dataset akhir dikembalikan ke seed 42.
  - Binary build `generate_data` dihapus setelah pengujian; source tetap dapat dikompilasi ulang.
- Masalah belum selesai: rentang valid dan rubrik kategori/ordinal masih asumsi terbuka (workbook data dictionary tidak tersedia); fixture `DATA_INCOMPLETE`/`INVALID` belum dibuat karena bukan bagian dataset utama tahap 03.
- Kepatuhan batas: tidak ada Python; tidak memakai algoritma terlarang; tidak ada commit/push; tidak ada secret.

## Tahap 04 — Pointer, Linked List, dan CRUD

- Tanggal: 2026-12-17
- Status: PASS (kompilasi, test harness 92 PASS/0 FAIL, ASan/UBSan exit 0, uji menu aplikasi)
- File dibuat:
  - `src/models.hpp` — `Candidate`, `Node` (`next`), `RecordStatus`.
  - `src/validation.hpp/.cpp` — validasi rentang, status `VALID`/`DATA_INCOMPLETE`/`INVALID`, turunan defisit.
  - `src/linked_list.hpp/.cpp` — singly linked list manual (`head`, `tail`, `next`), insert depan/belakang, find, update, delete awal/tengah/akhir, count, clear, destructor; copy dilarang.
  - `src/data_loader.hpp/.cpp` — load CSV 12 kolom dengan validasi; baris gagal dilaporkan dengan nomor baris dan tidak dimasukkan parsial; duplikat ditolak.
  - `src/main.cpp` — menu console CRUD dan ringkasan status.
  - `tests/test_linked_list.cpp` dan `tests/fixtures/loader_bad_rows.csv` — test edge case dan fixture baris rusak.
  - `docs/pointer_linked_list.md` — dokumentasi pointer/alamat konseptual, traversal, CRUD, keamanan memori, kompleksitas.
  - `docs/stage04_test_log.txt` — log aktual kompilasi/uji.
- File diubah: `PROGRESS.md`; kode aplikasi tahap 03 (`tools/generate_data.cpp`, `data/dataset_synthetic.csv`) tidak diubah.
- Perintah yang dijalankan:
  - `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_linked_list.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp -o tests/test_linked_list && ./tests/test_linked_list`
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp -o app`
  - `g++ ... -fsanitize=address,undefined ... && ASAN_OPTIONS=detect_leaks=1 ./tests/test_linked_list_asan`
  - uji menu `printf ... | ./app` (cari/hapus/ringkasan dan tambah/duplikat/ubah/cari/hapus), `rm` binary build, `ls`, `git status --short`.
- Hasil aktual: PASS — kompilasi aplikasi dan test tanpa warning/error; test harness `PASS=92 FAIL=0`; fixture CSV `loaded=4 errors=5 VALID=1 DATA_INCOMPLETE=2 INVALID=1` dengan log Baris 3,4,5,6,10; ASan/UBSan exit 0 tanpa leak/laporan; uji menu memuat 30 record, hapus/cari/tambah/duplikat/ubah berfungsi; binary build dihapus setelah uji.
- Masalah belum selesai: rentang valid/rubrik kategori masih asumsi terbuka; scoring/sorting/ranking/stack belum diimplementasikan (tahap lanjut).
- Kepatuhan batas: tanpa `std::list`/`std::sort`/`std::find`/`std::stack`; tidak ada commit/push; tidak ada secret.

## Tahap 05 — Sorting, Searching, dan Call Stack

- Tanggal: 2026-12-17
- Status: PASS (kompilasi, test harness 34 PASS/0 FAIL, ASan/UBSan exit 0, uji menu sorting/searching/trace)
- File dibuat:
  - `src/algorithms.hpp/.cpp` — comparator `comesBefore`, `selectionSort` manual dengan tukar seluruh `Candidate`, `linearSearchByKode`, `linearSearchByWilayah`, `collectValidRecords`.
  - `src/call_trace.hpp/.cpp` — `TraceLog` berisi `lines` dan `depth`; `enter`/`leave` mencatat frame masuk/keluar nyata.
  - `src/ranking_flow.hpp/.cpp` — rantai `showRanking() -> buildRanking() -> collectValidRecordsTraced()/selectionSort()`.
  - `tests/test_sort_search_trace.cpp` — 34 pemeriksaan edge case dan integrasi CSV.
  - `docs/algorithm_notes.md` — pseudocode, contoh trace, kompleksitas, bukti lokasi kode.
  - `docs/stage05_test_log.txt` — log aktual kompilasi, test, sanitizer, dan uji menu.
- File diubah:
  - `src/main.cpp` — menu 9–13, `TraceLog` di `mainMenu()`, pencarian kode/wilayah manual, dan tampilan jejak.
  - `docs/design.md` — tie-break diperbarui menjadi `S` menurun, `M1` menurun, `kode` menaik; comparator, aturan ranking, flowchart, dan tabel menu diselaraskan.
  - `docs/data_dictionary.md` — catatan edge case `K04-029`/`K04-030` diperbarui untuk tie `S`/`M1` dan `kode`.
  - `PROGRESS.md` — status tahap 05.
- Perintah yang dijalankan:
  - `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_sort_search_trace.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp -o tests/test_sort_search_trace && ./tests/test_sort_search_trace`
  - `g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g tests/test_sort_search_trace.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp -o tests/test_sort_search_trace_asan && ASAN_OPTIONS=detect_leaks=1 ./tests/test_sort_search_trace_asan`
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp -o app`
  - `printf '12\nWilayah Fiktif 029\n13\n0\n' | ./app` dan uji menu `9`, `13`, `0`.
- Hasil aktual: PASS — kompilasi tanpa warning/error; test `PASS=34 FAIL=0`; ASan/UBSan exit 0 tanpa leak/UB; CSV 30 record; `K04-001`, `K04-030`, dan wilayah fiktif ditemukan; `K04-999` tidak ditemukan; tie-break `S` → `M1` → `kode` teruji; trace menampilkan urutan masuk/keluar `mainMenu -> showRanking -> buildRanking -> collectValidRecords/selectionSort`. Binary build dihapus setelah uji.
- Masalah belum selesai: pada akhir tahap 05 field `S`/`M1` masih placeholder; M1 selanjutnya diimplementasikan pada tahap 06, S masih menunggu M2. Rentang valid dan rubrik kategori tetap asumsi terbuka; render Mermaid tahap 02 masih NOT RUN.
- Kepatuhan batas: tanpa `std::sort`/`std::find`/`std::list`/`std::stack`; tidak ada struktur `CallStack` buatan; tidak ada commit/push; tidak ada secret.

## Tahap 06 — Implementasi formula M1

- Tanggal: 2026-12-17
- Status: PASS (test M1 46 PASS/0 FAIL, ASan/UBSan exit 0, regresi tahap 04 dan 05 PASS, uji menu ranking M1)
- File dibuat:
  - `src/scoring.hpp/.cpp` — `ScoreDirection`, `IndicatorBounds`, `normalizeMinMax` untuk BENEFIT/COST/URGENCY dan aturan `max==min → 50`.
  - `src/m1.hpp/.cpp` — konstanta bobot 0,40/0,35/0,25; fungsi konversi terpisah `scoreVolume`, `scoreKualitas`, `scoreKontinuitas`; `aggregateM1`; `computeM1BoundsBySkenario`; `calculateM1`.
  - `tests/test_m1.cpp` — 46 pemeriksaan bobot, arah, batas, kategori, data kosong, rentang nol, per-skenario, filter status, dan integrasi CSV.
  - `docs/m1_method.md` — rumus, bobot, contoh hitung `K04-022`, asumsi per-skenario, keterbatasan, dan bukti lokasi kode.
  - `docs/stage06_test_log.txt` — log aktual kompilasi, test, sanitizer, regresi, dan uji menu.
- File diubah:
  - `src/validation.hpp/.cpp` — `isValidSkenario` dengan tiga label eksplisit; skenario kosong `DATA_INCOMPLETE`, skenario tak dikenal `INVALID`.
  - `src/algorithms.hpp/.cpp` — `SortKey::M1` untuk sorting manual berdasarkan `m1` menurun dengan tie `kode`.
  - `src/ranking_flow.hpp/.cpp` — `calculateM1Traced` disisipkan dalam rantai `showRanking -> buildRanking -> collectValidRecords -> calculateM1 -> selectionSort`.
  - `src/main.cpp` — menu 11 memakai `SortKey::M1`; tampilan mencetak skor indikator dan M1 dua desimal hanya untuk record `VALID`.
  - `docs/design.md` — IPO M1 dan rantai Call Stack diselaraskan dengan implementasi aktual.
  - `docs/algorithm_notes.md` — catatan placeholder tahap 05 diperbarui.
  - `PROGRESS.md` — status tahap 06.
- Perintah yang dijalankan:
  - `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_m1.cpp src/m1.cpp src/scoring.cpp src/validation.cpp src/linked_list.cpp src/data_loader.cpp src/algorithms.cpp -o tests/test_m1 && ./tests/test_m1`
  - `g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g tests/test_m1.cpp src/m1.cpp src/scoring.cpp src/validation.cpp src/linked_list.cpp src/data_loader.cpp src/algorithms.cpp -o tests/test_m1_asan && ASAN_OPTIONS=detect_leaks=1 ./tests/test_m1_asan`
  - regresi test sort/search/trace dan linked list dengan source M1 aktif: `PASS=34 FAIL=0` dan `PASS=92 FAIL=0`, keduanya ASan/UBSan exit 0.
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp src/m1.cpp src/scoring.cpp -o app && printf '11\n13\n0\n' | ./app`
- Hasil aktual: PASS — kompilasi tanpa warning/error; test M1 `PASS=46 FAIL=0`; normalisasi dilakukan per tiga grup skenario hanya dari record `VALID`; `max==min` menghasilkan 50; skor internal tidak dibulatkan; `K04-022` menampilkan `M1=91.90`; kembar `K04-029`/`K04-030` identik `M1=61.38`; jejak menyertakan `calculateM1()`. Binary build dihapus setelah uji.
- Catatan: pada akhir tahap 06 M2 dan `S = 0.50M1 + 0.50M2` belum dihitung; keduanya diselesaikan pada tahap 07. Workbook data dictionary dan rubrik kategori tambahan masih asumsi terbuka; render Mermaid tahap 02 masih NOT RUN.
- Kepatuhan batas: tanpa `std::sort`/`std::find`/`std::list`/`std::stack`; bobot/satuan/arah tidak diubah; tanpa commit/push; tanpa secret.

## Tahap 07 — Implementasi formula M2 dan skor akhir

- Tanggal: 2026-12-17
- Status: PASS (test M2 54 PASS/0 FAIL, ASan/UBSan exit 0, regresi 46+34+92 PASS, uji menu M2/S)
- File dibuat:
  - `src/m2.hpp/.cpp` — konstanta bobot 0,45/0,30/0,25 dan bobot akhir 0,50/0,50; `computeDefisit`; fungsi konversi terpisah `scoreKebutuhan`, `scoreDefisit`, `scoreJarak`; `aggregateM2`; `aggregateFinalScore`; `scoreUrgencyLevel`/`scoreCostLevel`; `computeM2BoundsBySkenario`; `calculateM2`.
  - `tests/test_m2.cpp` — 54 pemeriksaan bobot, defisit, URGENCY/COST, ordinal, max==min, data kosong/invalid, per-skenario, presisi, dan integrasi CSV.
  - `docs/m2_method.md` — rumus, bobot, turunan defisit, contoh hitung `K04-015`, asumsi ordinal, batasan, dan bukti lokasi kode.
  - `docs/stage07_test_log.txt` — log aktual kompilasi, test, sanitizer, regresi, dan uji menu.
- File diubah:
  - `src/ranking_flow.hpp/.cpp` — `calculateM2Traced` disisipkan setelah `calculateM1Traced` dalam rantai Call Stack runtime.
  - `src/main.cpp` — `printCandidate` menampilkan skor indikator M2, M2, dan S dua desimal hanya untuk record `VALID`; label menu 11 diperjelas sebagai urutan M1 sementara.
  - `docs/design.md` — IPO M2, rantai Call Stack, dan catatan ordinal diselaraskan dengan implementasi aktual.
  - `docs/m1_method.md`, `docs/algorithm_notes.md`, `docs/data_dictionary.md` — catatan lanjutan M2/S diperbarui; defisit M2 ditegaskan dihitung ulang dari variabel sumber.
  - `PROGRESS.md` — status tahap 07.
- Perintah yang dijalankan:
  - `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_m2.cpp src/m1.cpp src/m2.cpp src/scoring.cpp src/validation.cpp src/linked_list.cpp src/data_loader.cpp src/algorithms.cpp -o tests/test_m2 && ./tests/test_m2`
  - `g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g tests/test_m2.cpp src/m1.cpp src/m2.cpp src/scoring.cpp src/validation.cpp src/linked_list.cpp src/data_loader.cpp src/algorithms.cpp -o tests/test_m2_asan && ASAN_OPTIONS=detect_leaks=1 ./tests/test_m2_asan`
  - `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_m1.cpp src/m1.cpp src/scoring.cpp src/validation.cpp src/linked_list.cpp src/data_loader.cpp src/algorithms.cpp -o tests/test_m1 && ./tests/test_m1`
  - regresi sort/search/trace normal dan ASan dengan source M2 aktif: `PASS=34 FAIL=0`, keduanya exit 0 tanpa leak/UB.
  - regresi linked list ASan: `PASS=92 FAIL=0`, exit 0 tanpa leak/UB.
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp src/m1.cpp src/m2.cpp src/scoring.cpp -o app && printf '11\n13\n0\n' | ./app`
- Hasil aktual: PASS — kompilasi tanpa warning/error; test M2 `PASS=54 FAIL=0`; normalisasi per tiga grup skenario hanya dari record `VALID`; `max==min` menghasilkan 50; defisit dihitung ulang dari `kebutuhan - volume` tanpa memakai field tampilan; `K04-015` menampilkan `M2=86.23 | S=50.26`; kembar `K04-029`/`K04-030` identik `M2=37.13 | S=49.26`; jejak menyertakan `calculateM2()`. Binary build dihapus setelah log dibuat.
- Masalah belum selesai: rubrik kategori ordinal belum disetujui sehingga pemetaan `0..4` hanya diuji sebagai fungsi, tidak dipakai pada dataset; ranking final menurut `S` masih tahap 08; workbook data dictionary dan render Mermaid tahap 02 tetap terbuka/NOT RUN.
- Kepatuhan batas: tanpa `std::sort`/`std::find`/`std::list`/`std::stack`; bobot/satuan/arah tidak diubah; presisi internal dipertahankan; tidak ada commit/push; tidak ada secret.

## Tahap 08–12

Belum dijalankan. Jangan lanjut sebelum laporan tahap 07 disetujui pengguna.

## Status publikasi

- `PUBLISH_BLOCKED` — belum ada persetujuan eksplisit publikasi; belum ada commit/push/Pages.
- `DEPLOY_BLOCKED` / `WEB_DEMO_URL.txt` — belum dibuat (tahap 12).
