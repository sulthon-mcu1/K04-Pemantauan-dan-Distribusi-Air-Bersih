# TEST_PARITY.md — C++17 vs Demo Web K04

Tujuan: membuktikan bahwa logika numerik dan status pada demo web statis mencerminkan program utama C++17 untuk kasus K04.

Lingkungan aktual:

- `g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`
- `node v24.22.2`
- Dijalankan dari root repository pada 2026-12-17.

## Perintah reproduksi

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  tests/test_parity_vectors.cpp \
  src/algorithms.cpp src/linked_list.cpp src/validation.cpp \
  src/data_loader.cpp src/m1.cpp src/m2.cpp src/scoring.cpp \
  -o /tmp/stage12/test_parity_vectors
/tmp/stage12/test_parity_vectors > /tmp/stage12/cpp_parity.txt

node --check web/app.js
node tests/web_parity_check.js > /tmp/stage12/js_parity.txt

diff -u /tmp/stage12/cpp_parity.txt /tmp/stage12/js_parity.txt
```

## Test vector numerik

Semua angka adalah hasil eksekusi nyata C++17 dan JavaScript dengan presisi internal; ditampilkan enam desimal di sini untuk perbandingan. Tampilan aplikasi tetap dua desimal.

| Kode | C++17 M1 | Web M1 | C++17 M2 | Web M2 | C++17 S | Web S | Status |
|---|---:|---:|---:|---:|---:|---:|---|
| K04-001 | 41.771648 | 41.771648 | 44.853634 | 44.853634 | 43.312641 | 43.312641 | PASS |
| K04-015 | 14.277963 | 14.277963 | 86.234259 | 86.234259 | 50.256111 | 50.256111 | PASS |
| K04-022 | 91.898827 | 91.898827 | 34.188341 | 34.188341 | 63.043584 | 63.043584 | PASS |
| K04-029 | 61.381456 | 61.381456 | 37.129390 | 37.129390 | 49.255423 | 49.255423 | PASS |
| K04-030 | 61.381456 | 61.381456 | 37.129390 | 37.129390 | 49.255423 | 49.255423 | PASS |

`K04-029` dan `K04-030` adalah tie sengaja; keduanya tetap identik di C++17 dan web.

## Test vector ranking

| Posisi | C++17 | Web | S (enam desimal) | Status |
|---:|---|---|---:|---|
| 1 | K04-023 | K04-023 | 67.403546 | PASS |
| 2 | K04-014 | K04-014 | 65.813167 | PASS |
| 3 | K04-022 | K04-022 | 63.043584 | PASS |
| 4 | K04-004 | K04-004 | 59.029060 | PASS |
| 5 | K04-020 | K04-020 | 57.689663 | PASS |

## Test vector status

| Kasus | Input ringkas | C++17 | Web | Status |
|---|---|---|---|---|
| INVALID | kualitas 150, di luar rentang 0–100 | `INVALID` dengan alasan mengandung `kualitas` | `INVALID` dengan alasan mengandung `kualitas` | PASS |
| DATA_INCOMPLETE | volume kosong/NaN | `DATA_INCOMPLETE` dengan alasan mengandung `volume` | `DATA_INCOMPLETE` dengan alasan mengandung `volume` | PASS |

## Hasil aktual

- `node --check web/app.js`: `NODE_CHECK_OK`.
- C++17 harness: `OVERALL PASS`.
- Web harness: `OVERALL PASS`.
- `diff -u /tmp/stage12/cpp_parity.txt /tmp/stage12/js_parity.txt`: tanpa perbedaan; `PARITY_OUTPUT_IDENTICAL`.
- Jumlah vektor: 5 numerik + 5 ranking + 2 status = 12 pemeriksaan parity.

Catatan perbaikan saat eksekusi: percobaan pertama memakai ekspektasi ranking posisi 4–5 yang salah (`K04-029`, `K04-030`). Harness C++17 menghasilkan `K04-004`, `K04-020` sesuai laporan validasi tahap 11; ekspektasi kedua harness diperbaiki, lalu dijalankan ulang hingga PASS. Tidak ada rumus C++17 atau JavaScript yang diubah untuk menyesuaikan ekspektasi.

## Batasan

- Parity ini menguji logika inti lewat Node.js, bukan klik UI browser real dan bukan eksekusi C++17 di browser.
- GitHub Pages tidak menjalankan C++17; source dan test C++17 tetap menjadi dasar penilaian algoritma.
- URL demo publik belum diverifikasi; lihat `WEB_DEMO_URL.txt`.
