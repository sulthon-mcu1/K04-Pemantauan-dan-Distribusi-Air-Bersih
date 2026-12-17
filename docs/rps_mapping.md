# Pemetaan Enam Materi RPS — K04

| No | Materi | File / lokasi | Fungsi atau struktur | Bukti pengujian / demo |
|---:|---|---|---|---|
| 1 | Sorting manual | `src/algorithms.cpp:16`, `src/algorithms.cpp:41` | `comesBefore`, `selectionSort` dengan loop bersarang dan tukar seluruh `Candidate`. Rantai ranking di `src/ranking_flow.cpp:72` dan menu di `src/main.cpp:246`. | `tests/test_sort_search_trace.cpp` PASS=34; menu 8–11; ranking menampilkan 30 record VALID Urut S menurun. |
| 2 | Searching manual | `src/algorithms.cpp:56`, `src/algorithms.cpp:67` | `linearSearchByKode`, `linearSearchByWilayah` melakukan scan berurutan lewat linked list. | `tests/test_sort_search_trace.cpp` PASS=34; menu 2 mencari `K04-015`, menu 12 mencari `Wilayah Fiktif 029`, kode tak ditemukan ditolak. |
| 3 | Pointer | `src/models.hpp:46`, `src/linked_list.hpp:10` | `Node* next`, `Node* head`, `Node* tail`; alokasi/penautan ulang di `src/linked_list.cpp:15` dan `:23`. | Test linked list 92 PASS; ASan/UBSan exit 0; demo menu 1 menunjukkan traversal. |
| 4 | Linked List manual | `src/linked_list.hpp:8`, `src/linked_list.cpp:11` | `CandidateList` dengan `insertBack`, `insertFront`, `find`, `removeFront`, `removeBack`, `removeByKode`, `clear`; tanpa `std::list`. | `tests/test_linked_list.cpp` PASS=92; CRUD menu 3–5; load CSV 30 node; save/load 30 record. |
| 5 | Stack LIFO manual | `src/action_stack.hpp:14`, `src/action_stack.cpp:5` | `ActionStack` berbasis array tetap dan `top_`; `push`, `pop`, `peek`, `print` newest-first; tanpa `std::stack`. | Test integrasi 40 PASS; menu 13 menampilkan `cari-wilayah`, `cari-kode`, urutan terbaru di atas. |
| 6 | Call Stack via fungsi bertingkat | `src/call_trace.cpp:6`, `src/main.cpp:247`, `src/report.cpp:101`, `src/ranking_flow.cpp:86` | `TraceLog::enter/leave`; rantai `mainMenu -> writeRankingReport -> showRanking -> buildRanking -> collectValidRecords/calculateM1/calculateM2/selectionSort`. | Menu 16 menampilkan masuk/keluar fungsi dengan kedalaman; test sort/search/trace 34 PASS dan integrasi 40 PASS. |

## Catatan pembeda

- Stack LIFO di `ActionStack` adalah struktur data aplikasi untuk riwayat aksi.
- Call Stack adalah jejak runtime dari pemanggilan fungsi nyata, bukan `std::stack` dan bukan daftar statis.
- Sorting dan searching memakai implementasi manual; linked list memakai `Node* next` manual.
- Bukti lengkap ada di `docs/stage04_test_log.txt`, `docs/stage05_test_log.txt`, `docs/stage08_test_log.txt`, `docs/stage09_test_log.txt`, dan `docs/stage12_test_log.txt`.
