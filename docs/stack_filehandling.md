# Tahap 09 — Stack Manual dan File Handling (K04)

## 1. Stack data aplikasi (riwayat aksi)

Implementasi Stack manual ada di `src/action_stack.hpp` dan `src/action_stack.cpp`:
- Penyimpanan: array tetap `Action items_[ACTION_STACK_CAPACITY]` dengan `ACTION_STACK_CAPACITY = 100`.
- Penanda top: `top_` (jumlah elemen; indeks top adalah `top_ - 1`).
- Operasi:
  - `push(label, detail)`: menolak jika penuh (`top_ >= capacity`) → aman dari overflow; jika ada ruang, simpan di `items_[top_]` lalu `++top_`.
  - `pop(out)`: menolak jika kosong (`top_ == 0`); jika ada, `--top_`, salin elemen top, lalu bersihkan slot.
  - `peek(out)`: baca `items_[top_-1]` tanpa mengubah `top_`; gagal jika kosong.
  - `isEmpty()` / `count()` / `print()` untuk pemeriksaan dan tampilan.
- Sifat LIFO: aksi terakhir yang di-`push` adalah aksi pertama yang di-`pop`/muncul paling atas pada `print()`.

Penggunaan nyata (menu `src/main.cpp`): setiap aksi mutasi/perintah penting memanggil `recordAction()` yang melakukan `push` ke `ActionStack` (contoh: `tambah`, `ubah`, `hapus`, `simpan`, `muat`, `hitung-skor`, `ranking-S`, `cari-*`, `urut`, `tampil`, `ringkasan`). Menu 13 menampilkan riwayat LIFO; aksi tetap dijalankan bila stack penuh (pesan peringatan), sehingga overflow tidak merusak program.

## 2. File handling CSV (save/load)

Implementasi: `src/file_handler.hpp/.cpp` (save/load transaksional) dan `src/data_loader.cpp` (parser/validasi CSV).

### Save (`saveListToCsv`)
- Menolak list kosong (tidak menulis file kosong yang menyesatkan).
- Menulis header tetap + 30/berapa pun record aktif dengan format konsisten (angka `fixed` 2 desimal via `round2`; nilai non-finite/NaN → `NA`).
- Escaping CSV (`escapeCsv`): field yang mengandung koma/kutip/newline dibungkus kutip ganda dan kutip ganda di-escape (`""`).
- Cek kegagalan buka/tulis (`ofstream`), kembalikan error.

### Load (`loadListReplacing` + `loadCsvIntoList`) — transaksional
1. Parse ke `CandidateList fresh` (struktur sementara), **bukan** ke list aktif.
2. Validasi: file bisa dibuka, header persis sesuai, jumlah kolom 12, kode tidak kosong/duplikat, numerik dapat diparse (`NA/UNKNOWN/kosong` → missing), status/origin/seed valid, setiap record divalidasi (`VALID`/`DATA_INCOMPLETE`/`INVALID` + alasan).
3. Baris rusak ditolak (tidak dimasukkan parsial) dan dihitung sebagai `errors` dengan nomor baris.
4. Commit hanya jika `fileOpened && headerValid && loaded > 0 && errors == 0`. Jika ada error/kosong/tidak ada record valid yang dimuat, fungsi mengembalikan summary dan **dataset aktif tidak diganti** (`swapLists` tidak dipanggil) + pesan pembatalan.
5. Menu menampilkan log baris bermasalah dan pesan “Muat GAGAL; dataset lama tetap dipertahankan.” bila tidak committed.

Kasus yang ditangani: file tidak ditemukan, file kosong/header rusak, field kurang/kolom salah, nilai numerik tidak bisa diparse, status/origin/seed salah, ID duplikat, error tulis, dan muat gagal tanpa merusak data aktif.

## 3. Perbedaan Stack data aplikasi vs Call Stack runtime

| Aspek | Stack data aplikasi (`ActionStack`) | Call Stack runtime |
|---|---|---|
| Siapa yang mengelola | Kode program (manual, array + `top_`) | Runtime/kompilator/OS saat fungsi dipanggil |
| Isi | Data aksi (`label`, `detail`) riwayat pengguna | Frame pemanggilan fungsi (return address, parameter, variabel lokal) |
| Operasi terlihat | `push/pop/peek/isEmpty` eksplisit di source | Masuk/keluar fungsi otomatis; kita hanya mengamati lewat alur pemanggilan |
| Tujuan di proyek | Fitur riwayat/undo-sederhana (LIFO) untuk menu | Menunjukkan rantai pemanggilan nyata `showRanking -> buildRanking -> collectValidRecords/calculateM1/calculateM2/selectionSort` (direkam oleh `TraceLog`, bukan struktur stack buatan) |
| Lifetime/kontrol | Dikontrol menu; kapasitas tetap 100; overflow ditolak | Dikontrol eksekusi fungsi; tidak di-push/pop manual oleh aplikasi |

`TraceLog` di proyek hanya mencatat jejak masuk/keluar fungsi untuk membuktikan Call Stack runtime; ia bukan pengganti Call Stack dan bukan `std::stack`.
