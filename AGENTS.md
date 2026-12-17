# AGENTS.md — Aturan Kerja OpenCode K04

## Model dan biaya
- Gunakan **hanya Big Pickle melalui OpenCode**. Jangan memakai, menawarkan, mengonfigurasi, atau beralih ke provider/model lain, termasuk fallback/auto-switch.
- Hanya selama Big Pickle gratis dan tersedia; hanya layanan/kuota gratis (Codespaces/Pages free).
- **FULL STOP** bila Big Pickle mencapai limit/rate limit, tidak tersedia, meminta upgrade/pembayaran/API key berbayar, atau akses gratis tidak pasti; atau kuota gratis habis/berisiko biaya.
- Saat FULL STOP: jangan retry berulang, jangan ganti model, jangan membuat akun/layanan baru, jangan aktifkan billing/kartu kredit. Simpan progres lokal, catat tahap terakhir dan alasan di `PROGRESS.md`, laporkan ke pengguna.
- Jangan pernah menaruh token, password, API key, secret, atau kredensial di source, konfigurasi, README, commit, atau repository.

## Standar teknis
- Bahasa implementasi utama **C++17** dengan compiler `g++` dan standard library. Jangan memakai Python sebagai implementasi/generator/validator utama.
- **Tepat 30 record sintetis fiktif**, default seed `42`; seed + algoritma sama harus reproducible. Tidak ada data/identitas nyata.
- Enam materi wajib terintegrasi nyata: Sorting manual (mis. Selection Sort), Searching manual (mis. Linear Search), Pointer, Linked List manual, Stack LIFO manual, Call Stack via pemanggilan fungsi bertingkat.
- Dilarang memakai `std::sort`, `std::find`, `std::list`, `std::stack` untuk menggantikan implementasi manual.
- Simpan presisi internal; tampilkan skor 2 desimal; jangan membulatkan skor indikator sebelum agregasi.
- Data kosong/tidak diketahui = `DATA_INCOMPLETE` (bukan 0); di luar rentang = `INVALID`. Hanya `VALID` yang dihitung dan diranking.
- Jangan mengubah bobot/satuan/arah/formula dari spesifikasi K04: M1 40/35/25%, M2 45/30/25%, `S = 0.50M1 + 0.50M2`.
- Normalisasi min–maks hanya di antara 30 record dalam satu dataset dan satu skenario; `max == min` → skor 50.
- Formula/rubrik adalah simulasi UAS; jangan klaim standar resmi, lab, atau rekomendasi klinis/agronomi.

## Alur kerja
- Kerjakan **satu tahap per prompt**; baca file proyek sebelum mengubah; jangan menimpa pekerjaan yang ada tanpa memeriksa.
- Jangan lanjut ke prompt berikutnya sebelum melaporkan hasil dan bukti pengujian tahap berjalan.
- Perbarui `PROGRESS.md` setelah tiap tahap berdasarkan bukti aktual.
- Jangan mengklaim build/test berhasil tanpa eksekusi nyata; catat `PASS`, `FAIL`, atau `NOT RUN`.
- Jangan membuat ulang file yang sudah ada tanpa alasan; ubah hanya file yang diperlukan.

## Publikasi dan Git
- Jangan `git commit`, `git push`, mengubah visibility, atau mengaktifkan GitHub Pages tanpa **persetujuan eksplisit** pengguna/kelompok.
- Sebelum publikasi: periksa tidak ada secret/data pribadi.
- Jika publikasi gagal/terblokir, catat `PUBLISH_BLOCKED`/`DEPLOY_BLOCKED`/`NOT VERIFIED`; jangan mengarang URL.
- `WEB_DEMO_URL.txt` hanya boleh menyatakan URL aktif jika sudah diuji tanpa login.
- Demo web statis adalah antarmuka uji; C++17 tetap implementasi utama.
