# 5 posting Threads/TikTok — rekrut penguji

Video ada di `Build\Promo\UjiTertutup\Video\`: `hariN_threads.mp4` (penutup "LINK DI KOMENTAR") dan `hariN_tiktok.mp4` (penutup "LINK DI BIO"), 1080x1920, 14–17 detik. Dibuat ulang dengan `Tools\rekam_promo.ps1 -Id N` lalu `Tools\make_promo.ps1 -Id N -Penguji [-TikTok]`.
Pola tiap hari: posting utama (tanpa link) + video → langsung balas posting sendiri dengan teks "Balasan link".

**Balasan link (sama tiap hari):**
> Cara ikut (gratis, resmi dari Play Store, HP Android 8+):
> 👉 kahgamedev.github.io/penguji-juragan-rental
> Gabung grup → tekan "Jadi penguji" → pasang. Jangan di-uninstall 14 hari ya 🙏

---

## Hari 1 — Nostalgia (video: post1)
> Dulu dijewer emak gara-gara kelamaan di rental PS 😭
> Sekarang aku bikin game-nya: kamu yang jadi juragan rentalnya.
>
> Juragan Rental 🎮 mulai dari garasi rumah, sampai Game Center 2 lantai.
>
> Lagi cari 20 orang buat uji coba sebelum rilis di Play Store. Mau bantu? Link di komentar 👇
>
> #gamedev #indiegame #gameindonesia

## Hari 2 — "Bang, nambah sejam!" (video: post3)
> Pelanggan rental PS itu ada 3 tipe:
> 1. "Bang, nambah sejam!" (padahal duit pas-pasan)
> 2. Yang dijemput emak di tengah pertandingan
> 3. Yang kalah penalti terus stik melayang 🎮💥
>
> Semuanya ada di game-ku. Kamu tipe yang mana? 😂
>
> Butuh penguji buat Juragan Rental, link di komentar 👇

## Hari 3 — Jeglek (video: post2)
> Final turnamen, skor imbang, menit 89...
> JEGLEK. MCB turun. 💀
>
> Siapa yang pernah ngalamin ini di rental? Di Juragan Rental kamu harus ngatur listrik biar nggak jeglek pas rame.
>
> Masih butuh beberapa penguji lagi sebelum rilis 🙏 link di komentar.

## Hari 4 — Pak RT (video: post8)
> Jam 10 malam, rental masih rame, anak-anak teriak GOOOL...
> lalu Pak RT datang. 😶
>
> Solusinya? Kopi. ☕
>
> Detail kecil kayak gini yang aku masukin ke Juragan Rental. Ada ide kejadian lucu di rental/warnet yang harus masuk game? Komen ya! Mau ikut uji coba? Link di komentar 👇

## Hari 5 — Turnamen + progres (video: post7)
> Update uji coba Juragan Rental: sudah [ISI ANGKA] penguji yang ikut! Makasih banyak 🙏
>
> Berkat masukan penguji, update 1.0.6 sudah keluar: tulisan lebih jelas, tidak silau lagi, ada pilihan Kecerahan.
>
> Kurang [ISI SISA] orang lagi biar target 20 tercapai. Bantu aku ya, link di komentar 👇

---

### Tips
- Posting jam ramai: 12.00–13.00 atau 19.00–21.00 WIB.
- Balas semua komentar dalam 1 jam pertama (algoritma suka posting yang ramai obrolan).
- Hari 5: ganti angka sesuai "penguji saat ini ikut serta" di Dasbor Play Console.
- TikTok: pakai video & teks yang sama, tapi link di **bio** (TikTok tidak bisa klik link di komentar) → tulis "Link di bio 👆" di caption.

---

## Bahan tambahan (26 Nov 2026)

Folder `Build\Promo\Fitur\`:
- `01_sampul.png` … `08_ajakan.png`: carousel "Isi game" (1080x1350) untuk posting promosi no. 1. Dibuat ulang: `python Tools\make_feature_posts.py`.
- `Video\slideshow_{threads,tiktok}.mp4` (22 dtk): carousel jadi video + musik radio.
- `Video\devlog_{threads,tiktok}.mp4` (19 dtk): "masukan penguji: silau" → sebelum/sesudah. Cocok untuk posting "cerita developer".
- `Video\tur_era_{threads,tiktok}.mp4` (15 dtk): garasi → ruko → Game Center → VIP Lounge.
Video slideshow & devlog dibuat ulang: `python Tools\make_feature_video.py` (foto "sebelum" disimpan di D:\Tmp\era_lama).
