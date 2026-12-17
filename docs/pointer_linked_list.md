# Pointer, Linked List, dan CRUD — K04

> Dokumentasi tahap 04 untuk implementasi manual singly linked list pada
> `src/models.hpp`, `src/linked_list.hpp`, `src/linked_list.cpp`, `src/validation.*`,
> `src/data_loader.*`, `src/main.cpp`, dan pengujian `tests/test_linked_list.cpp`.
> Tidak memakai `std::list`, `std::sort`, `std::find`, atau `std::stack`.

## 1. Konsep pointer dan alamat memori (konseptual)

- Setiap node dialokasikan dinamis di heap dengan `new (std::nothrow) Node(...)`; alamat aktualnya
  ditentukan runtime dan tidak dicetak/dihardcode.
- `Node*` menyimpan **alamat** node lain. `Node` memiliki `Candidate data` dan `Node* next`.
- `head` menunjuk alamat node pertama; `tail` menunjuk alamat node terakhir; `next` node terakhir
  bernilai `nullptr` (penanda akhir list).
- Dereference `current->data` / `current->next` hanya dilakukan setelah `current != nullptr`.
- Operasi `delete` membebaskan node; pointer yang menunjuk node terhapus harus segera di-relink
  atau di-set `nullptr` agar tidak menjadi dangling pointer.

Diagram konseptual (alamat hanya ilustrasi):

```
CandidateList
  head ──► [Node A | alamat 0x100] ──next──► [Node B | alamat 0x200] ──next──► [Node C | alamat 0x300] ──next──► nullptr
  tail ───────────────────────────────────────────────────────────────────────▲
  nodeCount = 3
```

## 2. Struktur data

### `Candidate` (`src/models.hpp`)

Field identitas: `kode`, `wilayah`, `skenario`. Field numerik: `volume`, `kualitas`, `kontinuitas`,
`kebutuhan`, `jarak`, `defisit` (turunan `max(0, kebutuhan - volume)` dibulatkan 2 desimal).
Metadata status: `status` (`VALID`, `DATA_INCOMPLETE`, `INVALID`) dan `alasanStatus`. Placeholder
skor untuk tahap lanjut: `skorVolume`, `skorKualitas`, `skorKontinuitas`, `skorKebutuhan`,
`skorDefisit`, `skorJarak`, `m1`, `m2`, `s`.

Nilai tidak diketahui direpresentasikan `NaN` (`quiet_NaN`) agar tidak disamarkan sebagai nol;
`validateCandidate()` memberi `DATA_INCOMPLETE` untuk field kosong/`NaN`, `INVALID` untuk nilai di
luar rentang, dan `VALID` bila semua lolos.

### `Node` dan `CandidateList`

- `struct Node { Candidate data; Node* next; }`.
- `class CandidateList` memiliki `Node* head`, `Node* tail`, `int nodeCount`; copy constructor dan
  copy assignment dihapus (`= delete`) untuk mencegah double free karena kepemilikan pointer mentah.
- Destructor memanggil `clear()`, yang menelusuri `head` sampai `nullptr`, menyimpan `next` sebelum
  `delete`, lalu mengeset `head = tail = nullptr` dan `nodeCount = 0` (aman dipanggil berulang).

## 3. Operasi CRUD dan manipulasi pointer

| Operasi | Implementasi pointer | Kompleksitas waktu | Ruang tambahan |
|---|---|---|---|
| `insertBack(c)` | Cek duplikat via `find`; alokasi node; jika `tail == nullptr` set `head = tail = node`, else `tail->next = node; tail = node`; `++nodeCount`. | O(n) karena cek duplikat (O(1) jika tanpa cek) | O(1) |
| `insertFront(c)` | Cek duplikat; `node->next = head; head = node;` jika `tail == nullptr` set `tail = node`. | O(n) karena cek duplikat | O(1) |
| `find(kode)` | Traversal `current = head; while (current != nullptr) { ... current = current->next; }` | O(n) | O(1) |
| `contains(kode)` | Memanggil `find`; hasil `!= nullptr` | O(n) | O(1) |
| `update(kode, updated)` | `find` node target; bila kode berubah, cek duplikat; salin `target->data = updated` | O(n) | O(1) |
| `removeFront()` | Simpan `old = head`; `head = head->next`; `delete old`; jika kosong `tail = nullptr` | O(1) | O(1) |
| `removeBack()` | Bila satu node hapus langsung; else traversal `previous` sampai `previous->next == tail`; `delete tail`; `tail = previous; tail->next = nullptr` | O(n) | O(1) |
| `removeByKode(kode)` | Traversal dengan `previous` dan `current`; relink `previous->next = current->next` atau `head = current->next`; perbarui `tail` bila node terakhir; `delete current`; set null bila kosong | O(n) | O(1) |
| `clear()` / destructor | Traversal menyimpan `next` sebelum `delete` tiap node; reset `head/tail/nodeCount` | O(n) | O(1) |
| `count()` | Mengembalikan `nodeCount` terpelihara | O(1) | O(1) |
| `display()` / traversal | Iterasi pointer dari `head` melalui `next` sampai `nullptr` | O(n) | O(1) |

Catatan: `removeByKode` menangani tiga posisi (awal, tengah, akhir) dalam satu alur. `tail`
diperbarui saat node terakhir dihapus; jika list menjadi kosong, `head` dan `tail` di-set `nullptr`.

## 4. Keamanan memori

- Pemeriksaan `nullptr` sebelum dereference pada traversal, `find`, `removeBack`, dan `display`.
- `new (std::nothrow)` + cek `node == nullptr` mencegah dereference alokasi gagal.
- Urutan hapus: relink pointer tetangga lebih dulu, lalu `delete`; tidak menyimpan pointer ke node
  yang sudah dihapus sehingga tidak ada dangling pointer yang dipakai.
- `clear()` dan destructor idempoten (aman dipanggil berulang); copy dilarang untuk mencegah
  double free dari dua pemilik `head` yang sama.
- Diuji dengan AddressSanitizer + UndefinedBehaviorSanitizer (`detect_leaks=1`): exit 0, tanpa
  laporan leak/use-after-free/double-free (lihat `docs/stage04_test_log.txt`).

## 5. Pemuatan CSV dan validasi

- `loadCsvIntoList("data/dataset_synthetic.csv", list, log)` memeriksa header persis 12 kolom,
  memecah baris dengan pemisah koma manual, dan memvalidasi:
  - jumlah kolom = 12; kode tidak kosong; `status` dikenal; `data_origin == SYNTHETIC`; `seed` integer;
  - numerik diparse ketat (`strtod`/`strtol`); token kosong/`NA`/`UNKNOWN` menjadi `NaN`;
  - baris gagal parse/validasi dilaporkan dengan **nomor baris** dan tidak ada record parsial
    yang dimasukkan;
  - kode duplikat ditolak dan dilaporkan nomor barisnya;
  - record yang berhasil diparse tetap divalidasi menjadi `VALID`, `DATA_INCOMPLETE`, atau `INVALID`
    (record non-VALID tidak dibuang diam-diam, tetapi tidak akan dihitung/diranking pada tahap skor).
- Dataset utama menghasilkan 30 record `VALID`, 0 error.

## 6. Menu console (`src/main.cpp`)

Menu: tampilkan record, cari kode, tambah, ubah, hapus berdasarkan kode, ringkasan jumlah/status,
hapus node awal, hapus node akhir, keluar. Input numeric tidak valid ditangani tanpa crash; keluar
memicu destructor `CandidateList` yang membebaskan seluruh node. Dataset dimuat dari CSV saat mulai;
jika gagal dibuka program tetap berjalan dengan list kosong.

## 7. Bukti pengujian

Lihat `docs/stage04_test_log.txt` dan `tests/test_linked_list.cpp` (92 check): list kosong, satu
node, banyak node, duplikat ID, ID tidak ditemukan, delete awal/tengah/akhir, update/rename,
clear/destructor, load CSV 30 record, fixture baris rusak dengan pelaporan nomor baris, serta
AddressSanitizer/UBSan.
