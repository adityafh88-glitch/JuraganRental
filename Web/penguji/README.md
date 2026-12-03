# Halaman & formulir penguji

| File | Isi |
|---|---|
| `index.html` | Halaman link penguji (satu file, ikon sudah tertanam). Isi link di objek `LINKS` di bagian bawah file. Link yang kosong tampil abu-abu "(segera)". |
| `buat_formulir.gs` | Skrip Google Apps Script yang membuat Google Form masukan + spreadsheet jawabannya. Cara pakai ada di komentar paling atas. |

## Urutan
1. Buat Google Group penguji (groups.google.com), setelan *Siapa yang dapat bergabung: Siapa saja di web*. Centang grup ini di jalur Closed testing Play Console.
2. Jalankan `buat_formulir.gs`, salin LINK UNTUK PENGUJI.
3. Isi `LINKS.group`, `LINKS.form`, dan (opsional) `LINKS.chat` di `index.html`. Link opt-in dan Play Store sudah terisi.
4. Hosting halaman (pilih satu):
   - **GitHub Pages (gratis):** halaman ini sudah online di `kahgamedev.github.io/penguji-juragan-rental` (repo `kahgamedev/penguji-juragan-rental`). Untuk halaman baru: buat repo publik baru di organisasi kahgamedev, unggah `index.html`, lalu Settings > Pages > Deploy from branch `main`. Repo `JuraganRental` jangan dipakai karena privat.
   - **Netlify Drop:** seret folder ini ke app.netlify.com/drop.
   - **Google Sites:** kalau ingin satu tempat dengan kebijakan privasi, salin teksnya ke halaman baru di Sites.
5. Tempel link halaman itu di balasan posting rekrutmen Threads (lihat `Docs/UJI_TERTUTUP_14_HARI.md`).

Setelah formulir jalan, isi kolom "Versi game" di formulir (Edit > pilihan) setiap kali ada update baru.
