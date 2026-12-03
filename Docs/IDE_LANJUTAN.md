# Ide pengembangan lanjutan: supaya tidak "tamat" di Era 3 (1 Des 2026)

**Masalah:** penguji tercepat menamatkan Era 1–3 dalam 3 hari nyata (Hari 50 dalam game, reputasi 100, kas Rp 6,6 juta). Setelah Juragan Sejati, tidak ada tujuan baru. Game simulasi lain mengalami hal serupa: endgame terasa terlalu mudah karena uang menumpuk tanpa tantangan dan tanpa barang untuk dibelanjakan (keluhan pemain Mad Games Tycoon 2, Supermarket Simulator).

Pola yang dipakai game sejenis untuk memperpanjang umur:
1. **Tujuan baru setelah "tamat"** (era/lokasi berikutnya, cabang kedua).
2. **Prestige**: mulai ulang dengan bonus permanen, sehingga jalur yang sama dilalui lebih cepat dan dengan cara berbeda.
3. **Saingan & tantangan berkala** supaya uang tidak sekadar menumpuk.
4. **Sink uang yang menyenangkan** (renovasi, koleksi, kosmetik).
5. **Acara musiman & papan peringkat** agar pemain kembali tiap minggu.

---

## Temuan dari Threads (riset 1 Des 2026, akun pengguna)

**Warung Life Simulator (WLS)** sedang viral di Threads (komunitas "Warung Life Simulator", banyak posting per jam). Polanya:
- **Drama keluarga & warga yang memaksa keputusan uang:** adik "Agus" terus minta transfer, Pak RT minta Rp 1,2 juta, sewa kios naik, kena tabrak mobil → biaya rumah sakit. Pemain kesal tapi justru terus main dan membagikannya ("gondok 3 hari ga buka WLS").
- **Rutinitas religius & hari libur:** warung tutup tiap Jumat, ada tahajud.
- **Koleksi langka:** "ikan dewa / ikan legendaris" dari mini game mancing jadi bahan pamer.
- **Mini game kompetitif "Adu Laris".**
- **Monetisasi:** versi tanpa iklan Rp 29 rb laku keras (developer bilang pemasukan beli jauh menutup iklan yang hilang).
- **Roadmap diumumkan terbuka dengan tanggal** (v1.4 rilis 7–8 Des 2026): *cerita baru setelah kios terbeli* (= konten setelah "tamat"), tabungan, tombol berantem dengan preman, add friend & chat, **liga papan peringkat sesuai level**, baju baru, dialog & mini game lebih banyak. Balasan pemain sangat antusias (1K suka, 400+ balasan).
- **Permintaan pemain di balasan:** zoom out saat jualan, musik latar lebih bervariasi, misi utama cari jodoh / romansa, ormas & "akamsi" minta THR, NPC dewasa lebih banyak.

Lainnya:
- *Travellers Rest*: pemain kembali karena developer aktif update "storyline baru dan tempat baru".
- *Arwah Mart* (indie lokal): 5 ending tergantung keputusan.
- Sentimen pemain: "30 jam belum tamat, ciri game bagus". Game yang tamat 3 hari dianggap kurang isi.

**Arti untuk Juragan Rental:** kita sudah punya bahan yang mirip (Emak, Adik, Pak RT, Bu tetangga, iuran warga, impian umrah). Yang kurang: (1) **cerita setelah Juragan Sejati**, (2) **tekanan uang berulang** sehingga kas tidak menumpuk, (3) **koleksi/pamer**, (4) **papan peringkat & kompetisi**, (5) **roadmap publik** untuk menjaga hype.

## A. Cepat (1 update, ±1 minggu): "Juragan Sejati: Lanjut Main"

> **Status 1 Des 2026: sudah dikode** di `Source/JuraganRental/JRSaga.cpp` (gedung dijual Koh Liong Rp 25 jt / sewa naik 2x setelah 30 hari, saingan Rental Bang Joni, preman uang keamanan, THR tiap 30 hari, Tantangan Juragan mingguan + 8 kaset legendaris, 3 ending baru: Pemilik Gedung, Raja Rental Kampung, Kolektor Kaset). Diuji di PC lewat simulasi 50 hari: `run_autotest.ps1 -GameArgs '-jrautotest -jrera3 -jrsagatest'` (log `JR_SAGA`). Belum: papan peringkat Google Play Games, tabungan, baju/cat, belum dicoba di HP. Rancangan B & C: `RANCANGAN_B_C.md`.
- **Bab cerita setelah Juragan Sejati** (seperti WLS "cerita setelah kios terbeli"): misalnya pemilik gedung mau menjual Game Center → kumpulkan uang beli gedung; atau Adik kuliah di kota dan butuh biaya.
- **Tekanan uang berulang:** "uang keamanan" preman/akamsi dengan pilihan bayar / lawan / lapor Pak RT; THR karyawan & ormas menjelang Lebaran; sewa naik; HP Adik rusak. Ini sekaligus jadi sink uang.
- **Tabungan / celengan Emak** dengan bunga kecil, dan target barang besar (motor, renovasi rumah, nikah).
- **Tantangan mingguan bergilir** setelah Juragan Sejati: "7 hari tanpa MCB jeglek", "Turnamen 16 peserta", "Untung Rp 5 juta seminggu", "Layani 30 pesanan mi sehari". Hadiahnya lencana + kaset koleksi.
- **Saingan di seberang jalan** ("Rental Bang Joni") muncul di Era 3: harga lebih murah, sesekali "mencuri" pelanggan, mengadakan promo. Pemain melawan dengan promo, turnamen, kebersihan. Saingan menjadi alasan reputasi bisa turun lagi.
- **Papan peringkat Google Play Games** (library Play Games sudah ada di build): uang tertinggi, hari tercepat ke Juragan Sejati, juara turnamen terbanyak.
- **Koleksi kaset legendaris** (hadiah misi/acara/loak) dipajang di lemari Game Center.
- **Perbaiki laju**: target Gerbang 2 dan Juragan Sejati dinaikkan sedikit, atau biaya perawatan naik di Era 3, supaya tamat tidak hanya 3 hari.

## B. Menengah (±1 bulan): Era 4 "Arena Esports" (lintas zaman 2010-an)
- Ceritanya: HP pintar dan game online membuat rental PS sepi. Juragan harus berubah: **PS4/PC gaming, arena mabar, streaming, turnamen antarkampung/kota**.
- Mekanik baru: tim esports binaan (rekrut pemain, latihan, ikut liga), sponsor, siaran langsung (penonton = pemasukan).
- Cocok dengan tema nostalgia → modern, juga hook "wow" untuk promosi ("dari rental PS1 sampai arena esports").

## C. Besar (±2–3 bulan): Waralaba & Prestige
- **Cabang**: buka rental kedua di kota lain (Jogja, Bandung, Surabaya) dengan karakter berbeda (kos mahasiswa, kampung, mal). Cabang dijalankan karyawan; pemain mengatur dari HP dan sesekali datang memperbaiki masalah.
- **Prestige "Mulai lagi dari Garasi"**: setelah Juragan Sejati, pemain boleh mulai ulang dengan **Warisan Juragan** (modal awal lebih besar, karyawan setia, satu barang favorit dibawa). Tiap putaran membuka **mode tantangan**: Krismon 1998 (harga naik), Mati Lampu Bergilir, Tanpa Karyawan.
- **Ending tambahan** per putaran (sudah ada sistem ending & lencana, tinggal ditambah).

## Acara musiman (bisa diselipkan kapan saja)
Ramadan (buka puasa bareng, ngabuburit main PS), 17 Agustus (lomba tujuh belasan di rental), Piala Dunia (nobar, rental penuh), libur sekolah (bocil membludak), musim hujan (banjir, MCB rawan).

---

## Ide kecil dari permintaan pemain game sejenis
- Mini game **main PS sendiri** (juragan ikut turnamen) sebagai versi "Adu Laris" kita, hasilnya masuk papan peringkat.
- **Kaset emas / konsol langka** dari barang loak sebagai koleksi pamer (padanan "ikan dewa").
- **Baju juragan & cat dinding** (kosmetik, sink uang).
- **Musik radio lebih banyak.**
- **Kamera zoom out** di HP.
- **Paket tanpa iklan** (IAP sekali bayar, ±Rp 25–30 rb) + bonus kecil.
- Posting **roadmap update dengan tanggal** di Threads (pola WLS).

## Rekomendasi urutan
1. **1.0.8 (sekarang, selama uji):** perbaikan teks target Era 3 + penyesuaian laju (sedikit lebih lama).
2. **Setelah lolos produksi:** paket A (tantangan mingguan + saingan + peringkat), karena cepat dan langsung memberi alasan main lagi.
3. Lalu B (Era 4) sebagai update besar pertama yang bisa dipromosikan.
4. C (cabang + prestige) untuk umur panjang.

Catatan: ide "Era lintas zaman" beririsan dengan proyek terpisah **Juragan Lintas Zaman**. Putuskan dulu apakah Era 4 masuk Juragan Rental atau disimpan untuk game itu.
