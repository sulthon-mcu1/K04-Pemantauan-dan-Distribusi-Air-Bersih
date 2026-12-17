# Data Dictionary — Dataset Sintetis K04

> Semua record sepenuhnya fiktif dan dihasilkan secara prosedural untuk simulasi UAS.
> Tidak ada data mahasiswa/warga/pasien/pelanggan nyata. Indeks kualitas air adalah skor sintetis,
> bukan hasil laboratorium atau standar air minum.

## 1. Provenance dan reproduksi

| Atribut | Nilai |
|---|---|
| Berkas data | `data/dataset_synthetic.csv` |
| Generator | `tools/generate_data.cpp` (C++17, standard library; tanpa Python) |
| Jumlah record | tepat 30 data + 1 baris header |
| Random seed default | `42` (argumen opsional: `./generate_data <seed>`) |
| Penanda origin | kolom `data_origin` = `SYNTHETIC` pada setiap baris |
| Penanda seed | kolom `seed` = `42` pada setiap baris (mengikuti seed aktif) |
| Status record utama | 30 record `VALID` (tidak ada missing/invalid yang disamarkan sebagai nol) |
| Kompilasi | `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data` |
| Eksekusi | `./generate_data` (dari root repository; direktori `data/` harus ada) |

Seed + algoritma yang sama menghasilkan CSV identik. Bukti hash dan pengujian dicatat di
`docs/stage03_test_log.txt`. Mengubah seed mengubah nilai numerik tetapi tetap memenuhi format dan rentang.

## 2. Definisi kolom

| Kolom | Arti | Tipe | Satuan | Rentang valid (asumsi terbuka) | Sumber |
|---|---|---|---|---|---|
| `kode` | ID record fiktif unik (`K04-001` s.d. `K04-030`) | string | — | unik, tidak kosong | generator |
| `wilayah_fiktif` | Nama wilayah fiktif (`Wilayah Fiktif 001` dst.) | string | — | tidak kosong, fiktif | generator |
| `skenario_fiktif` | Label skenario deskriptif (`Perkotaan Fiktif`, `Pinggiran Fiktif`, `Perdesaan Fiktif`) | string | — | salah satu dari 3 label | generator |
| `volume_air_tersedia_liter_per_hari` | Volume air tersedia | numerik | liter/hari | 0 ≤ x ≤ 1.000.000 | generator (BENEFIT M1) |
| `indeks_kualitas_air_simulasi` | Indeks kualitas air sintetis | numerik | skor 0–100 | 0 ≤ x ≤ 100 | generator (BENEFIT M1) |
| `kontinuitas_pasokan_jam_per_hari` | Durasi pasokan per hari | numerik | jam/hari | 0 ≤ x ≤ 24 | generator (BENEFIT M1) |
| `kebutuhan_air_penerima_liter_per_hari` | Kebutuhan air penerima | numerik | liter/hari | 0 ≤ x ≤ 1.000.000 | generator (URGENCY M2) |
| `defisit_kebutuhan_liter_per_hari` | Kebutuhan belum terpenuhi: `max(0, kebutuhan - volume)` | numerik | liter/hari | ≥ 0 (turunan) | turunan dari dua kolom sebelumnya |
| `jarak_distribusi_km` | Jarak distribusi | numerik | km | 0 ≤ x ≤ 1.000 | generator (COST M2) |
| `status` | Status validasi record | enum | — | `VALID` (semua 30 record utama) | validasi generator |
| `data_origin` | Penanda data sintetis | string | — | `SYNTHETIC` | metadata |
| `seed` | Seed PRNG yang dipakai | integer | — | `42` untuk dataset utama | metadata |

Catatan: rentang valid di atas adalah asumsi terbuka dari `PROJECT_SPEC.md` Bagian 9 karena workbook
data dictionary kelompok tidak tersedia di workspace. Rentang dan rubrik wajib dikonfirmasi sebelum
simulasi/resmi. Nilai `0.00` pada volume/kebutuhan/kontinuitas/kualitas adalah **nilai batas sah**,
bukan data kosong; data kosong/tidak diketahui direpresentasikan terpisah sebagai `DATA_INCOMPLETE`
pada pengujian fixture.

## 3. Distribusi dan hubungan yang dibangun

Model generatif adalah simulasi skenario probabilistik, bukan klaim kausalitas empiris:

- **Skenario**: penugasan berputar deterministik berdasarkan indeks agar ketiga kategori terwakili
  (`Perkotaan Fiktif` 12 record, `Pinggiran Fiktif` 9, `Perdesaan Fiktif` 9; dua record kembar
  di-set ke Perkotaan Fiktif). Kategori hanya deskriptif dan **tidak** memiliki skor/rubrik angka;
  rubrik kategori belum didefinisikan dan tidak diberi angka diam-diam.
- **Faktor laten layanan** (`layanan`): rata-rata berbeda per skenario (0,72 / 0,52 / 0,32) + noise
  uniform. Mempengaruhi secara probabilistik:
  - `volume_air_tersedia` naik bersama `layanan` (+ noise);
  - `kontinuitas_pasokan` naik bersama `layanan` (+ noise);
  - `indeks_kualitas_air_simulasi` naik bersama `layanan` dan `kontinuitas_pasokan` (+ noise);
  - `jarak_distribusi` cenderung lebih panjang saat `layanan` rendah (+ noise).
- **Faktor laten permintaan** (`permintaan`): rata-rata per skenario (0,68 / 0,50 / 0,35) + noise;
  `kebutuhan_air_penerima` naik bersama `permintaan` (+ noise).
- **Noise**: kombinasi tiga bilangan uniform yang diskalakan (mendekati sebaran simetris), sehingga
  hubungan bersifat probabilistik dan tidak deterministik sempurna.
- **Pembulatan**: nilai mentah kolom dibulatkan 2 desimal saat penyimpanan; `defisit_kebutuhan`
  dihitung dari nilai 2 desimal tersebut agar konsisten dengan CSV.
- **Clipping**: semua nilai di-clamp ke rentang valid; tidak ada nilai negatif atau pembagian nol.

Statistik aktual dataset seed 42 (setelah override edge case):

| Kolom numerik | Minimum | Maksimum |
|---|---:|---:|
| volume_air_tersedia | 0,00 | 166.061,10 |
| indeks_kualitas_air_simulasi | 0,00 | 100,00 |
| kontinuitas_pasokan | 0,00 | 24,00 |
| kebutuhan_air_penerima | 0,00 | 135.066,72 |
| defisit_kebutuhan | 0,00 | 85.235,02 |
| jarak_distribusi | 0,00 | 1.000,00 |

## 4. Variasi edge case bawaan (tetap VALID)

| Kode | Edge case | Tujuan pengujian |
|---|---|---|
| `K04-001` | `volume_air_tersedia = 0,00` | Batas minimum volume; defisit = kebutuhan penuh. |
| `K04-002` | `kontinuitas_pasokan = 24,00` | Batas maksimum kontinuitas. |
| `K04-003` | `indeks_kualitas_air_simulasi = 100,00` | Batas maksimum indeks kualitas. |
| `K04-026` | `kebutuhan_air_penerima = 0,00` | Batas minimum kebutuhan; defisit 0. |
| `K04-027` | `kontinuitas = 0,00`, `jarak_distribusi = 1.000,00` | Batas minimum kontinuitas dan maksimum jarak (COST). |
| `K04-028` | `indeks_kualitas_air_simulasi = 0,00` | Batas minimum indeks kualitas. |
| `K04-029`, `K04-030` | Nilai numerik identik: volume 65.000,00; kualitas 72,50; kontinuitas 18,00; kebutuhan 82.000,00; defisit 17.000,00; jarak 0,00 | Uji skor akhir dan `M1` seri; tie-break deterministik akhir berdasarkan `kode` menaik; jarak 0 = batas minimum COST. |

Record kembar sengaja dibuat agar pengujian tie-break dapat direproduksi; keduanya tetap memiliki
`kode` unik dan `wilayah_fiktif` berbeda.

## 5. Kategori, asumsi, dan keterbatasan

- **Kategori**: `skenario_fiktif` hanya label deskriptif untuk variasi dan hubungan antarvariabel.
  Tidak ada pemetaan kategori ke angka. Bila kelak diperlukan rubrik kategori/ordinal, pemetaannya
  harus disetujui dan dicatat eksplisit sebelum simulasi (ordinal urgency 0–4: 0,25,50,75,100;
  ordinal cost 0–4: 100,75,50,25,0).
- **Tanpa data nyata**: seluruh nama, wilayah, angka, dan hubungan adalah sintetis/fiktif.
- **Bukan bukti empiris**: korelasi yang dibangun hanya skenario simulasi; bukan hubungan sebab-akibat
  nyata, bukan hasil laboratorium, bukan standar air minum, dan bukan rekomendasi kebijakan/klinis.
- **Rentang valid**: masih asumsi terbuka sampai workbook data dictionary tersedia.
- **Presisi**: CSV menyimpan 2 desimal untuk tampilan/pertukaran; aplikasi penilai tetap menyimpan
  presisi internal dan tidak membulatkan skor indikator sebelum agregasi.
- **Defisit untuk M2**: modul distribusi menghitung ulang `max(0, kebutuhan - volume)` dari variabel
  sumber; kolom `defisit_kebutuhan_liter_per_hari` di CSV adalah turunan 2 desimal untuk pertukaran
  dan bukan sumber agregasi M2.
- **Record non-valid**: dataset utama berisi 30 record `VALID`. Fixture `DATA_INCOMPLETE`/`INVALID`
  untuk pengujian dibuat terpisah pada tahap pengujian, tidak dicampur atau disamarkan sebagai 0.
