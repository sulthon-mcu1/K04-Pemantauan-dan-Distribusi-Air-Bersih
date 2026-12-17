# K04 — Pemantauan dan Distribusi Air Bersih

Program utama adalah aplikasi console **C++17** untuk simulasi pemantauan (M1) dan distribusi (M2) air bersih menggunakan 30 data sintetis fiktif. Demo web di `web/` adalah antarmuka statis untuk dibuka di browser; GitHub Pages tidak menjalankan binary C++17.

## Status penyerahan

- Repository (dari `git remote origin`): `https://github.com/sulthon-mcu1/K04-Pemantauan-dan-Distribusi-Air-Bersih`
- Demo lokal: `web/index.html`
- Salinan untuk GitHub Pages: `docs/index.html`
- URL publik: lihat `WEB_DEMO_URL.txt`. Status saat ini **DEPLOY_BLOCKED / NOT VERIFIED** karena belum ada persetujuan eksplisit untuk publikasi dan Pages belum diverifikasi tanpa login.
- Audit bukti: `docs/audit_final.md`, `TEST_PARITY.md`, `docs/stage12_test_log.txt`, `PROGRESS.md`.

## Tujuan dan fitur

Aplikasi menyimulasikan penilaian prioritas wilayah fiktif dari dua modul:

- M1 Pemantauan: Volume 40% BENEFIT, Indeks kualitas simulasi 35% BENEFIT, Kontinuitas 25% BENEFIT.
- M2 Distribusi: Kebutuhan 45% URGENCY, Defisit 30% URGENCY, Jarak 25% COST.
- Skor akhir: `S = 0.50*M1 + 0.50*M2`.
- Normalisasi min–maks dihitung antar record `VALID` dalam satu skenario; `max == min` → skor 50.
- Data kosong = `DATA_INCOMPLETE`; di luar rentang = `INVALID`; keduanya tidak ikut ranking.

Fitur console:

1. Tampilkan semua record (traversal linked list).
2. Cari kode/wilayah dengan Linear Search manual.
3. Tambah, ubah, hapus record.
4. Ringkasan jumlah status.
5. Hitung skor M1/M2/S.
6. Ranking `S` dan sorting manual menurut kode/volume/M1.
7. Riwayat aksi Stack LIFO manual.
8. Simpan/muat CSV transaksional.
9. Jejak pemanggilan fungsi (Call Stack runtime) untuk rantai ranking.

Fitur demo web statis: melihat 30 record, menambah/ubah/menghapus record, validasi `VALID`/`DATA_INCOMPLETE`/`INVALID`, menghitung M1/M2/S, memilih sorting, mencari kode, memfilter data, menampilkan ranking, dan mengekspor CSV lokal.

## Kebutuhan

- GitHub Codespaces atau terminal Linux dengan `g++` mendukung C++17.
- Tidak ada dependency berbayar, database, API key, atau layanan eksternal.
- Node.js hanya diperlukan jika menjalankan pemeriksaan parity web (`tests/web_parity_check.js`); bukan kebutuhan aplikasi C++17.
- Untuk demo publik, GitHub Pages gratis dan repository publik dengan persetujuan eksplisit.

## Build dan menjalankan C++17 di Codespaces

Dari root repository:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
  src/main.cpp \
  src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp \
  src/data_loader.cpp src/ranking_flow.cpp src/m1.cpp src/m2.cpp src/scoring.cpp \
  src/action_stack.cpp src/console_input.cpp src/file_handler.cpp src/report.cpp \
  -o app
./app
```

Program otomatis membaca `data/dataset_synthetic.csv` saat startup. Untuk demonstrasi terarah, ikuti `docs/demo_guide.md`.

## Test

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_linked_list.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp -o /tmp/test_linked_list && /tmp/test_linked_list
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_sort_search_trace.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp src/m1.cpp src/m2.cpp src/scoring.cpp -o /tmp/test_sort_search_trace && /tmp/test_sort_search_trace
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_m1.cpp src/m1.cpp src/scoring.cpp src/validation.cpp src/linked_list.cpp src/data_loader.cpp src/algorithms.cpp -o /tmp/test_m1 && /tmp/test_m1
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_m2.cpp src/m1.cpp src/m2.cpp src/scoring.cpp src/validation.cpp src/linked_list.cpp src/data_loader.cpp src/algorithms.cpp -o /tmp/test_m2 && /tmp/test_m2
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_final_integration.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp src/m1.cpp src/m2.cpp src/scoring.cpp src/action_stack.cpp src/console_input.cpp src/file_handler.cpp src/report.cpp -o /tmp/test_final_integration && /tmp/test_final_integration
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc tests/test_parity_vectors.cpp src/algorithms.cpp src/linked_list.cpp src/validation.cpp src/data_loader.cpp src/m1.cpp src/m2.cpp src/scoring.cpp -o /tmp/test_parity_vectors && /tmp/test_parity_vectors
node tests/web_parity_check.js
```

## Struktur folder

- `src/` — source C++17: model, linked list, validasi, loader CSV, algoritma, M1/M2, skor, stack, file handling, report, dan menu.
- `data/dataset_synthetic.csv` — tepat 30 record sintetis, seed 42.
- `data/air_bersih_k04.csv` — file hasil simpan/muat untuk demo.
- `web/` — demo statis `index.html`, `style.css`, `app.js`.
- `docs/` — dokumentasi teknis, panduan demo, laporan audit, dan salinan Pages.
- `tests/` — harness C++17 dan pemeriksa parity JavaScript.
- `tools/` — generator dan validator data C++17.
- `PROGRESS.md`, `TEST_PARITY.md`, `WEB_DEMO_URL.txt` — status dan bukti akhir.

## Cara memakai dataset

- `data/dataset_synthetic.csv` dibaca otomatis oleh `./app`; jangan mengganti dengan data nyata.
- `tools/generate_data.cpp` dapat membangkitkan ulang dataset dengan seed default 42.
- `tools/validate_data.cpp` memeriksa struktur, rentang, status, konsistensi defisit, statistik, dan sensitivitas.
- Menu 14 menyimpan ke `data/air_bersih_k04.csv`; menu 15 memuatnya kembali secara transaksional.

## Troubleshooting

- `Dataset gagal dimuat`: pastikan menjalankan `./app` dari root repository agar path `data/dataset_synthetic.csv` ditemukan.
- `Pilihan di luar menu (1-16)`: gunakan angka 0–16.
- Input wilayah/skenario mengandung spasi: gunakan prompt teks, bukan pembaca angka.
- Muat CSV gagal: periksa pesan nomor baris; dataset aktif sengaja tidak diganti.
- Demo web kosong: buka melalui `web/index.html` atau `docs/index.html`; semua file (`index.html`, `style.css`, `app.js`) harus satu folder.
- Parity gagal: jalankan dari root repository dan gunakan Node.js yang tersedia; bandingkan keluaran C++ dan JS pada `TEST_PARITY.md`.

## Batasan

- Data, wilayah, skenario, indeks kualitas, dan skor seluruhnya sintetis/fiktif untuk simulasi UAS.
- Indeks kualitas bukan hasil laboratorium, standar air minum, diagnosis, rekomendasi klinis, atau bukti empiris.
- Demo web hanya antarmuka statis; audit algoritma utama tetap pada source dan test C++17.
- Publikasi hanya boleh dilakukan setelah persetujuan eksplisit dan audit secret bersih.
