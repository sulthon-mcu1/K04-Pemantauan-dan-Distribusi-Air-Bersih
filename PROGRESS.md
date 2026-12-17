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
| 08 | `08_integrasi_menu_ranking.md` | PASS | Integrasi menu+CRUD+M1/M2/S+ranking+search+stack+filehandling+trace terverifikasi; test integrasi final 40 PASS/0 FAIL (normal+ASan/UBSan); E2E menu pada 30 record PASS. |
| 09 | `09_stack_filehandling.md` | PASS | Stack LIFO manual (array tetap, push/pop/peek/isEmpty/overflow) + riwayat menu terverifikasi; save/load CSV escaping + load transaksional (error/tidak ditemukan/kosong/rusak/duplikat/field kurang ditolak tanpa ganti data aktif) terverifikasi; test integrasi 40 PASS + kasus tahap 09 15 PASS (normal+ASan). |
| 10 | `10_pengujian.md` | PASS | Clean build C++17 strict + seluruh test suite PASS (linked 92, sort/search/trace 34, M1 46, M2 54, integrasi 40; integrasi ASan/UBSan 40) + kasus terarah 16 PASS; defect minor alasan validasi diperbaiki; web/parity NOT RUN (belum ada). |
| 11 | `11_validasi_sensitivitas.md` | PASS | Validator C++17 dijalankan pada dataset 30 record: struktur/rentang/ID/kategori/status/defisit konsisten (FAIL=0); statistik+skor+cek normalisasi/max==min; sensitivitas WHAT-IF 2 skenario (baseline tidak diubah). |
| 12 | `12_dokumentasi_demo_audit.md` | FAIL | Bagian lokal/demo/parity/build/test/audit PASS; acceptance URL Pages belum terpenuhi karena belum ada persetujuan publikasi → `PUBLISH_BLOCKED`/`DEPLOY_BLOCKED`. |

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

## Tahap 08 — Integrasi M1/M2, skor akhir, dan menu

- Tanggal: 2026-12-17
- Status: PASS (kompilasi aplikasi, test integrasi final normal+ASan/UBSan, uji end-to-end menu pada 30 record)
- File dibuat:
  - `docs/stage08_test_log.txt` — log aktual kompilasi/test/E2E.
- File diubah:
  - `src/console_input.cpp` — `readLineValue` diperbaiki agar hanya mengonsumsi newline sisa (tidak membuang baris input berikutnya setelah token/angka).
  - `src/main.cpp` — input `wilayah`/`skenario` memakai `readLineValue` (mendukung spasi; skenario sesuai label dataset fiktif) dengan prompt skenario diperjelas.
  - `PROGRESS.md` — status tahap 08.
- Perintah yang dijalankan:
  - `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp src/m1.cpp src/m2.cpp src/scoring.cpp src/action_stack.cpp src/console_input.cpp src/file_handler.cpp src/report.cpp -o /tmp/app_k04`
  - `g++ -std=c++17 -Wall -Wextra -pedantic tests/test_final_integration.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp src/m1.cpp src/m2.cpp src/scoring.cpp src/action_stack.cpp src/console_input.cpp src/file_handler.cpp src/report.cpp -o /tmp/test_final_integration && /tmp/test_final_integration`
  - `g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g tests/test_final_integration.cpp ... src/console_input.cpp src/file_handler.cpp src/report.cpp -o /tmp/test_final_integration_asan && ASAN_OPTIONS=detect_leaks=1 /tmp/test_final_integration_asan`
  - uji end-to-end: `timeout 20s /tmp/app_k04 < script` (menu tampil/cari/tambah/ubah/hapus/ringkasan/hitung skor/ranking/urut/cari wilayah/riwayat/simpan/muat/jejak/invalid/EOF/keluar) pada `data/dataset_synthetic.csv` (30 record).
- Hasil aktual: PASS — kompilasi aplikasi exit 0 tanpa warning/error; test integrasi final `PASS=40 FAIL=0` (normal) dan `PASS=40 FAIL=0` (ASan/UBSan, exit 0, tanpa leak/UB). E2E: muat 30 VALID; skor M1/M2/S dihitung dan disimpan; ranking S menurun menampilkan 30 record VALID dengan komponen+M1+M2+S dan alasan/daftar record non-VALID (kosong karena semua VALID); cari kode/wilayah ada-tidak ada benar; tambah/ubah/hapus berhasil; riwayat LIFO tampil; simpan/muat `data/air_bersih_k04.csv` berhasil (30 record); input nonangka/luar menu ditolak tanpa crash/loop; jejak tampil; keluar bersih.
- Masalah belum selesai: belum ada tahap 09–12; fitur stack/filehandling/jejak sudah hadir di codebase namun tahap spesifiknya belum dilaporkan terpisah; workbook data dictionary/rubrik ordinal asumsi terbuka; render Mermaid tahap 02 tetap NOT RUN.
- Kepatuhan batas: tanpa `std::sort`/`std::find`/`std::list`/`std::stack`; formula `S=0.50M1+0.50M2` dan bobot tidak diubah; tanpa commit/push; tanpa secret.

## Tahap 09 — Stack, riwayat, dan file handling

- Tanggal: 2026-12-17
- Status: PASS (kompilasi, test integrasi regresi normal+ASan, test terarah stack/filehandling normal+ASan, E2E menu)
- File dibuat:
  - `docs/stack_filehandling.md` — penjelasan Stack manual, file handling transaksional, dan perbedaan Stack data aplikasi vs Call Stack runtime.
  - `docs/stage09_test_log.txt` — log bukti aktual.
- File diubah:
  - `src/file_handler.cpp` — load dibuat transaksional ketat (commit hanya jika tidak ada error baris/record; dataset aktif tidak diganti saat gagal); save memakai CSV escaping.
  - `src/data_loader.cpp` — parser CSV mendukung quoted field/escaped quote (konsisten dengan escaping).
  - `src/main.cpp` — sukses muat mensyaratkan `errors == 0`.
  - `PROGRESS.md` — status tahap 09.
- Perintah utama: kompilasi app C++17 strict; test integrasi final normal + ASan/UBSan; test terarah tahap 09 (stack/file cases) normal + ASan/UBSan; E2E menu (riwayat LIFO, simpan/muat, muat file rusak).
- Hasil aktual: PASS — app compile exit 0; integrasi `PASS=40 FAIL=0` (normal) dan `PASS=40 FAIL=0` (ASan/UBSan, exit 0); kasus tahap 09 `PASS=15 FAIL=0` (normal) dan `PASS=15 FAIL=0` (ASan/UBSan). E2E: stack kosong aman; riwayat LIFO `hapus,ubah,tambah`; simpan/muat `data/air_bersih_k04.csv` 30 record sukses; muat file rusak dibatalkan dengan pesan baris + "Dataset aktif tidak diganti (transaksional...)" dan dataset lama tetap.
- Masalah belum selesai: tahap 10–12 belum dijalankan; workbook data dictionary/rubrik ordinal masih asumsi terbuka; render Mermaid tahap 02 NOT RUN.
- Kepatuhan batas: tanpa `std::stack`/`std::list`/`std::sort`/`std::find`; tanpa commit/push; tanpa secret.

## Tahap 10 — Pengujian fungsional dan algoritma

- Tanggal: 2026-12-17
- Status: PASS (build+test aktual; web/parity NOT RUN)
- File dibuat:
  - `docs/test_plan.md` — test plan ID/input/expected/actual/status + ringkasan eksekusi.
  - `docs/stage10_test_log.txt` — log perintah dan hasil aktual.
- File diubah:
  - `src/validation.cpp` — perbaikan minor D10-01: parameter `reason` diisi dari alasan status (sebelumnya kosong saat INVALID/DATA_INCOMPLETE), tanpa ubah formula/bobot/rentang.
  - `PROGRESS.md` — status tahap 10.
- Perintah/bukti utama:
  - Clean build app: `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp ... src/report.cpp -o /tmp/stage10/app` → PASS (exit 0).
  - Suite: `test_linked_list` PASS=92 FAIL=0; `test_sort_search_trace` PASS=34 FAIL=0; `test_m1` PASS=46 FAIL=0; `test_m2` PASS=54 FAIL=0; `test_final_integration` PASS=40 FAIL=0.
  - ASan/UBSan integrasi: PASS=40 FAIL=0, exit 0, tanpa leak/UB.
  - Cek dataset (read-only): 30 row, 30 ID unik, SYNTHETIC/seed 42, semua VALID, 0 pelanggaran rentang, defisit konsisten, 1 tie sengaja (K04-029/K04-030).
  - Kasus terarah (`/tmp/stage10_cases.cpp`): PASS=16 FAIL=0 (batas, invalid, incomplete, skenario tak dikenal, duplikat/not-found, fixture bad rows, ranking/tie-break, search).
- Hasil aktual: PASS untuk cakupan C++17/algoritma/CRUD/validasi/stack/filehandling/ranking yang diuji. Defect D10-01 diperbaiki dan diverifikasi ulang.
- Belum/NOT RUN: `web/` belum ada → parity browser/demo web NOT RUN (tahap 12); rubrik kategori skor/ordinal selain skenario belum disetujui workbook (asumsi terbuka); tahap 11–12 belum dikerjakan.
- Kepatuhan batas: tanpa `std::sort`/`std::find`/`std::list`/`std::stack`; formula/bobot tidak diubah; tanpa commit/push/secret.

## Tahap 11 — Validasi data, statistik, dan sensitivitas

- Tanggal: 2026-12-17
- Status: PASS (validator C++17 dikompilasi dan dijalankan; exit 0)
- File dibuat:
  - `tools/validate_data.cpp` — validator C++17 (header/30 record/ID unik/tipe/rentang/kategori/status/seed/origin/defisit), statistik deskriptif, ringkasan skor M1/M2/S, cek normalisasi max==min, korelasi deskriptif sintetis, sensitivitas bobot WHAT-IF.
  - `docs/validation_report.md` — laporan hasil aktual, temuan, keterbatasan, rekomendasi.
  - `docs/stage11_test_log.txt` — log perintah/hasil.
- File diubah:
  - `PROGRESS.md` — status tahap 11.
- Perintah/bukti:
  - `g++ -std=c++17 -Wall -Wextra -pedantic tools/validate_data.cpp src/data_loader.cpp src/linked_list.cpp src/validation.cpp src/m1.cpp src/m2.cpp src/scoring.cpp -o /tmp/validate_data` → BUILD_OK.
  - `/tmp/validate_data data/dataset_synthetic.csv` → `RESULT: PASS (FAIL=0)`.
- Hasil aktual (ringkas): 30 row, 30 ID unik, header OK, semua VALID/SYNTHETIC/seed 42, skenario 9/12/9, 0 bad col/type/range/category/status/defisit; loader 30 loaded 0 errors; M1/M2 dihitung OK; statistik+IQR+skor+ranking baseline tercatat; max==min constant cases=0 (guard 50 ada); WHAT-IF WI-A/WI-B menunjukkan perubahan ranking (max move 15/9) tanpa mengubah bobot baseline.
- Masalah belum selesai: workbook data dictionary/rubrik kategori skor non-skenario belum disetujui (asumsi terbuka); tahap 12 belum dikerjakan.
- Kepatuhan batas: C++17 only; bobot baseline tidak diubah; tidak ada klaim empiris/kausal/klinis/standar; tanpa commit/push/secret.

## Tahap 12 — Dokumentasi, demo, dan audit final

- Tanggal: 2026-12-17
- Status: FAIL untuk acceptance akhir karena URL demo publik belum aktif/terverifikasi; semua bagian lokal yang dijalankan PASS.
- File dibuat:
  - `README.md` — tujuan, fitur, kebutuhan C++17, build/run di Codespaces, struktur folder, dataset, troubleshooting, dan batasan.
  - `docs/technical_report.md` — laporan teknis lengkap (masalah, kebutuhan, IPO/flowchart, struktur data, formula, generator, enam RPS, implementasi, test, validasi, keterbatasan).
  - `docs/demo_guide.md` — panduan demo 8–12 menit untuk build, load 30 data, CRUD, skor, ranking, search, sorting, pointer/linked list, stack, call stack, save/load, dan web.
  - `docs/rps_mapping.md` — pemetaan enam materi RPS ke file/fungsi/bukti dengan referensi baris.
  - `docs/audit_final.md` — audit secret, audit free-tier, dan gerbang publikasi.
  - `docs/stage12_test_log.txt` — bukti perintah/results aktual.
  - `TEST_PARITY.md` — 5 vektor numerik + 5 ranking + 2 status untuk C++17 vs web; hasil aktual PASS.
  - `WEB_DEMO_URL.txt` — status jujur `DEPLOY_BLOCKED / NOT VERIFIED`, tanpa URL palsu.
  - `tests/test_parity_vectors.cpp` dan `tests/web_parity_check.js` — harness parity.
  - `web/index.html`, `web/style.css`, `web/app.js` — demo statis; salinan identik di `docs/index.html`, `docs/style.css`, `docs/app.js`.
- File diubah: `PROGRESS.md`. Tidak ada source algoritma C++17 utama yang diubah.
- Perintah/bukti utama:
  - App build: `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp ... src/report.cpp -o /tmp/stage12/app` → APP_BUILD_OK, exit 0, tanpa warning/error.
  - Suite aktual: linked list `PASS=92 FAIL=0`; sort/search/trace `PASS=34 FAIL=0`; M1 `PASS=46 FAIL=0`; M2 `PASS=54 FAIL=0`; integrasi `PASS=40 FAIL=0`; ASan/UBSan integrasi `PASS=40 FAIL=0` exit 0.
  - Validator C++17: `tools/validate_data.cpp data/dataset_synthetic.csv` → `Findings: 0 (FAIL=0)`, `RESULT: PASS`.
  - E2E console: load 30, hitung skor 30/30, ranking K04-023 S=67.40, cari kode/wilayah, riwayat LIFO, jejak call stack, simpan 30, muat 30, keluar → PASS.
  - Web: `node --check web/app.js` → NODE_CHECK_OK; `node tests/web_parity_check.js` dan harness C++17 → `OVERALL PASS`; `diff -u` keluaran keduanya → PARITY_OUTPUT_IDENTICAL; salinan `docs/` identik dengan `web/`.
  - Audit secret: 0 file/0 baris cocok dengan pola token GitHub, AWS key, private key, dan assignment kredensial. Tidak ada dependency/package manifest berbayar; tidak ada CDN/fetch/database di web.
  - Autentikasi: `git remote -v` → repository kelompok; `gh auth status` → login berhasil, token masked; tidak disalin ke repository.
- Hasil aktual: dokumentasi, demo statis lokal, parity, build/test final, validator, E2E, dan audit keamanan/biaya PASS. Saat uji parity, ekspektasi ranking posisi 4–5 awalnya salah; diperbaiki menjadi K04-004/K04-020 sesuai hasil C++17 dan tahap 11, lalu dijalankan ulang PASS. Rumus tidak diubah.
- Belum selesai:
  - Publikasi GitHub Pages, URL aktif, dan uji tanpa login: NOT RUN / `DEPLOY_BLOCKED`.
  - Persetujuan eksplisit publikasi belum diberikan; tidak ada commit/push, visibility change, atau Pages activation.
  - Render Mermaid tahap 02 tetap NOT RUN; uji klik browser nyata dan rubrik kategori ordinal di luar skenario tetap terbuka.
- Kepatuhan batas: Big Pickle/OpenCode saja, tanpa model lain; tanpa biaya/billing; tanpa secret; tanpa `std::sort`/`std::find`/`std::list`/`std::stack` pengganti implementasi manual; bobot dan formula tidak diubah.

## Status publikasi

- `PUBLISH_OK` — persetujuan eksplisit diberikan pengguna; audit secret POLICY PASS (0 pola token/kunci/kredensial, 0 nama file sensitif); repository sudah `PUBLIC`, default branch `main`, izin penulis WRITE.
- `COMMIT_PUSH_OK` — commit `30339b0` (“Tambah dokumentasi akhir, demo web, dan validasi parity”) berhasil di-push ke `origin/main`; tidak ada force-push.
- `DEPLOY_OK` — GitHub Pages aktif dari `main` folder `/docs`; build terakhir status `built` untuk commit `30339b0f99046b6b4dfcde424edb3541a744a9e7`; `error=null`.
- `URL_VERIFIED` — `https://sulthon-mcu1.github.io/K04-Pemantauan-dan-Distribusi-Air-Bersih/` diuji tanpa login: `index.html` HTTP 200/7168 byte, `style.css` HTTP 200/3571 byte, `app.js` HTTP 200/26542 byte; judul sesuai demo K04. `WEB_DEMO_URL.txt` diperbarui menjadi `ACTIVE / VERIFIED`.
- `AUTH` — `gh auth status` berhasil; token hanya masked, tidak dicatat di repository.
- Catatan: GitHub Pages menyajikan file statis; C++17 tetap implementasi utama. Render Mermaid dan uji klik browser nyata tetap `NOT RUN`.

## Server demo web lokal (Codespaces) — 2026-12-17

- Status: PASS (server statis aktif di port 8000; build C++17 dan pemeriksaan parity diulang).
- Perintah: `cd web && python3 -m http.server 8000 --bind 0.0.0.0` (dijalankan di background),
  `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp ... src/report.cpp -o /tmp/app_final_check`,
  `node tests/web_parity_check.js`.
- Bukti aktual: `ss -ltnp` menunjukkan listener `0.0.0.0:8000` (python3); `curl` untuk
  `/index.html`, `/style.css`, `/app.js` → HTTP 200 (7168/3571/26542 byte); app build exit 0
  tanpa warning; integrasi `PASS=40 FAIL=0`; parity `OVERALL PASS`.
- Eror saat percobaan: `OSError: [Errno 98] Address already in use` terjadi karena beberapa
  proses server di-start berurutan pada port yang sama. Penyebab: duplikasi listener, bukan bug
  aplikasi. Perbaikan: satu listener dipertahankan; curl dan log terakhir menunjukkan 200 OK.
- Cara buka: Codespaces → Ports → forward 8000 (visibility Public untuk dosen) atau buka
  `http://localhost:8000/index.html` dari browser lokal dengan port forwarding aktif.
- Catatan: demo web statis; C++17 tetap implementasi utama. Tidak ada commit/push atau
  perubahan Pages. `WEB_DEMO_URL.txt` tetap `NOT VERIFIED` sampai publikasi disetujui.
