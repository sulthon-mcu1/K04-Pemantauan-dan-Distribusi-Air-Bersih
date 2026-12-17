# Design — K04 Pemantauan dan Distribusi Air Bersih

> Dokumen desain tahap 02: IPO, struktur data, pseudocode, flowchart, menu, validasi,
> error handling, aturan ranking, dan kompleksitas. Belum berisi source code aplikasi.
> Semua formula/rubrik adalah simulasi UAS, bukan standar resmi/lab/rekomendasi.

## 1. Rujukan dan batasan desain

- Mengacu pada `PROJECT_SPEC.md`, `AGENTS.md`, `00_README.md`, dan `01_analisis_spesifikasi.md`.
- Implementasi utama C++17 (`g++`, standard library); data tepat 30 record sintetis fiktif, default seed 42, reproducible.
- Tanpa `std::sort`, `std::find`, `std::list`, `std::stack` untuk menggantikan algoritma manual.
- Bobot tidak diubah: M1 = 40/35/25%, M2 = 45/30/25%, `S = 0.50M1 + 0.50M2`.
- Presisi internal dipertahankan; tampilan skor 2 desimal; pembulatan hanya saat tampil.
- Asumsi rentang valid dari `PROJECT_SPEC.md` Bagian 9 tetap terbuka sampai workbook data dictionary tersedia.

## 2. IPO keseluruhan

| Komponen | Isi |
|---|---|
| **Input** | Perintah menu pengguna (`0`–`6`), seed opsional (default 42), data 30 record sintetis (bangkitkan atau muat file), dan kata kunci pencarian (kode/nama fiktif). |
| **Process** | Bangkitkan/muat 30 record ke singly linked list manual → validasi status (`VALID`/`DATA_INCOMPLETE`/`INVALID`) → hitung min/max per indikator pada record `VALID` dalam dataset yang sama → normalisasi skor indikator (BENEFIT/URGENCY/COST, `max==min` → 50) → agregasi `M1`, `M2`, `S` → menu: tampil, ranking (Selection Sort manual), cari (Linear Search manual), riwayat aksi (Stack LIFO manual), simpan/muat, jejak Call Stack. |
| **Output** | Daftar 30 record + status, skor indikator dan modul untuk record `VALID`, ranking menurun record `VALID`, hasil pencarian, status stack/riwayat, jejak pemanggilan fungsi bertingkat, laporan jumlah per status dan alasan non-valid, serta konfirmasi simpan/muat. |

## 3. IPO per modul

### 3.1 M1 — Pemantauan

| Komponen | Isi |
|---|---|
| **Input** | Untuk setiap record `VALID`: `volume_air_tersedia` (liter/hari), `indeks_kualitas_air_simulasi` (skor 0–100), `kontinuitas_pasokan` (jam/hari). |
| **Process** | 1) Hitung `min`/`max` tiap indikator dari record `VALID` dalam dataset 30 record yang sama dan skenario yang sama. 2) Skor BENEFIT: `score = 100*(x-min)/(max-min)`; jika `max==min` tetapkan 50. 3) `M1 = 0.40*skorVolume + 0.35*skorKualitas + 0.25*skorKontinuitas` dengan presisi internal penuh. |
| **Output** | `skorVolume`, `skorKualitas`, `skorKontinuitas` (0–100), `M1` (0–100), dan catatan bila `max==min` (semua record indikator tersebut mendapat 50). |

Catatan domain: `indeks_kualitas_air_simulasi` sepenuhnya sintetis dan bukan parameter kesehatan, hasil laboratorium, atau standar air minum.

### 3.2 M2 — Distribusi

| Komponen | Isi |
|---|---|
| **Input** | Untuk setiap record `VALID`: `kebutuhan_air_penerima` (liter/hari), `volume_air_tersedia` (liter/hari, untuk turunan defisit), `jarak_distribusi` (km). |
| **Process** | 1) Turunkan `defisit_kebutuhan = max(0, kebutuhan_air_penerima - volume_air_tersedia)` dari variabel sumber, bukan field yang sudah dibulatkan. 2) Hitung `min`/`max` dari record `VALID` dalam dataset 30 record yang sama dan skenario yang sama. 3) URGENCY (perlakukan seperti BENEFIT) untuk kebutuhan dan defisit; COST untuk jarak: `score = 100*(max-x)/(max-min)`; jika `max==min` tetapkan 50. 4) `M2 = 0.45*skorKebutuhan + 0.30*skorDefisit + 0.25*skorJarak`, lalu `S = 0.50*M1 + 0.50*M2` setelah M1 dan M2 sah. |
| **Output** | `skorKebutuhan`, `skorDefisit`, `skorJarak`, `M2` (0–100), catatan `max==min`, dan `S = 0.50*M1 + 0.50*M2` (hanya setelah `M1` dan `M2` valid). |

Aturan arah: BENEFIT dan URGENCY sama-sama memberi skor tinggi untuk nilai lebih besar; COST memberi skor tinggi untuk jarak lebih pendek. Pemetaan ordinal sudah tersedia sebagai fungsi teruji: urgency level 0–4 → 0, 25, 50, 75, 100; cost level 0–4 → 100, 75, 50, 25, 0; level di luar 0–4 menghasilkan `NaN`. Pemetaan kategori ordinal belum didefinisikan data dictionary dan belum disetujui eksplisit, sehingga tidak dipakai pada dataset utama; grup yang dipakai adalah `skenario_fiktif`.

## 4. Struktur data

### 4.1 `Candidate`

| Field | Tipe | Keterangan |
|---|---|---|
| `kode` | string | Identitas fiktif, mis. `K04-001`, unik. |
| `namaWilayah` | string | Nama wilayah fiktif. |
| `volumeAirTersedia` | double | liter/hari; `NaN` berarti tidak diketahui. |
| `indeksKualitasAir` | double | skor sintetis 0–100; `NaN` berarti tidak diketahui. |
| `kontinuitasPasokan` | double | jam/hari; `NaN` berarti tidak diketahui. |
| `kebutuhanAirPenerima` | double | liter/hari; `NaN` berarti tidak diketahui. |
| `jarakDistribusi` | double | km; `NaN` berarti tidak diketahui. |
| `defisitKebutuhan` | double | Turunan `max(0, kebutuhanAirPenerima - volumeAirTersedia)`; dihitung hanya bila kedua input sah. |
| `status` | enum `VALID`, `DATA_INCOMPLETE`, `INVALID` | Hasil validasi record. |
| `alasanStatus` | string/daftar | Field kosong atau alasan invalid. |
| `skorVolume`, `skorKualitas`, `skorKontinuitas` | double | Skor indikator M1 0–100 (presisi internal). |
| `skorKebutuhan`, `skorDefisit`, `skorJarak` | double | Skor indikator M2 0–100 (presisi internal). |
| `m1`, `m2`, `s` | double | Agregat M1, M2, skor akhir; valid hanya untuk record `VALID`. |

Catatan: nilai hilang/unknown direpresentasikan `NaN` (bukan 0); hanya `VALID` yang diberi skor dan diikutkan ranking.

### 4.2 `Node`

| Field | Tipe | Keterangan |
|---|---|---|
| `data` | `Candidate` | Muatan record. |
| `next` | `Node*` | Pointer ke node berikutnya; `nullptr` di akhir list. |

### 4.3 Pointer dan Linked List manual

- **Singly linked list** dikelola manual dengan `head` (dan opsional `tail`) bertipe `Node*`; setiap node dialokasikan dan dibebaskan manual (tanpa `std::list`).
- **Traversal**: `Node* current = head; while (current != nullptr) { proses(current->data); current = current->next; }` — bukti nyata penggunaan pointer dan dereference.
- **Operasi**: `tambahNode()` (insert belakang; O(1) dengan `tail`, O(n) tanpa `tail`), `hapusNode(kode)` (cari O(n) lalu relink pointer O(1)), `editNode(kode)`, `telusuriList()`, `cariRecord()` (Linear Search manual).
- **Pointer parameter**: fungsi perhitungan/pencarian menerima `Node*`/`const Candidate*` untuk mengakses dan mengubah record tanpa menyalin seluruh list.
- **Kepemilikan memori**: destruktor/`bebaskanList()` menelusuri list dan membebaskan tiap node untuk mencegah kebocoran.

### 4.4 Stack LIFO manual

- Stack riwayat aksi berbasis array manual `Action riwayat[100]` dengan indeks `top` (`top = -1` berarti kosong), tanpa `std::stack`.
- `Action` mencatat jenis aksi menu dan payload ringkas (mis. kode record/seed) untuk kebutuhan undo/riwayat.
- Operasi `stackPush`, `stackPop`, `stackPeek` masing-masing O(1); kondisi penuh/kosong ditangani sebagai error terkontrol.

### 4.5 Call Stack

- Call stack dibuktikan dengan rantai pemanggilan fungsi bertingkat yang nyata:
  `mainMenu() → showRanking() → buildRanking() → collectValidRecords() → calculateM1() → scoreVolume()/scoreKualitas()/scoreKontinuitas() → calculateM2() → scoreKebutuhan()/scoreDefisit()/scoreJarak() → normalizeMinMax() → selectionSort()`.
- Setiap fungsi mencatat entri/keluar ke log ringkas (`catatCallStack("masuk: ...")`, `catatCallStack("keluar: ...")`) sehingga urutan LIFO runtime dapat ditampilkan. Tidak membuat struktur `CallStack` palsu untuk menggantikan call stack mesin.

## 5. Pseudocode

### 5.1 Program utama
```
PROSEDUR mainMenu()
    dataset <- buatDatasetSintetis(seed = 42)   // tepat 30 record fiktif
    validasiSemua(dataset)
    hitungSemuaSkor(dataset)
    ULANGI
        tampilkanMenu()
        pilihan <- bacaPilihan()
        KASUS pilihan
            0: SELESAI
            1: tampilkanSemuaRecord(dataset)
            2: tampilkanRanking(dataset)        // Selection Sort + ranking VALID
            3: cariRecord(dataset, key)         // Linear Search manual
            4: kelolaRiwayatAksi()              // Stack LIFO manual
            5: simpanAtauMuat(dataset)          // file handling tahap 09
            6: tampilkanJejakCallStack()
            LAINNYA: tampilkanPesan("Pilihan tidak valid")
        SELESAI KASUS
    SAMPAI pilihan = 0
SELESAI PROSEDUR
```

### 5.2 Bangkitkan dataset dan validasi
```
FUNGSI buatDatasetSintetis(seed):
    inisialisasi PRNG deterministik dengan seed
    head <- nullptr
    UNTUK i = 1 SAMPAI 30:
        c <- Candidate fiktif hasil PRNG (termasuk sesekali nilai unknown/out-of-range
             untuk demonstrasi DATA_INCOMPLETE/INVALID)
        tambahNode(head, c)
    KEMBALIKAN head

FUNGSI validasiRecord(c):
    JIKA ada field wajib yang kosong/NaN:
        c.status <- DATA_INCOMPLETE; catat field; KEMBALIKAN
    JIKA ada field non-numerik ATAU di luar rentang valid ATAU kode duplikat:
        c.status <- INVALID; catat alasan; KEMBALIKAN
    c.defisitKebutuhan <- max(0, c.kebutuhanAirPenerima - c.volumeAirTersedia)
    c.status <- VALID
```

### 5.3 Normalisasi dan skor
```
FUNGSI normalisasiMinMax(x, min, max, arah):
    JIKA max == min: KEMBALIKAN 50
    JIKA arah = BENEFIT ATAU URGENCY:
        KEMBALIKAN 100.0 * (x - min) / (max - min)
    JIKA arah = COST:
        KEMBALIKAN 100.0 * (max - x) / (max - min)

FUNGSI hitungSkorAkhir(dataset):
    catatCallStack("masuk hitungSkorAkhir")
    kumpulan <- kumpulkanRecordValid(dataset)
    JIKA kumpulan kosong: catatCallStack("keluar"); KEMBALIKAN
    UNTUK tiap indikator: hitung min dan max dari kumpulan VALID
    UNTUK tiap record VALID:
        hitung skor indikator (max==min -> 50) dengan presisi internal
        m1 <- 0.40*skorVolume + 0.35*skorKualitas + 0.25*skorKontinuitas
        m2 <- 0.45*skorKebutuhan + 0.30*skorDefisit + 0.25*skorJarak
        s  <- 0.50*m1 + 0.50*m2
    catatCallStack("keluar hitungSkorAkhir")
```

### 5.4 Sorting manual (Selection Sort) untuk ranking
```
FUNGSI urutkanRankingMenurun(daftar, n):
    // daftar berisi pointer ke record VALID; tanpa std::sort
    UNTUK i = 0 SAMPAI n - 2:
        indeksMaks <- i
        UNTUK j = i + 1 SAMPAI n - 1:
            JIKA lebihPrioritas(daftar[j], daftar[indeksMaks]):
                indeksMaks <- j
        JIKA indeksMaks != i: tukar(daftar[i], daftar[indeksMaks])

FUNGSI lebihPrioritas(a, b):
    JIKA a.s != b.s: KEMBALIKAN a.s > b.s
    JIKA a.m1 != b.m1: KEMBALIKAN a.m1 > b.m1
    KEMBALIKAN a.kode < b.kode
```

### 5.5 Searching manual (Linear Search)
```
FUNGSI cariRecord(head, key):
    current <- head; posisi <- 1
    SELAMA current != nullptr:
        JIKA current.data.kode = key ATAU current.data.namaWilayah = key:
            KEMBALIKAN {ditemukan: true, node: current, posisi: posisi}
        current <- current.next; posisi <- posisi + 1
    KEMBALIKAN {ditemukan: false}
```

### 5.6 Stack LIFO manual
```
FUNGSI stackPush(stack, aksi):
    JIKA stack.top = KAPASITAS - 1: KEMBALIKAN false (stack penuh)
    stack.top <- stack.top + 1; stack.item[stack.top] <- aksi; KEMBALIKAN true

FUNGSI stackPop(stack):
    JIKA stack.top = -1: KEMBALIKAN false (stack kosong)
    aksi <- stack.item[stack.top]; stack.top <- stack.top - 1; KEMBALIKAN aksi

FUNGSI stackPeek(stack):
    JIKA stack.top = -1: KEMBALIKAN kosong
    KEMBALIKAN stack.item[stack.top]
```

### 5.7 Simpan/muat file (rencana tahap 09)
```
FUNGSI simpanDataset(head, namaFile):
    buka namaFile untuk tulis; JIKA gagal -> laporkan error I/O, data memori tetap
    tulis metadata seed dan header field
    telusuri linked list; tulis 30 baris Candidate
    tutup file; catat status SIMPAN BERHASIL

FUNGSI muatDataset(namaFile):
    buka namaFile; JIKA gagal -> laporkan error, pertahankan dataset lama
    baca header dan baris; JIKA format salah ATAU jumlah baris != 30 -> tolak muat
    bangun linked list baru 30 node; validasi ulang status tiap record
```

## 6. Menu aplikasi (console)

| No | Menu | Fungsi |
|---|---|---|
| 1 | Tampilkan 30 record | Menampilkan field, status, dan alasan non-valid; ringkasan jumlah per status. |
| 2 | Ranking | Validasi → hitung skor → Selection Sort manual → ranking `S` menurun hanya `VALID`. |
| 3 | Cari record | Linear Search manual pada linked list berdasarkan kode/nama fiktif. |
| 4 | Riwayat aksi (Stack) | Push/pop/peek stack LIFO manual, tampilkan isi stack. |
| 5 | Simpan/Muat dataset | Simpan/muat 30 record ke/dari file (rencana tahap 09). |
| 6 | Jejak Call Stack | Tampilkan log pemanggilan fungsi bertingkat dari hitung skor/ranking. |
| 7 | Hapus node awal | CRUD linked list: `removeFront()`. |
| 8 | Hapus node akhir | CRUD linked list: `removeBack()`. |
| 9 | Urutkan menurut kode | Selection Sort manual pada salinan record `VALID`. |
| 10 | Urutkan menurut volume | Selection Sort manual; kriteria domain volume menurun. |
| 11 | Urutkan menurut M1 | Selection Sort manual pada field `M1`; `S` sudah dihitung tahap 07, ranking berdasarkan `S` menyusul tahap 08. |
| 12 | Cari berdasarkan wilayah | Linear Search manual pada atribut domain wilayah. |
| 13 | Tampilkan jejak pemanggilan | Log masuk/keluar fungsi runtime, bukan struktur buatan. |
| 0 | Keluar | Membebaskan linked list dan selesai. |

Pilihan di luar rentang menu aktual atau input non-numerik ditolak dengan pesan dan menu diulang tanpa crash.

## 7. Validasi dan error handling

- **Urutan status**: jika ada field wajib kosong/unknown/`NaN` → `DATA_INCOMPLETE`; selain itu jika ada field non-numerik, di luar rentang, atau kode duplikat → `INVALID`; jika semua lolos → `VALID`.
- **Rentang valid (asumsi terbuka)**: volume 0–1.000.000 liter/hari; kualitas 0–100; kontinuitas 0–24 jam/hari; kebutuhan 0–1.000.000 liter/hari; defisit turunan ≥ 0; jarak 0–1.000 km. Wajib dikonfirmasi ke workbook data dictionary sebelum simulasi.
- **Non-valid**: tidak diberi skor 0, tidak dihitung, tidak diranking; tetap ditampilkan di daftar dengan status dan alasan.
- **Error input menu**: pilihan tidak dikenal/non-numerik → pesan error, ulangi menu.
- **File I/O**: gagal buka/baca/tulis, header rusak, atau jumlah baris ≠ 30 → pesan error dan dataset memori lama dipertahankan.
- **Alokasi memori**: kegagalan alokasi node dilaporkan; list yang sudah ada tetap konsisten.
- **Stack**: push saat penuh / pop-peek saat kosong mengembalikan status error tanpa undefined behavior.
- **Dataset tanpa record VALID**: ranking kosong dan dilaporkan, bukan error crash; `max==min` → semua skor indikator 50 dan dicatat.
- **Pembagian nol**: dicegah oleh aturan `max==min` → 50.

## 8. Aturan ranking

1. Kumpulkan hanya pointer record berstatus `VALID`.
2. Min/max indikator dihitung dari record `VALID` dalam dataset 30 record yang sama dan skenario yang sama; tidak lintas dataset/kelompok.
3. Skor indikator dihitung pada presisi internal penuh; tidak dibulatkan sebelum agregasi.
4. `M1`, `M2`, `S` dihitung sesuai bobot; tampilan 2 desimal.
5. Urutan ranking: `S` menurun. Tie-break deterministik: `M1` menurun, lalu `kode`/ID lebih kecil (leksikografis menaik).
6. Record `DATA_INCOMPLETE`/`INVALID` tidak pernah masuk ranking; dilaporkan terpisah.

## 9. Flowchart Mermaid

### 9.1 Alur utama
```mermaid
flowchart TD
    A(["Mulai"]) --> B["Bangkitkan atau muat 30 record sintetis"]
    B --> C["Validasi semua record"]
    C --> D["Hitung skor indikator, M1, M2, S untuk record VALID"]
    D --> E["Tampilkan menu"]
    E --> F{"Pilihan menu?"}
    F -- "1" --> G["Tampilkan 30 record dan status"]
    F -- "2" --> H["Ranking dengan Selection Sort manual"]
    F -- "3" --> I["Cari record dengan Linear Search manual"]
    F -- "4" --> J["Riwayat aksi dengan Stack LIFO manual"]
    F -- "5" --> K["Simpan atau muat dataset"]
    F -- "6" --> L["Tampilkan jejak Call Stack"]
    F -- "0" --> M(["Selesai"])
    F -- "lainnya" --> N["Pesan pilihan tidak valid"]
    G --> E
    H --> E
    I --> E
    J --> E
    K --> E
    L --> E
    N --> E
```

### 9.2 Input dan validasi
```mermaid
flowchart TD
    A(["Input record Candidate"]) --> B{"Semua field wajib ada dan bukan NaN?"}
    B -- "Tidak" --> C["Status = DATA_INCOMPLETE; catat field kosong"]
    B -- "Ya" --> D{"Semua numerik dan dalam rentang valid?"}
    D -- "Tidak" --> E["Status = INVALID; catat alasan"]
    D -- "Ya" --> F{"Kode unik dan konsisten?"}
    F -- "Tidak" --> E
    F -- "Ya" --> G["Status = VALID; hitung defisit = max(0, kebutuhan - volume)"]
    C --> H["Tidak dihitung dan tidak diranking"]
    E --> H
    G --> I["Masukkan ke kumpulan record VALID"]
```

### 9.3 Hitung skor
```mermaid
flowchart TD
    A(["hitungSkorAkhir(dataset)"]) --> B["catatCallStack masuk hitungSkorAkhir"]
    B --> C["Hitung min dan max tiap indikator dari record VALID"]
    C --> D["hitungSkorModul M1 -> hitungSkorIndikator"]
    D --> E{"max == min?"}
    E -- "Ya" --> F["Skor indikator = 50"]
    E -- "Tidak" --> G["BENEFIT atau URGENCY: 100*(x-min)/(max-min); COST: 100*(max-x)/(max-min)"]
    F --> H["M1 = 0.40*skorVolume + 0.35*skorKualitas + 0.25*skorKontinuitas"]
    G --> H
    H --> I["hitungSkorModul M2 -> hitungSkorIndikator"]
    I --> J["M2 = 0.45*skorKebutuhan + 0.30*skorDefisit + 0.25*skorJarak"]
    J --> K["S = 0.50*M1 + 0.50*M2 dengan presisi internal"]
    K --> L["catatCallStack keluar hitungSkorAkhir"]
```

### 9.4 Sorting dan ranking
```mermaid
flowchart TD
    A(["Mulai ranking"]) --> B["Kumpulkan pointer record VALID"]
    B --> C{"Jumlah record VALID lebih dari 1?"}
    C -- "Tidak" --> D(["Ranking selesai"])
    C -- "Ya" --> E["Selection Sort: i = 0"]
    E --> F["Cari indeks maksimum S pada rentang i sampai n-1"]
    F --> G["Tukar daftar i dengan daftar indeksMaks"]
    G --> H{"i kurang dari n-1?"}
    H -- "Ya" --> I["i = i + 1"]
    I --> F
    H -- "Tidak" --> J["Tampilkan ranking S menurun; tie-break M1 lalu kode"]
    J --> D
```

### 9.5 Searching
```mermaid
flowchart TD
    A(["Mulai cari(key)"]) --> B["current = head; posisi = 1"]
    B --> C{"current bukan nullptr?"}
    C -- "Tidak" --> D["Tidak ditemukan"]
    C -- "Ya" --> E{"Kode atau nama wilayah cocok?"}
    E -- "Ya" --> F["Kembalikan pointer current dan posisi"]
    E -- "Tidak" --> G["current = current.next; posisi = posisi + 1"]
    G --> C
    D --> H(["Selesai"])
    F --> H
```

### 9.6 Penyimpanan (simpan/muat)
```mermaid
flowchart TD
    A(["Menu simpan atau muat"]) --> B{"Aksi?"}
    B -- "Simpan" --> C["Buka file data/air_bersih_k04.csv"]
    C --> D{"File bisa dibuka?"}
    D -- "Tidak" --> E["Pesan error I/O; data memori tidak berubah"]
    D -- "Ya" --> F["Tulis metadata seed dan header, lalu 30 baris Candidate"]
    F --> G["Tutup file; catat SIMPAN BERHASIL"]
    B -- "Muat" --> H["Buka file dan periksa header serta jumlah baris"]
    H --> I{"Format valid dan jumlah baris = 30?"}
    I -- "Tidak" --> J["Tolak muat; pertahankan dataset lama"]
    I -- "Ya" --> K["Bangun ulang linked list 30 node dan validasi status tiap record"]
    K --> L["Catat MUAT BERHASIL"]
```

## 10. Analisis kompleksitas

Notasi `n` = jumlah record (tetap 30 pada kasus ini, tetapi analisis ditulis umum).

| Operasi | Waktu | Ruang tambahan | Catatan |
|---|---|---|---|
| Bangkitkan 30 record + tambah node | O(n) | O(n) | Insert belakang O(1) per node dengan `tail`. |
| Traversal linked list | O(n) | O(1) | Menelusuri `next` sampai `nullptr`; akses indeks ke-k O(n). |
| Validasi semua record | O(n) | O(1) | Jumlah field konstan per record. |
| Hitung min/max tiap indikator | O(n) per indikator (×6) = O(n) | O(1) | Hanya record `VALID` dalam dataset. |
| Hitung skor indikator + agregasi M1/M2/S | O(n) | O(1) | Operasi aritmetika konstan per record. |
| **Selection Sort** ranking | **O(n²)** | O(n) untuk array pointer; O(1) bila menukar tautan | Perbandingan ± n(n-1)/2; tidak memakai `std::sort`. |
| **Linear Search** | **O(n)** worst-case, O(1) best-case | O(1) | Tanpa `std::find`. |
| **Stack push/pop/peek** | **O(1)** | O(1) | Array manual dengan indeks `top`; kapasitas tetap. |
| Call Stack runtime | O(1) frame per rantai panggilan | O(kedalaman) = O(1) | Kedalaman rantai tetap; log opsional O(panjang log). |
| Hapus node berdasarkan kode | O(n) cari + O(1) relink | O(1) | Tanpa `std::list`. |
| Simpan/muat file | O(n) | O(n) saat muat membangun list baru | Jumlah baris divalidasi = 30. |

Kesimpulan: pemrosesan dataset O(n); dominasi biaya ada pada Selection Sort O(n²) yang wajar untuk 30 record dan sengaja manual untuk memenuhi materi RPS. Operasi stack O(1) hanya jika implementasi array/pointer dengan indeks `top` dan tanpa pencarian/realokasi.

## 11. Asumsi terbuka

- Rentang valid numerik pada Bagian 7 masih asumsi sampai workbook data dictionary tersedia.
- Normalisasi min–maks dihitung dari record `VALID` dalam dataset 30 record yang sama (record non-valid tidak memiliki nilai sah untuk ikut min/max).
- Bila kategori ordinal dipakai kelak, pemetaan level dan persetujuannya wajib dicatat eksplisit sebelum simulasi.
- Format file `data/air_bersih_k04.csv` adalah rencana untuk tahap 09, belum diimplementasikan pada tahap ini.
