# Audit Final K04 — Dokumentasi, Demo, dan Publikasi

Tanggal: 2026-12-17

## 1. Audit secret dan data sensitif

Perintah ringkas yang dijalankan dari root repository:

```bash
PATTERN='(gh[pousr]_[A-Za-z0-9]{20,}|github_pat_[A-Za-z0-9_]{20,}|AKIA[0-9A-Z]{16}|-----BEGIN [A-Z ]*PRIVATE KEY-----|(api[_-]?key|password|passwd|secret|token)[[:space:]]*[:=][[:space:]]*["'"'"'][^"'"'"']{8,})'
grep -RIlE "$PATTERN" --exclude-dir=.git . | wc -l
grep -RInE "$PATTERN" --exclude-dir=.git . | wc -l
```

Hasil aktual: `SECRET_MATCH_FILES=0`, `SECRET_MATCH_LINES=0`. Tidak ada token, password, API key, atau private key yang terdeteksi. `gh auth status` menampilkan token dalam bentuk tersembunyi; nilai tersebut tidak disalin ke file, log, atau dokumentasi.

Dataset memakai `K04-001` sampai `K04-030`, `Wilayah Fiktif ...`, tiga skenario fiktif, `data_origin=SYNTHETIC`, dan seed 42. Tidak ada identitas mahasiswa/warga/pasien/pelanggan nyata.

## 2. Audit full-online/free-tier

- Implementasi utama: C++17, `g++`, standard library.
- Demo: HTML/CSS/JavaScript statis tanpa framework, CDN, bundler, backend, atau API.
- Tidak ada `package.json`, `requirements.txt`, `Pipfile`, `pyproject.toml`, `composer.json`, file lock, atau `.env`.
- Tidak ada `fetch`, `XMLHttpRequest`, `localStorage`, `sessionStorage`, database, atau layanan pihak ketiga pada `web/`.
- Tidak ada biaya tambahan yang dikonfigurasi. Jika kuota Codespaces/GitHub Pages gratis habis atau diminta billing/upgrade, prosedur adalah FULL STOP.

## 3. Gerbang autentikasi dan publikasi

| Pemeriksaan | Hasil aktual |
|---|---|
| `git remote -v` | `origin` ke `https://github.com/sulthon-mcu1/K04-Pemantauan-dan-Distribusi-Air-Bersih` |
| `gh auth status` | Login GitHub CLI berhasil pada akun `omenzz1101-eng`; token hanya ditampilkan masked oleh CLI. |
| Persetujuan eksplisit publikasi | Belum diberikan dalam percakapan ini. |
| `git commit` / `git push` | Tidak dijalankan. |
| Visibility repository | Tidak diubah. |
| GitHub Pages | Tidak diaktifkan/diverifikasi. |
| URL tanpa login | Tidak tersedia; `WEB_DEMO_URL.txt` berisi `DEPLOY_BLOCKED / NOT VERIFIED`. |

Status: **PUBLISH_BLOCKED** dan **DEPLOY_BLOCKED**. Publikasi hanya boleh dilanjutkan setelah persetujuan eksplisit:

> Saya menyetujui repository kelompok ini dipublikasikan secara public dan demo diterbitkan melalui GitHub Pages. Saya sudah memeriksa bahwa tidak ada data pribadi, token, password, API key, atau secret.

Sebelum push, ulangi audit secret dan periksa kembali remote serta kewenangan akun, karena remote menunjukkan repository `sulthon-mcu1` sementara akun CLI aktif adalah `omenzz1101-eng`.

## 4. Kesiapan artefak lokal

- `README.md`: tujuan, fitur, kebutuhan, build/run, struktur, dataset, troubleshooting, batasan.
- `docs/technical_report.md`: masalah, kebutuhan, IPO/flowchart, struktur data, formula, generator, enam RPS, implementasi, test, validasi, keterbatasan.
- `docs/demo_guide.md`: panduan 8–12 menit dengan build, CRUD, skor, ranking, search, sorting, pointer/linked list, stack, call stack, save/load, dan demo web.
- `docs/rps_mapping.md`: pemetaan enam materi ke file/fungsi/bukti.
- `web/` dan salinan `docs/`: `index.html`, `style.css`, `app.js`.
- `TEST_PARITY.md`: 5 vektor C++17 vs web beserta hasil aktual.
- `docs/stage12_test_log.txt`: bukti build/test/audit aktual.
- `WEB_DEMO_URL.txt`: status jujur tanpa URL palsu.

## 5. Kesimpulan audit

Artefak lokal dan pengujian teknis siap. Publikasi dan URL demo belum bisa dinyatakan berhasil karena gerbang persetujuan/verifikasi belum terpenuhi. Tidak ada tindakan berbayar, perubahan visibility, push, atau aktifasi Pages yang dilakukan.
