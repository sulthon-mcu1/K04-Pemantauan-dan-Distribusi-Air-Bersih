# Laporan Validasi Data, Statistik, dan Sensitivitas (K04)

Tanggal: 2026-12-17  
Dataset: `data/dataset_synthetic.csv` (fiktif, seed 42)  
Validator: `tools/validate_data.cpp` (C++17, standard library) — dikompilasi dan dijalankan; log ringkas: `docs/stage11_test_log.txt`.

## 1. Hasil validasi struktur & kualitas data (aktual)

| Pemeriksaan | Hasil |
|---|---|
| Header sesuai kontrak | YES (12 kolom) |
| Jumlah record data | 30 (PASS) |
| ID unik | 30 unik, duplikat 0 (PASS) |
| Tipe numerik parseable | 0 error (PASS) |
| Rentang nilai (volume/kualitas/kontinuitas/kebutuhan/jarak) | 0 pelanggaran (PASS) |
| Skenario valid (kategori) | 0 tidak dikenal (PASS) |
| Status (`VALID`/`DATA_INCOMPLETE`/`INVALID`) | semua `VALID` (PASS) |
| `data_origin=SYNTHETIC` | 30/30 (PASS) |
| Seed tercatat | 42 (PASS) |
| Konsistensi turunan defisit (`max(0,kebutuhan-volume)`, dibulatkan 2 desimal di CSV) | 0 mismatch (PASS) |
| Loader C++ (`loadCsvIntoList`) | loaded=30 errors=0 valid=30 incomplete=0 invalid=0 (PASS) |

**Frekuensi skenario:** Perdesaan Fiktif=9, Perkotaan Fiktif=12, Pinggiran Fiktif=9.  
**Frekuensi status:** VALID=30.

## 2. Statistik deskriptif (aktual, 30 record)

| Variabel | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|
| Volume (liter/hari) | 0.00 | 166061.10 | 88908.85 | 82336.26 |
| Kualitas simulasi (0-100) | 0.00 | 100.00 | 61.47 | 62.22 |
| Kontinuitas (jam/hari) | 0.00 | 24.00 | 12.88 | 13.45 |
| Kebutuhan (liter/hari) | 0.00 | 135066.72 | 74187.04 | 78786.60 |
| Defisit (liter/hari) | 0.00 | 85235.02 | 8413.47 | 0.00 |
| Jarak (km) | 0.00 | 1000.00 | 359.93 | 349.04 |

**Outlier (IQR, deskriptif):** kualitas=1, kebutuhan=1, defisit=4, jarak=3, volume=0, kontinuitas=0. Outlier ini adalah karakteristik sebaran data sintetis, bukan kesalahan input otomatis.

## 3. Ringkasan skor (VALID saja, baseline)

| Skor | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|
| skorVolume | 0.00 | 100.00 | 59.53 | 70.23 |
| skorKualitas | 0.00 | 100.00 | 59.36 | 79.28 |
| skorKontinuitas | 0.00 | 100.00 | 44.77 | 43.63 |
| M1 | 13.37 | 91.90 | 55.78 | 59.02 |
| skorKebutuhan | 0.00 | 100.00 | 52.23 | 55.24 |
| skorDefisit | 0.00 | 100.00 | 14.11 | 0.00 |
| skorJarak | 0.00 | 100.00 | 48.80 | 49.01 |
| M2 | 0.00 | 86.23 | 39.93 | 39.45 |
| S final | 13.04 | 67.40 | 47.86 | 49.39 |

**Ranking baseline (S desc, top 5):** 1) K04-023 67.40 (M1 79.56, M2 55.24), 2) K04-014 65.81, 3) K04-022 63.04, 4) K04-004 59.03, 5) K04-020 57.69.  
**Bottom 3:** K04-009 31.27, K04-024 17.37, K04-026 13.04.

## 4. Pemeriksaan normalisasi / max==min / pembagian nol

- Normalisasi dilakukan per skenario (Perdesaan/Perkotaan/Pinggiran), hanya record VALID (sesuai spesifikasi).
- Batas min/max per indikator per skenario diperiksa; **kasus max==min = 0** pada 6 indikator × 3 skenario.
- Guard pembagian nol ada di `normalizeMinMax`: jika `max==min` mengembalikan skor 50 (diverifikasi oleh jalur kode + pemeriksaan konstanta). PASS.

## 5. Hubungan variabel (deskriptif, data sintetis)

- Pearson(defisit, max(0,kebutuhan-volume)) = **1.000000** (konsisten dengan turunan deterministik).
- Pearson(defisit, kebutuhan) = 0.153828; Pearson(defisit, volume) = -0.618219.
- **Catatan wajib:** ini karakteristik data sintetis yang dibangkitkan, **bukan bukti empiris, bukan kausal, bukan standar operasional**.

## 6. Sensitivitas bobot (WHAT-IF terpisah; baseline TIDAK diubah)

Baseline tetap: M1 (40/35/25), M2 (45/30/25), Final `S=0.50*M1+0.50*M2`.

| Skenario WHAT-IF | Bobot M1 (vol,kual,kont) | Bobot M2 (keb,def,jar) | Final (M1,M2) | Top 5 | Perubahan rank vs baseline |
|---|---|---|---|---|---|
| WI-A kebutuhan/defisit lebih dominan | 0.40,0.35,0.25 | 0.55,0.30,0.15 | 0.40,0.60 | K04-023, K04-014, K04-011, K04-015, K04-022 | unchanged=5, up=11, down=14, max_abs_move=15 (K04-005) |
| WI-B kualitas/kontinuitas lebih dominan | 0.30,0.45,0.25 | 0.35,0.25,0.40 | 0.60,0.40 | K04-023, K04-022, K04-014, K04-004, K04-003 | unchanged=6, up=12, down=12, max_abs_move=9 (K04-015) |

Interpretasi: ranking sensitif terhadap perubahan bobot (terutama saat bobot M2/kebutuhan-defisit dinaikkan), sehingga bobot baseline harus tetap dinyatakan sebagai asumsi simulasi, bukan klaim kebijakan.

## 7. Keterbatasan

- Data 100% sintetis (seed 42), bukan pengukuran lapangan/lab/standar air minum.
- "Indeks kualitas air simulasi" bukan parameter kesehatan.
- Tidak ada workbook data dictionary di workspace; rentang/kategori selain skenario masih asumsi terbuka yang didokumentasikan.
- Tidak ada verifikasi empiris, fairness nyata, diagnosis, keamanan operasional, atau kepatuhan standar profesional.
- Outlier IQR bersifat deskriptif; tidak dihapus karena dataset adalah fixture sintetis yang sudah ditetapkan.

## 8. Rekomendasi

- Sebelum interpretasi di luar simulasi, cocokkan rentang dan rubrik dengan workbook resmi.
- Pertahankan baseline bobot sebagai default; simpan WHAT-IF sebagai skenario terpisah (sudah dilakukan).
- Tambahkan fixture `DATA_INCOMPLETE/INVALID` terkontrol bila tahap pengujian berikutnya membutuhkan bukti kategori selain VALID.
- Jangan gunakan hasil untuk keputusan klinis/agronomi/kebijakan nyata.
