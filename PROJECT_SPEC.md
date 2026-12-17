# PROJECT_SPEC.md — K04 Pemantauan dan Distribusi Air Bersih

> Dokumen ini merupakan spesifikasi tahap 01 (analisis kebutuhan dan spesifikasi).
> Seluruh data, indeks, rubrik, dan formula bersifat simulasi UAS; bukan kebijakan resmi,
> standar air minum, diagnosis, atau bukti empiris.

## 0. Status dokumen sumber

- Kode kelompok dan tema K04 — **Pemantauan dan Distribusi Air Bersih** dikonfirmasi dari `01_analisis_spesifikasi.md`.
- Dokumen sumber pembagian kelompok dan workbook data dictionary **tidak ditemukan** di workspace/repository ini (hanya file prompt `00_README.md` s.d. `12_dokumentasi_demo_audit.md` dan `README.md` dasar).
- Karena itu, rentang valid numerik dan rubrik kategori yang tidak tercantum di spesifikasi ditandai eksplisit sebagai **asumsi terbuka** yang wajib dicocokkan dengan workbook data dictionary sebelum simulasi/implementasi (lihat Bagian 9).
- Bobot, satuan, arah skor, formula, dan catatan domain **disalin apa adanya** dari `01_analisis_spesifikasi.md` dan tidak diubah.

## 1. Masalah

Pemantauan ketersediaan dan distribusi air bersih membutuhkan penilaian terukur atas dua sisi:

1. **M1 — Pemantauan**: seberapa baik ketersediaan, kualitas simulasi, dan kontinuitas pasokan air pada suatu penerima/wilayah.
2. **M2 — Distribusi**: seberapa besar kebutuhan yang belum terpenuhi, defisit kebutuhan, dan biaya jarak distribusi.

Tanpa formulasi dan urutan ranking yang konsisten, penilaian kebutuhan vs ketersediaan menjadi subjektif dan rawan mencampur data tidak lengkap/tidak valid dengan data sah.

## 2. Tujuan

- Menyediakan program console **C++17** modular yang mengelola tepat **30 record data sintetis** (fiktif, seed default 42, reproducible).
- Menghitung skor indikator 0–100 dan agregasi modul M1, M2, lalu skor akhir `S = 0.50M1 + 0.50M2` untuk record `VALID`.
- Menyajikan ranking akhir hanya dari record `VALID` serta laporan status `DATA_INCOMPLETE` dan `INVALID` secara transparan.
- Mendemonstrasikan enam materi RPS secara nyata: Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, dan Call Stack.
- Menyediakan demo web statis sebagai antarmuka uji (bukan pengganti implementasi C++17), serta dokumentasi dan bukti pengujian.

## 3. Aktor

| Aktor | Peran |
|---|---|
| Operator/Pengguna console | Menjalankan menu, memuat/membuat dataset, melihat rekap, mencari, mengurutkan, melihat ranking, dan melihat jejak call stack. |
| Program C++17 | Unit utama pengelolaan data, linked list, stack, sorting/searching manual, perhitungan skor, dan ranking. |
| Demo web statis (tahap 12) | Antarmuka uji HTML/CSS/JS yang mencerminkan logika C++17 untuk parity test. |
| Dosen/Penguji | Memeriksa source, dokumentasi, `PROGRESS.md`, `TEST_PARITY.md`, dan bukti pengujian. |

## 4. Ruang lingkup

**Termasuk:**
- Manajemen 30 record sintetis penerima air (singly linked list manual).
- Validasi status record (`VALID`, `DATA_INCOMPLETE`, `INVALID`).
- Konversi skor indikator (BENEFIT, COST, URGENCY, kasus `max == min`, ordinal level 0–4).
- Agregasi M1, M2, dan skor akhir S; ranking menurun hanya record `VALID`.
- Sorting manual (Selection Sort), Searching manual (Linear Search), Stack LIFO manual, Call Stack melalui pemanggilan fungsi bertingkat.
- Menu console dan demonstrasi bukti keenam materi.
- Demo web statis dan dokumentasi.

**Tidak termasuk (non-fitur):**
- Data nyata pribadi/warga/pasien/pelanggan.
- Klaim kualitas air laboratorium, standar air minum, diagnosis kesehatan, atau rekomendasi resmi.
- Database/server/hosting berbayar, API berbayar, autentikasi login produksi.
- Komputasi jaringan/optimasi rute nyata atau sensor IoT nyata.
- Penggunaan `std::sort`, `std::find`, `std::list`, `std::stack` sebagai pengganti implementasi manual.

## 5. Definisi indikator, bobot, formula, dan catatan (disalin dari spesifikasi K04)

**Modul:** M1-Pemantauan dan M2-Distribusi
**Formula skor akhir:** `S = 0.50M1 + 0.50M2`

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| M1 | Volume air tersedia | 40% | liter/hari | BENEFIT | Volume lebih tinggi mendapat skor lebih tinggi; interpretasikan bersama kebutuhan |
| M1 | Indeks kualitas air simulasi | 35% | skor 0–100 | BENEFIT | Indeks sintetis digunakan langsung; bukan hasil uji laboratorium/standar air minum |
| M1 | Kontinuitas pasokan | 25% | jam/hari | BENEFIT | Jam lebih tinggi mendapat skor lebih tinggi |
| M2 | Kebutuhan air penerima | 45% | liter/hari | URGENCY | Kebutuhan belum terpenuhi lebih besar mendapat skor lebih tinggi |
| M2 | Defisit kebutuhan | 30% | liter/hari | URGENCY | max(0,kebutuhan-volume tersedia); defisit lebih besar mendapat skor lebih tinggi |
| M2 | Jarak distribusi | 25% | km | COST | Jarak lebih pendek mendapat skor lebih tinggi |

- Jumlah bobot M1 = 40 + 35 + 25 = **100%**.
- Jumlah bobot M2 = 45 + 30 + 25 = **100%**.
- **Catatan domain khusus:** Indeks kualitas air sepenuhnya sintetis dan bukan parameter kesehatan, hasil laboratorium, atau standar air minum. Sistem hanya simulasi alokasi/distribusi.

**Agregasi:** untuk setiap modul, `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Jumlah bobot indikator per modul harus tepat 100%. Formula akhir kelompok diterapkan setelah modul valid.

**Aturan konversi skor numerik:**
- BENEFIT: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- URGENCY: perlakukan seperti BENEFIT untuk tingkat urgensi (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, tetapkan skor 50 untuk seluruh record indikator tersebut dan jelaskan.
- Ordinal urgency level 0–4: 0, 25, 50, 75, 100. Ordinal cost level 0–4: 100, 75, 50, 25, 0.
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama. Jangan bandingkan skor lintas kelompok seolah-olah skala mentahnya identik.
- Kategori gunakan rubrik eksplisit per kelompok. Kategori yang belum didefinisikan harus dilaporkan sebagai asumsi yang disetujui sebelum simulasi, bukan diberi angka diam-diam.

**Presisi:** simpan presisi internal; tampilkan skor 2 desimal. Jangan membulatkan skor indikator sebelum agregasi.

## 6. Kebutuhan fungsional

| Kode | Kebutuhan |
|---|---|
| FR-01 | Program membuat/memuat tepat 30 record sintetis fiktif; default seed 42; seed sama + algoritma sama menghasilkan dataset identik. |
| FR-02 | Program menyimpan 30 record dalam singly linked list manual (alokasi node manual, tanpa `std::list`). |
| FR-03 | Program memvalidasi tiap record menjadi `VALID`, `DATA_INCOMPLETE`, atau `INVALID` sebelum perhitungan. |
| FR-04 | Program menghitung skor indikator 0–100 dengan normalisasi min–maks di antara 30 record dataset yang sama; menangani `max == min` dengan skor 50. |
| FR-05 | Program menghitung `M1`, `M2`, dan `S = 0.50M1 + 0.50M2` hanya untuk record `VALID`. |
| FR-06 | Program menampilkan ranking menurun berdasarkan `S` hanya dari record `VALID`; record `DATA_INCOMPLETE`/`INVALID` dilaporkan terpisah dan tidak diranking. |
| FR-07 | Program menyediakan Sorting manual (Selection Sort) atas record/rekap tanpa `std::sort`. |
| FR-08 | Program menyediakan Searching manual (Linear Search) berdasarkan kode/nama record tanpa `std::find`. |
| FR-09 | Program menyediakan Stack LIFO manual (push/pop/peek) tanpa `std::stack`, misalnya untuk riwayat aksi/undo navigasi. |
| FR-10 | Program mendemonstrasikan Call Stack melalui pemanggilan fungsi bertingkat (mis. `hitungSkorAkhir → hitungModul → hitungIndikator → normalisasi`) dan mencatat jejaknya. |
| FR-11 | Program menyediakan menu console untuk membuat/menampilkan data, validasi, hitung skor, ranking, cari, urutkan, uji stack, dan lihat jejak call stack. |
| FR-12 | Bukti keenam materi tersimpan/terdemonstrasi (source + keluaran uji) dan dicatat aktual `PASS`/`FAIL`/`NOT RUN`. |

## 7. Kebutuhan nonfungsional

| Kode | Kebutuhan |
|---|---|
| NFR-01 | Bahasa utama **C++17**, compiler `g++`, hanya standard library. Python bukan implementasi/generator/validator utama. |
| NFR-02 | Tidak memakai `std::sort`, `std::find`, `std::list`, `std::stack` untuk menggantikan algoritma manual. |
| NFR-03 | Modular, kecil, dapat dikompilasi dan dijalankan di GitHub Codespaces. |
| NFR-04 | Deterministik: default seed 42; dataset reproducible. |
| NFR-05 | Presisi internal dipertahankan; tampilan skor 2 desimal; pembulatan hanya saat tampil. |
| NFR-06 | Kejujuran status: jangan mengklaim `PASS` tanpa eksekusi nyata; gunakan `PASS`/`FAIL`/`NOT RUN`. |
| NFR-07 | Tidak ada token, password, API key, secret, atau data pribadi di repository. |
| NFR-08 | Hanya Big Pickle (gratis) dan layanan gratis; FULL STOP bila limit/biaya/izin bermasalah. |
| NFR-09 | Dokumentasi Markdown lengkap: `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md`, dokumentasi teknis, bukti uji, `TEST_PARITY.md` (tahap lanjut). |

## 8. Input–Proses–Output

**Input:**
- Perintah menu pengguna.
- Dataset sintetis 30 record (dibangkitkan dengan seed, atau dimuat dari file bila tahap lanjut mengaktifkan file handling).
- Field record: kode, nama/wilayah fiktif, volume air tersedia (liter/hari), indeks kualitas air simulasi (0–100), kontinuitas pasokan (jam/hari), kebutuhan air penerima (liter/hari), jarak distribusi (km). Defisit kebutuhan diturunkan = `max(0, kebutuhan - volume)`.

**Proses:**
1. Bangkitkan/muat 30 record sintetis ke linked list manual.
2. Validasi tiap record → status `VALID` / `DATA_INCOMPLETE` / `INVALID`.
3. Untuk record `VALID`, hitung `min`/`max` tiap indikator pada dataset 30 record.
4. Konversi skor indikator sesuai arah (BENEFIT/URGENCY/COST) dan aturan `max == min` → 50.
5. Agregasi `M1` dan `M2` dari skor indikator berbobot, lalu `S = 0.50M1 + 0.50M2`.
6. Sorting manual (Selection Sort) dan/atau Searching manual (Linear Search) sesuai permintaan.
7. Stack LIFO manual untuk riwayat aksi; Call Stack untuk jejak pemanggilan fungsi bertingkat.
8. Tampilkan hasil dengan skor 2 desimal; ranking hanya record `VALID`.

**Output:**
- Daftar 30 record beserta statusnya.
- Skor indikator, `M1`, `M2`, `S` untuk record `VALID`.
- Ranking menurun record `VALID`.
- Hasil pencarian, hasil pengurutan, status stack, dan jejak call stack.
- Laporan jumlah record per status serta alasan `DATA_INCOMPLETE`/`INVALID`.

## 9. Status data dan asumsi rentang validasi

**Definisi status record:**
- `VALID`: semua field wajib ada, bertipe numerik benar, berada dalam rentang valid, dan konsisten. Hanya status ini yang boleh dihitung skor dan diranking.
- `DATA_INCOMPLETE`: ada field wajib yang kosong/tidak diketahui/`null`. Bukan skor 0 dan tidak dihitung/diranking.
- `INVALID`: ada field di luar rentang, tidak numerik/rusak, atau inkonsisten (mis. negatif). Tidak dihitung/diranking.

**Asumsi rentang valid (terbuka — belum ada workbook data dictionary; wajib dikonfirmasi sebelum simulasi):**

| Field | Satuan | Arah | Asumsi rentang valid |
|---|---|---|---|
| volume_air_tersedia | liter/hari | BENEFIT | 0 ≤ x ≤ 1.000.000 |
| indeks_kualitas_air_simulasi | skor 0–100 | BENEFIT | 0 ≤ x ≤ 100 (eksplisit dari spesifikasi) |
| kontinuitas_pasokan | jam/hari | BENEFIT | 0 ≤ x ≤ 24 |
| kebutuhan_air_penerima | liter/hari | URGENCY | 0 ≤ x ≤ 1.000.000 |
| defisit_kebutuhan | liter/hari | URGENCY | turunan `max(0, kebutuhan - volume)`; ≥ 0 |
| jarak_distribusi | km | COST | 0 ≤ x ≤ 1.000 |

Catatan:
- Kategori ordinal belum didefinisikan oleh data dictionary yang tersedia. Bila tahap berikutnya memakai level ordinal 0–4, pemetaan level dan persetujuannya harus dicatat eksplisit sebelum simulasi; tidak boleh memberi angka diam-diam.
- Nilai di luar rentang dianggap `INVALID`; nilai kosong/tidak diketahui dianggap `DATA_INCOMPLETE`.

## 10. Pemetaan enam materi RPS ke fungsi aplikasi

| Materi RPS | Implementasi manual wajib | Fungsi/peran nyata di aplikasi |
|---|---|---|
| Sorting manual | Selection Sort (tanpa `std::sort`) | `selectionSortRekap()` / `urutkanRecord()` mengurutkan record/rekap berdasarkan skor akhir `S` menurun atau field pilihan untuk ranking dan tampilan. |
| Searching manual | Linear Search (tanpa `std::find`) | `cariRecord()` menelusuri linked list/array record satu per satu berdasarkan kode atau nama fiktif. |
| Pointer | Pointer & dereference/parameter pointer | Traversal dan modifikasi node linked list (`Node* current`, `Node* next`), akses field record via pointer, serta fungsi yang menerima pointer record/node. |
| Linked List manual | Singly linked list dengan node alokasi manual (tanpa `std::list`) | `tambahNode()`, `hapusNode()`, `telusuriList()`, `editNode()` menyimpan dan mengelola 30 record. |
| Stack LIFO manual | Stack berbasis array/pointer manual (tanpa `std::stack`) | `stackPush()`, `stackPop()`, `stackPeek()` untuk riwayat aksi menu (mis. undo/redo navigasi atau riwayat pencarian). |
| Call Stack | Pemanggilan fungsi bertingkat dengan jejak/log | Rantai `hitungSkorAkhir() → hitungSkorModul() → hitungSkorIndikator() → normalisasiMinMax()` beserta `catatCallStack()` untuk membuktikan alur call stack. |

## 11. Risiko

| Risiko | Dampak | Mitigasi |
|---|---|---|
| Workbook data dictionary tidak tersedia | Rentang valid/rubrik belum pasti | Tandai asumsi terbuka di Bagian 9; konfirmasi sebelum simulasi; jangan mengubah bobot/formula. |
| Pembulatan dini | Skor agregat menyimpang | Simpan presisi internal; bulatkan hanya saat tampil 2 desimal. |
| Mencampur record invalid/incomplete ke ranking | Ranking salah | Filter status; ranking hanya `VALID`; laporkan status lain terpisah. |
| Akses Big Pickle/kuota gratis terbatas | Pekerjaan terhenti | FULL STOP, simpan progres, catat di `PROGRESS.md`, jangan ganti model/bayar. |
| Publikasi tanpa izin | Pelanggaran kebijakan | Jangan push/publikasikan tanpa persetujuan eksplisit; catat `PUBLISH_BLOCKED`. |
| Kebocoran secret/data pribadi | Pelanggaran keamanan | Data sintetis; dilarang menaruh token/secret; periksa sebelum commit. |
| Ketergantungan fungsi standar terlarang | Tidak memenuhi materi | Audit source agar tidak memakai `std::sort`/`std::find`/`std::list`/`std::stack`. |

## 12. Batasan

- C++17 (`g++`, standard library) sebagai implementasi utama.
- Tepat 30 record sintetis fiktif; default seed 42; reproducible.
- Formula berbobot, satuan, arah, dan agregasi tidak boleh diubah.
- Data kosong/tidak diketahui = `DATA_INCOMPLETE`, bukan 0; di luar rentang = `INVALID`.
- Normalisasi min–maks hanya dalam satu dataset 30 record dan satu skenario.
- Hanya Big Pickle gratis + layanan/kuota gratis.
- Tidak ada biaya, kartu kredit, upgrade, atau API key berbayar.
- Tidak ada secret/data pribadi di repository.
- Tidak commit/push tanpa persetujuan eksplisit.

## 13. Acceptance criteria tahap 01

- [x] `PROJECT_SPEC.md` memuat masalah, tujuan, aktor, ruang lingkup, fitur inti, non-fitur, kebutuhan fungsional/nonfungsional, input-proses-output, status data, risiko, batasan, acceptance criteria.
- [x] Definisi indikator, satuan, bobot, arah, formula, catatan khusus disalin tanpa mengubah bobot (M1 40/35/25, M2 45/30/25, `S = 0.50M1 + 0.50M2`).
- [x] Tabel pemetaan keenam materi RPS ke fungsi aplikasi nyata tersedia.
- [x] Status `VALID`, `DATA_INCOMPLETE`, `INVALID` terdefinisi; hanya `VALID` dihitung/diranking.
- [x] `AGENTS.md` dan `PROGRESS.md` (12 tahap) tersedia.
- [x] Tidak ada coding fitur pada tahap ini.
- [ ] Dokumen sumber pembagian kelompok + workbook data dictionary dikonfirmasi (tidak ditemukan di workspace; asumsi rentang valid ditandai terbuka).
