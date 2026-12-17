# Catatan Algoritma Tahap 05 — Sorting, Searching, dan Call Stack

## 1. Tujuan dan batasan

Tahap ini mengintegrasikan Sorting dan Searching manual ke aplikasi console K04 serta mendokumentasikan Call Stack runtime. Tidak ada `std::sort`, `std::find`, `std::list`, atau `std::stack`. Semua data tetap 30 record fiktif dengan seed 42.

Pada tahap 05 field `s`, `m1`, dan komponen skor lain masih placeholder; tahap ini hanya menguji mekanika sorting/searching dan tie-break. Implementasi normalisasi dan bobot M1 ditambahkan pada tahap 06 (`docs/m1_method.md`); M2 dan skor akhir `S` ditambahkan pada tahap 07 (`docs/m2_method.md`).

## 2. Selection Sort manual

### Pseudocode

```text
FUNGSI selectionSort(items, key):
    n <- panjang(items)
    UNTUK i <- 0 SAMPAI n - 2:
        indeksMaks <- i
        UNTUK j <- i + 1 SAMPAI n - 1:
            JIKA lebihPrioritas(items[j], items[indeksMaks], key):
                indeksMaks <- j
        JIKA indeksMaks != i:
            TUKAR items[i] DENGAN items[indeksMaks]

FUNGSI lebihPrioritas(a, b, key):
    JIKA key = KODE: KEMBALIKAN a.kode < b.kode
    JIKA key = VOLUME:
        JIKA a.volume != b.volume: KEMBALIKAN a.volume > b.volume
        KEMBALIKAN a.kode < b.kode
    JIKA a.s != b.s: KEMBALIKAN a.s > b.s
    JIKA a.m1 != b.m1: KEMBALIKAN a.m1 > b.m1
    KEMBALIKAN a.kode < b.kode
```

- Tukar dilakukan pada objek `Candidate` penuh, bukan hanya field skor. Uji memastikan `wilayah`, `s`, dan `m1` ikut berpindah.
- Perbandingan floating point memakai toleransi `1e-12` untuk menghindari perbedaan presisi kecil dianggap sebagai tie.
- Input sorting adalah salinan record `VALID`; linked list asli tidak diubah oleh menu sort.
- Tie-break resmi tahap 05: `S` menurun, `M1` menurun, `ID`/`kode` menaik.

Bukti kode: `src/algorithms.cpp:16` (`comesBefore`) dan `src/algorithms.cpp:35` (`selectionSort`).

### Kompleksitas

- Waktu: `O(n^2)` untuk semua kasus (loop bersarang tetap dijalankan).
- Ruang tambahan: `O(1)` di luar salinan `std::vector<Candidate>` yang dibuat oleh alur ranking.
- Stabilitas: tidak stabil secara umum, tetapi tie-break deterministik membuat urutan akhir tetap dapat direproduksi.

## 3. Linear Search manual

### Pseudocode

```text
FUNGSI linearSearchByKode(list, kode):
    current <- list.head
    SELAMA current != null:
        JIKA current.data.kode = kode: KEMBALIKAN current
        current <- current.next
    KEMBALIKAN null

FUNGSI linearSearchByWilayah(list, wilayah):
    current <- list.head
    SELAMA current != null:
        JIKA current.data.wilayah = wilayah: KEMBALIKAN current
        current <- current.next
    KEMBALIKAN null
```

- ID/kode dan atribut domain wilayah sama-sama dicari dengan traversal pointer `Node*`.
- Menu pencarian kode memakai `linearSearchByKode`, bukan `list.find`, agar material Searching manual tahap ini benar-benar terpakai di aplikasi.
- Pencarian wilayah di menu memakai `std::getline` agar nilai dengan spasi seperti `Wilayah Fiktif 029` terbaca lengkap.
- Target ditemukan mengembalikan pointer node; target tidak ditemukan mengembalikan `nullptr`.

Bukti kode: `src/algorithms.cpp:50` (`linearSearchByKode`) dan `src/algorithms.cpp:61` (`linearSearchByWilayah`).

### Kompleksitas

- Waktu: `O(n)` pada kasus terbaik (target di head), rata-rata, dan terburuk (target di tail/tidak ada).
- Ruang tambahan: `O(1)`.

## 4. Call Stack runtime

### Rantai pemanggilan nyata

```text
mainMenu()
  -> showRanking(key)
     -> buildRanking(key)
        -> collectValidRecords()
        -> selectionSort(key)
     <- buildRanking()
  <- showRanking()
<- mainMenu()
```

`TraceLog::enter` menulis baris `-> namaFungsi()` dan menaikkan depth; `TraceLog::leave` menurunkan depth lalu menulis `<- namaFungsi()`. Indentasi dua spasi per level mereproduksi kedalaman frame. Ini adalah log dari pemanggilan fungsi C++ sungguhan, bukan struktur `CallStack` buatan yang menyimpan frame manual.

Bukti kode: `src/call_trace.cpp:6` (`enter`), `src/call_trace.cpp:16` (`leave`), `src/ranking_flow.cpp:3` (`collectValidRecordsTraced`), `src/ranking_flow.cpp:10` (`buildRanking`), `src/ranking_flow.cpp:20` (`showRanking`), `src/main.cpp:102` (`printRanking`), dan `src/main.cpp:118` (`main`/`mainMenu()`).

### Contoh trace dari eksekusi menu

```text
Jejak pemanggilan fungsi (log; bukan struktur CallStack tiruan):
-> mainMenu()
  -> showRanking()
    -> buildRanking()
      -> collectValidRecords()
      <- collectValidRecords()
      -> selectionSort()
      <- selectionSort()
    <- buildRanking()
  <- showRanking()
```

Kompleksitas pencatatan: `O(1)` per entri masuk/keluar dan `O(d)` ruang untuk kedalaman `d` (di sini `d = 4`).

## 5. Pengujian

File `tests/test_sort_search_trace.cpp` menguji:

1. List kosong: ranking kosong, sorting aman, search mengembalikan `nullptr`.
2. Satu elemen: sorting tidak mengubah record, pencarian depan/belakang benar.
3. Urutan terbalik enam record: sorting kode menaik dan volume menurun; seluruh field ikut tertukar.
4. Skor seri: lima record dengan kombinasi `S`/`M1` identik untuk membuktikan urutan `S` → `M1` → `kode`.
5. Status campuran: hanya `VALID` yang masuk ranking; `DATA_INCOMPLETE` dan `INVALID` tetap bisa dicari sebagai node.
6. Dataset CSV 30 record: `K04-001`, `K04-030`, dan wilayah fiktif ditemukan; `K04-999` tidak ditemukan.
7. Urutan masuk/keluar fungsi dan larangan struktur `CallStack` palsu.

Log eksekusi aktual tersimpan di `docs/stage05_test_log.txt`.
