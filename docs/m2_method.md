# Metode Perhitungan M2 — Distribusi dan Skor Akhir

## 1. Ruang lingkup

Modul M2 menghitung skor distribusi dari tiga indikator dan akhirnya menggabungkan M1 dengan M2:

| Indikator | Field | Satuan | Arah | Bobot |
|---|---|---|---|---:|
| Kebutuhan air penerima | `kebutuhan` | liter/hari | URGENCY | 45% |
| Defisit kebutuhan | turunan dari `kebutuhan` dan `volume` | liter/hari | URGENCY | 30% |
| Jarak distribusi | `jarak` | km | COST | 25% |

Total bobot M2 = `0.45 + 0.30 + 0.25 = 1.00` (100%). Skor akhir memakai `S = 0.50 * M1 + 0.50 * M2`. Bobot, satuan, dan arah tidak diubah dari spesifikasi K04. Semua nilai adalah simulasi UAS, bukan kebijakan resmi, standar keselamatan, hasil laboratorium, atau rekomendasi klinis/agronomi.

## 2. Turunan defisit dan normalisasi

Defisit dihitung dari variabel sumber yang tepat, bukan dari field turunan yang sudah dibulatkan untuk tampilan:

```text
defisit = max(0, kebutuhan_air_penerima - volume_air_tersedia)
```

Fungsi `computeDefisit` mengembalikan `NaN` bila `kebutuhan` atau `volume` kosong/`NaN`, sehingga tidak pernah mengganti data hilang dengan nol. Jika volume melebihi kebutuhan, defisit dibatasi `0`.

Untuk satu indikator dengan nilai `x`, batas bawah `min`, dan batas atas `max`:

- URGENCY (kebutuhan, defisit): `score = 100 * (x - min) / (max - min)`.
- COST (jarak): `score = 100 * (max - x) / (max - min)`.
- Jika `max == min` (dalam toleransi `1e-12`), `score = 50` untuk seluruh record pada grup tersebut.

Skor indikator disimpan sebagai `double` tanpa pembulatan. Tampilan console memakai dua desimal melalui `std::fixed << std::setprecision(2)`; pembulatan tidak dilakukan sebelum agregasi M2 maupun agregasi `S`.

Perhitungan ditolak bila indikator wajib kosong, tidak finite, di luar rentang valid, atau status record bukan `VALID`. Skenario kosong tetap `DATA_INCOMPLETE`, skenario tak dikenal tetap `INVALID`. Record non-valid tidak diberi skor M2/S dan tidak ikut menentukan batas normalisasi.

## 3. Grup normalisasi

Sesuai aturan "satu dataset dan satu skenario yang sama", batas min/maks M2 dihitung per label `skenario_fiktif`, memakai record `VALID` dari dataset 30 record yang sama:

1. `Perkotaan Fiktif`
2. `Pinggiran Fiktif`
3. `Perdesaan Fiktif`

Label di luar tiga nilai tersebut ditolak oleh `isValidSkenario`. Nilai mentah yang sama dapat memperoleh skor berbeda pada skenario berbeda. Jika sebuah grup hanya memiliki satu record `VALID`, semua indikator M2 pada grup itu menjadi 50, sehingga M2 juga 50.

## 4. Agregasi M2 dan skor akhir

```text
M2 = 0.45 * skorKebutuhan + 0.30 * skorDefisit + 0.25 * skorJarak
S  = 0.50 * M1 + 0.50 * M2
```

`S` hanya dihitung setelah `M1` dan `M2` keduanya sah. `calculateM2` mengecek bahwa `M1` finite dan berada pada rentang `0..100`; dalam alur aplikasi, `calculateM1Traced` dipanggil lebih dulu oleh `buildRanking`.

Fungsi konversi dibuat terpisah untuk tiap indikator, dan pemetaan ordinal juga tersedia secara eksplisit:

- `scoreUrgencyLevel(level)`: level `0..4` → `0, 25, 50, 75, 100`.
- `scoreCostLevel(level)`: level `0..4` → `100, 75, 50, 25, 0`.
- Level di luar `0..4` menghasilkan `NaN` dan mengembalikan `false`, bukan angka default.

Pemetaan ordinal **tidak dipakai pada dataset utama** karena tidak ada field kategori ordinal dan rubrik kategori belum disetujui eksplisit. Fungsi tersebut diuji sebagai sarana simulasi bila rubrik tersedia; kategori yang dipakai sekarang adalah grup `skenario_fiktif`.

Bukti lokasi kode:

- `src/scoring.cpp:11` — `normalizeMinMax`.
- `src/m2.cpp:56` — `computeDefisit`.
- `src/m2.cpp:63` — `scoreKebutuhan`.
- `src/m2.cpp:67` — `scoreDefisit`.
- `src/m2.cpp:71` — `scoreJarak`.
- `src/m2.cpp:75` — `aggregateM2`.
- `src/m2.cpp:81` — `aggregateFinalScore`.
- `src/m2.cpp:85` — `scoreUrgencyLevel`.
- `src/m2.cpp:98` — `scoreCostLevel`.
- `src/m2.cpp:111` — `computeM2BoundsBySkenario`.
- `src/m2.cpp:162` — `calculateM2`.
- `src/ranking_flow.cpp:13` — `calculateM2Traced` dalam rantai Call Stack runtime.

## 5. Contoh perhitungan

Contoh memakai `K04-015` dari dataset seed 42 pada grup `Perdesaan Fiktif`. Batas grup dari record `VALID`:

- Kebutuhan: `min = 31.280,33`, `max = 71.103,25` liter/hari.
- Defisit turunan: `min = 0,00`, `max = 38.407,07` liter/hari.
- Jarak: `min = 299,63`, `max = 1.000,00` km.

Nilai `K04-015`: volume `29.082,28`, kebutuhan `67.489,35`, jarak `570,87` km. Turunan defisit:

```text
defisit = max(0, 67489.35 - 29082.28) = 38407.07
```

Skor indikator:

```text
skorKebutuhan = 100 * (67489.35 - 31280.33) / (71103.25 - 31280.33) = 90.925...
skorDefisit   = 100 * (38407.07 - 0) / (38407.07 - 0)                 = 100
skorJarak     = 100 * (1000.00 - 570.87) / (1000.00 - 299.63)         = 61.271...
```

Agregasi:

```text
M2 = 0.45 * 90.925... + 0.30 * 100 + 0.25 * 61.271... = 86.234...
M1 = 14.278...
S  = 0.50 * 14.278... + 0.50 * 86.234... = 50.256...
```

Tampilan console: `skorKebutuhan=90.93 | skorDefisit=100.00 | skorJarak=61.27 | M2=86.23 | S=50.26`.

## 6. Pengujian

`tests/test_m2.cpp` menguji:

- total bobot 100% dan koefisien 0,45/0,30/0,25 serta bobot akhir 0,50/0,50;
- defisit dari variabel sumber, batas nol, dan `NaN` untuk data kosong;
- minimum, tengah, maksimum, dan `max==min` untuk URGENCY serta COST;
- contoh hitung manual `0.45*80 + 0.30*60 + 0.25*40 = 64` dan `S = 0.50*70 + 0.50*64 = 67`;
- pemetaan ordinal urgency/cost `0..4`, level tak dikenal, dan status gagal;
- data kosong, kumpulan tanpa `VALID`, indikator kosong, jarak di luar rentang, skenario tak dikenal, dan `M1` belum valid;
- satu record per skenario, dua skenario dengan nilai mentah sama tetapi skor berbeda, filter record `INVALID`;
- integrasi 30 record CSV, tiga grup skenario, rentang skor 0–100, konsistensi agregasi, presisi internal, dan kembar `K04-029`/`K04-030`.

Log aktual tersimpan di `docs/stage07_test_log.txt`.

## 7. Asumsi dan keterbatasan

- Workbook data dictionary asli tidak tersedia; rentang numerik `K04` tetap asumsi terbuka yang sudah dicatat di `docs/data_dictionary.md`.
- Defisit dihitung ulang dari `kebutuhan` dan `volume` yang sah; nilai `defisit` pada CSV adalah turunan 2 desimal untuk pertukaran data dan bukan sumber perhitungan M2.
- `skenario_fiktif` dipakai sebagai grup normalisasi; maknanya tetap deskriptif, bukan kategori medis/agronomi.
- Rubrik ordinal belum disetujui dan tidak dipakai pada dataset; pemetaan `0..4` hanya tersedia sebagai fungsi teruji.
- Menu ranking final berdasarkan `S` masih menjadi pekerjaan tahap 08; tahap ini hanya memastikan `S` tersedia pada record `VALID` dan ditampilkan dua desimal.
- Formula dan rubrik adalah simulasi UAS, bukan standar resmi atau bukti empiris.
