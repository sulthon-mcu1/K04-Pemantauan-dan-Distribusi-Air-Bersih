# Panduan Demo 8–12 Menit — K04

Demo ini menampilkan build, data 30 record, CRUD, perhitungan, ranking, pencarian, sorting, pointer/linked list, stack, call stack, dan save/load. Jalankan dari root repository.

## Persiapan (0:00–1:00)

Tunjukkan struktur singkat: `src/`, `data/dataset_synthetic.csv`, `tests/`, `web/`, `docs/`, `TEST_PARITY.md`, dan `WEB_DEMO_URL.txt`. Tekan bahwa data fiktif dan C++17 tetap implementasi utama.

## Build (1:00–2:00)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
  src/main.cpp src/algorithms.cpp src/call_trace.cpp src/linked_list.cpp \
  src/validation.cpp src/data_loader.cpp src/ranking_flow.cpp src/m1.cpp \
  src/m2.cpp src/scoring.cpp src/action_stack.cpp src/console_input.cpp \
  src/file_handler.cpp src/report.cpp -o app
./app
```

Tunjukkan baris successful build tanpa warning dan pesan load awal: `Dimuat=30 | errors=0 | VALID=30 | DATA_INCOMPLETE=0 | INVALID=0`.

## Menu dan alur 10 menit

| Waktu | Aksi di console | Yang ditunjukkan |
|---|---|---|
| 2:00–2:30 | Menu 1 | Traversal linked list 30 record; tunjuk `head/tail/next` di `src/linked_list.hpp` dan `src/models.hpp`. |
| 2:30–3:15 | Menu 3, 4, 5 | Tambah satu record fiktif, ubah field, lalu hapus kode tersebut; tunjuk riwayat bertambah. |
| 3:15–3:45 | Menu 6 | Ringkasan status: 30 `VALID`; jelaskan missing → `DATA_INCOMPLETE`, out-of-range → `INVALID`. |
| 3:45–4:30 | Menu 7 | Hitung skor; tunjuk `Skor tersimpan: 30 dari 30 record VALID`. |
| 4:30–5:30 | Menu 8 | Ranking S menurun; sorot `K04-023` sebagai urutan 1 dengan S=67.40. |
| 5:30–6:15 | Menu 9, 10, 11 | Sorting manual menurut kode, volume, dan M1; bandingkan urutan dengan ranking. |
| 6:15–6:45 | Menu 2 lalu `K04-015`; Menu 12 lalu `Wilayah Fiktif 029` | Linear Search kode dan wilayah; tunjuk record ketemu dan kode tak ditemukan jika ingin. |
| 6:45–7:15 | Menu 13 | Stack LIFO: aksi terakhir tampil lebih atas; tunjuk `push/pop/peek` di `src/action_stack.cpp`. |
| 7:15–8:15 | Menu 16 | Jejak nyata: `mainMenu() -> showRanking() -> buildRanking() -> calculateM1()/calculateM2() -> selectionSort()`. |
| 8:15–9:00 | Menu 14 lalu 15 | Simpan ke `data/air_bersih_k04.csv`, lalu muat kembali: `dimuat=30 | VALID=30 | errors=0`. |
| 9:00–10:00 | Buka `web/index.html` atau URL Pages jika aktif | Tunjukkan 30 data, tombol Hitung, filter, sorting, pencarian kode, dan ranking; coba kosongkan volume untuk `DATA_INCOMPLETE` atau isi kualitas 150 untuk `INVALID`. |
| 10:00–10:30 | Tunjukkan `TEST_PARITY.md` | Jelaskan lima vektor sama di C++17 dan web menghasilkan M1/M2/S identik. |
| 10:30–11:00 | Menu 0 | Keluar bersih; ringkas batasan demo web dan status publikasi. |

## Contoh input cepat

Untuk demonstrasi non-interaktif setelah build:

```bash
printf '6\n7\n8\n2\nK04-015\n12\nWilayah Fiktif 029\n13\n16\n14\n15\n0\n' | ./app
```

## Yang harus terlihat

- Tepat 30 record fiktif dengan seed 42.
- Skor dua desimal, presisi internal tidak dibulatkan sebelum agregasi.
- Hanya record `VALID` yang dihitung dan diranking.
- Selection Sort dan Linear Search manual, bukan `std::sort`/`std::find`.
- Pointer/linked list manual dan stack LIFO manual.
- Call stack melalui pemanggilan fungsi bertingkat, bukan string palsu.
- Save/load 30 record dengan load transaksional.
- Demo web menampilkan status dan angka yang sama dengan C++17 pada vektor parity.

## Jika demo publik belum aktif

Buka `web/index.html` langsung di browser atau gunakan salinan `docs/index.html`. Catat status di `WEB_DEMO_URL.txt`; jangan menyatakan URL aktif sebelum diuji tanpa login.
