# Metode Perhitungan M1 — Pemantauan

## 1. Ruang lingkup

Modul M1 menghitung skor pemantauan dari tiga indikator:

| Indikator | Field | Satuan | Arah | Bobot |
|---|---|---|---|---:|
| Volume air tersedia | `volume` | liter/hari | BENEFIT | 40% |
| Indeks kualitas air simulasi | `kualitas` | skor 0–100 | BENEFIT | 35% |
| Kontinuitas pasokan | `kontinuitas` | jam/hari | BENEFIT | 25% |

Total bobot M1 = `0.40 + 0.35 + 0.25 = 1.00` (100%). Bobot, satuan, dan arah tidak diubah dari spesifikasi K04. Indeks kualitas adalah nilai sintetis simulasi, bukan hasil laboratorium, standar air minum, atau rekomendasi kesehatan.

## 2. Normalisasi

Untuk satu indikator dengan nilai `x`, batas bawah `min`, dan batas atas `max`:

- BENEFIT dan URGENCY: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- Jika `max == min` (dalam toleransi `1e-12`), `score = 50` untuk semua record pada grup tersebut.

Skor indikator disimpan sebagai `double` tanpa pembulatan. Tampilan console memakai dua desimal melalui `std::fixed << std::setprecision(2)`.

Batas `min`/`max` dihitung hanya dari record berstatus `VALID`. Record `DATA_INCOMPLETE` dan `INVALID` tidak ikut menentukan batas dan tidak diberi skor M1. Jika tidak ada record `VALID`, fungsi mengembalikan `false` beserta pesan kesalahan; skor tidak diisi dengan nol.

## 3. Grup normalisasi

Sesuai aturan "satu dataset dan satu skenario yang sama", normalisasi dilakukan per label `skenario_fiktif`, bukan lintas skenario:

1. `Perkotaan Fiktif`
2. `Pinggiran Fiktif`
3. `Perdesaan Fiktif`

Mapping ini eksplisit. Label kosong menjadi `DATA_INCOMPLETE`; label di luar tiga nilai tersebut menjadi `INVALID` dengan alasan `skenario tidak dikenal`. Dengan demikian skor untuk nilai mentah yang sama dapat berbeda antarskenario, dan perbandingan tidak dilakukan seolah-olah skala mentahnya identik.

Jika sebuah grup hanya memiliki satu record `VALID`, maka `max == min` untuk ketiga indikator dan seluruh skor indikator pada grup tersebut menjadi 50.

## 4. Agregasi

```text
M1 = 0.40 * skorVolume + 0.35 * skorKualitas + 0.25 * skorKontinuitas
```

Fungsi terpisah untuk tiap konversi: `scoreVolume`, `scoreKualitas`, `scoreKontinuitas`. Fungsi bersama `normalizeMinMax` menangani BENEFIT/COST/URGENCY dan kasus `max==min`; URGENCY dan COST akan dipakai kembali oleh M2.

Bukti lokasi kode:

- `src/scoring.cpp:11` — `normalizeMinMax`.
- `src/m1.cpp:23` — `scoreVolume`.
- `src/m1.cpp:27` — `scoreKualitas`.
- `src/m1.cpp:31` — `scoreKontinuitas`.
- `src/m1.cpp:35` — `aggregateM1`.
- `src/m1.cpp:41` — `computeM1BoundsBySkenario`.
- `src/m1.cpp:92` — `calculateM1`.
- `src/validation.cpp:15` — `isValidSkenario`.
- `src/ranking_flow.cpp:5` — `calculateM1Traced` dalam rantai Call Stack runtime.

## 5. Contoh perhitungan

Contoh memakai `K04-022` dari dataset seed 42 pada grup `Perkotaan Fiktif`. Batas grup dari record `VALID`:

- Volume: `min = 0,00`, `max = 166.061,10` liter/hari.
- Kualitas: `min = 0,00`, `max = 84,13`.
- Kontinuitas: `min = 14,24`, `max = 20,28` jam/hari.

Nilai `K04-022`: volume `135.934,93`, kualitas `82,10`, kontinuitas `20,28`.

```text
skorVolume      = 100 * (135934.93 - 0) / (166061.10 - 0) = 81.858...
skorKualitas    = 100 * (82.10 - 0) / (84.13 - 0)         = 97.585...
skorKontinuitas = 100 * (20.28 - 14.24) / (20.28 - 14.24) = 100

M1 = 0.40 * 81.858... + 0.35 * 97.585... + 0.25 * 100
   = 91.898...
   ≈ 91.90 (tampilan dua desimal)
```

Angka internal tidak dibulatkan sebelum agregasi; pembulatan hanya terjadi saat ditampilkan.

## 6. Pengujian

`tests/test_m1.cpp` menguji:

- total bobot 100% dan koefisien 0,40/0,35/0,25;
- nilai minimum, tengah, dan maksimum untuk BENEFIT; arah COST dan URGENCY;
- `max == min` pada ketiga indikator dan kedua arah tambahan;
- contoh hitung manual `0.40*80 + 0.35*60 + 0.25*40 = 63`;
- batas kategori: tiga label dikenal, label hampir sama/tak dikenal ditolak, label kosong `DATA_INCOMPLETE`;
- data kosong dan kumpulan tanpa record `VALID`;
- satu record per skenario;
- dua skenario dengan nilai mentah sama tetapi skor berbeda;
- pengecualian record `INVALID` dari batas normalisasi;
- integrasi 30 record CSV, tiga grup skenario, rentang skor 0–100, konsistensi agregasi, dan presisi internal.

Log aktual tersimpan di `docs/stage06_test_log.txt`.

## 7. Asumsi dan keterbatasan

- Workbook data dictionary asli tidak tersedia; rentang numerik yang dipakai berasal dari spesifikasi dan asumsi terbuka yang sudah dicatat.
- `skenario_fiktif` diperlakukan sebagai grup normalisasi karena aturan mensyaratkan perbandingan dalam satu skenario; maknanya tetap deskriptif, bukan kategori medis/agronomi.
- Pada akhir tahap 06, M2 dan skor akhir `S = 0.50M1 + 0.50M2` masih belum dihitung; keduanya diimplementasikan pada tahap 07 dan dijelaskan di `docs/m2_method.md`.
- Formula dan rubrik adalah simulasi UAS, bukan standar resmi atau bukti empiris.
