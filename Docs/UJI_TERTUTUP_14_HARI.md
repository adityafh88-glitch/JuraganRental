# Uji Tertutup 14 Hari — Juragan Rental (mulai v1.0.5, kode versi 13)

Tujuan: lolos syarat Google Play untuk akun developer pribadi baru, yaitu **minimal 12 penguji yang terus ikut (opt-in) selama 14 hari berturut-turut**, lalu **lolos pengajuan akses Produksi**. Banyak developer gagal di tahap kedua karena Google menilai pengujiannya "kurang serius". Jadi yang dikejar bukan hanya angka 12, tapi juga **bukti bahwa penguji benar-benar main dan kamu memperbaiki game dari masukan mereka**.

Cek angka terbaru di Play Console > Dasbor; aturan bisa berubah.

---

## 1. Cek hari ini (sebelum menyebar link)

- [ ] Rilis di jalur **Closed testing** statusnya **Available to testers** (bukan "In review"). Review pertama bisa 1–7 hari.
- [ ] Negara/wilayah di jalur closed testing sudah memuat **Indonesia**.
- [ ] Daftar penguji memakai **Google Group** (misalnya `penguji-juragan-rental@googlegroups.com`), setelan grup: *siapa saja boleh bergabung*, tanpa persetujuan manual. Grup ini dicentang di jalur closed testing.
- [ ] Link **opt-in** (play.google.com/apps/testing/com.juraganrental.game) sudah dicoba dengan akun Google kedua: gabung grup → buka link → "Jadi penguji" → pasang dari Play Store. Catat berapa menit sampai tombol Install muncul (kadang perlu beberapa jam).
- [ ] **Simbol debug native** diunggah ke rilis tersebut (Play Console > App bundle explorer > Downloads/Assets, dari `Build\Android\JuraganRental_Symbols_v1`). Tanpa ini, laporan crash di Android vitals sulit dibaca.
- [ ] **Data safety** sudah menyebut data yang dikumpulkan **AdMob** (ID iklan, info perangkat, diagnostik). Sejak 1.0.3 game memakai iklan berhadiah, jadi jawaban "tidak ada data dikumpulkan" sudah tidak benar.
- [ ] **Iklan asli (AdMob) selama uji:** minta penguji *tidak* mengklik iklan berkali-kali. Klik tidak wajar dari sekelompok kecil orang bisa membuat akun AdMob dibatasi. Lebih aman lagi: daftarkan HP kamu sendiri sebagai *test device* di AdMob.

## 2. Rekrut penguji: targetkan 20–25, bukan 12

Sebagian orang pasti lupa, menghapus game, atau keluar dari grup. Kalau jumlah opt-in turun di bawah 12, **hitungan 14 hari bisa mulai dari nol**. Cadangan 8–13 orang itu asuransinya.

Sumber penguji, urut dari yang paling bisa diandalkan:
1. Keluarga & teman dekat (minta mereka memakai akun Gmail yang memang dipakai di HP Android).
2. Followers Threads / IG (lihat contoh posting di bawah).
3. Komunitas "tukar tester" sesama developer indie (grup FB/Telegram/Discord/Threads). Efektif untuk angka, tapi **wajib balas budi**: kamu juga jadi penguji game mereka dan benar-benar membukanya. Jangan hanya mengandalkan sumber ini, karena masukannya biasanya tipis.

### Contoh posting Threads (gaya yang dipakai developer WNI Life Simulator, disesuaikan)

> Halo semua 🙏 Aku developer indie dari Indonesia, lagi bikin **Juragan Rental** 🎮: game simulator jadi juragan rental PS & warnet, dari garasi sampai Game Center 2 lantai. Pelanggan minta nambah sejam, MCB jeglek pas final, Emak datang jemput anaknya 😂
>
> Sebelum rilis di Play Store, Google mewajibkan uji tertutup **minimal 12 orang selama 14 hari**. Boleh minta tolong jadi penguji? 🙏
>
> Syarat: HP Android 8+ (64-bit) & akun Gmail. Gratis, resmi lewat Play Store (bukan APK luar).
> 1️⃣ Gabung grup penguji: [link Google Group]
> 2️⃣ Klik "Jadi penguji": [link opt-in]
> 3️⃣ Pasang dari Play Store: [link Play Store]
>
> Cukup **jangan di-uninstall selama 14 hari** dan main sesekali. Nama rental kalian akan dipajang di kredit game! Bug atau ide: komen atau DM aku 🙏

Tips dari post referensi:
- Taruh link di **balasan (reply) sendiri**, bukan di posting utama. Threads cenderung menekan posting berisi link.
- Siapkan **halaman cadangan** (misalnya GitHub Pages) berisi tiga link itu, untuk orang yang link-nya susah dibuka.
- Pin posting rekrutmen di profil selama 14 hari.

## 3. Jadwal 14 hari

| Hari | Yang kamu lakukan |
|---|---|
| H-1 | Selesaikan semua cek di bagian 1. Siapkan Google Form masukan + grup WhatsApp/Telegram penguji. |
| 1 | Posting rekrutmen. Sambut tiap penguji di grup WA, kirim cara main singkat (bagian 4 `PANDUAN_UJI_COBA.md`). |
| 2–3 | Cek **jumlah penguji opt-in** di Play Console tiap hari. Belum 20? Posting ulang / japri. |
| 3 | Kirim Google Form ke penguji ("10 menit pertama membingungkan nggak?"). |
| 5–7 | **Rilis update pertama** (1.0.6) berisi perbaikan dari masukan nyata. Tulis catatan rilis yang menyebut masukan itu ("Teks tombol diperbesar sesuai saran penguji"). |
| 7 | Pengingat di grup: "Setengah jalan! Jangan uninstall ya 🙏" + tanya progres (sudah sampai Ruko?). |
| 8–12 | Pantau **Android vitals** (crash & ANR) dan **pre-launch report**. Perbaiki yang paling sering. |
| 10–12 | **Rilis update kedua** (1.0.7). |
| 13 | Pengingat terakhir + ucapan terima kasih. Kumpulkan nama rental untuk kredit. |
| 14+ | Tunggu tombol **Apply for production** aktif di Dasbor, lalu isi kuesioner (bagian 5). |

Kenapa harus ada update selama uji: developer yang lolos hampir selalu menunjukkan *ada perubahan karena masukan penguji*. Satu build tanpa perubahan selama 14 hari sering ditolak dengan alasan pengujian kurang.

Setiap update: naikkan `StoreVersion` (14, 15, …) dan `VersionDisplayName` di `Config/DefaultEngine.ini`, unggah AAB baru ke **jalur closed testing yang sama** (penguji tidak perlu daftar ulang).

## 4. Catatan bukti (isi terus selama 14 hari)

Kuesioner akses Produksi menanyakan hal-hal ini. Lebih mudah kalau dicatat sejak hari pertama, bukan dikarang di akhir.

| Tanggal | Penguji / sumber | Masukan / bug | Tindakan | Versi |
|---|---|---|---|---|
| 25 Nov 2026 | Penguji (screenshot HP) | Papan nama di dinding tampak melenceng dari papannya; tulisan nama panjang keluar dari papan | Tulisan ditempel ke muka papan dan otomatis diperkecil agar muat | 1.0.6 |
| 25 Nov 2026 | Penguji (screenshot HP) | Barang di dinding bertumpuk (papan menu kantin menutupi poster di garasi) | Poster digeser menjauhi papan menu | 1.0.6 |
| 25 Nov 2026 | Penguji (screenshot HP) | Bubble emosi, "pesan mi", dan sisa jam main pucat dan sulit dibaca | Semua label dunia diberi pelat gelap + teks tanpa pengaruh cahaya; "NYALAKAN" dan "MATANG!" kini ikut diterjemahkan | 1.0.6 |
| 25 Nov 2026 | Penguji (screenshot HP) | Tulisan di menu awal terpotong (ringkasan simpanan di tombol Lanjutkan) dan ada baris teknis | Ringkasan pindah ke baris kecil yang bisa turun baris; baris teknis disembunyikan saat simpanan ada | 1.0.6 |
| 1 Des 2026 | Penguji (WA, Hari 50 di Game Center) | HP > Info di Era 3 masih menampilkan "Target Gerbang 2", penguji bingung gerbang mana lagi | Target di Info kini sesuai era: Era 3 menampilkan target akhir Juragan Sejati (Rp 10 juta + reputasi 85) atau "Juragan Sejati tercapai" | 1.0.8 |
| 1 Des 2026 | Penguji | Era 1–3 tamat dalam 3 hari, setelah itu tidak ada tujuan lagi | Konten setelah tamat: gedung dijual, saingan Bang Joni, preman/THR, tantangan mingguan + 8 kaset, era Arena Esports (tim, liga 3 tingkat, sponsor), 5 ending baru. Riset dari game lokal populer di Threads (Docs/IDE_LANJUTAN.md) | 1.0.8 |
| 26 Nov 2026 | Penguji (screenshot HP) | Menu Pengaturan/Jeda "offside": kartu lebih tinggi dari layar saat Ukuran tampilan Besar, tombol Kembali terpotong | Tinggi area gulir menyesuaikan tinggi layar, tombol Kembali dipindah ke luar area gulir (diuji layar 20:9, skala 2.1) | 1.0.7 |
| 26 Nov 2026 | Penguji (chat) | Bertanya cara menaikkan reputasi | Dijawab di grup (kepuasan pelanggan, misi, acara warga); dicatat sebagai bahan petunjuk dalam game | - |
| 26 Nov 2026 | Play Console (Kualitas teknis) | androidx.fragment 1.2.0 & androidx.activity 1.1.0 usang | Dipaksa ke fragment 1.8.5 & activity 1.9.3 | 1.0.7 |
| 25 Nov 2026 | Developer + penguji | Gameplay terlalu terang/silau, dinding garasi & ruko hampir putih | Exposure diturunkan per ruangan (garasi/ruko -1,5 EV), pendar bloom dikurangi, pilihan Kecerahan 5 tingkat di Pengaturan | 1.0.6 |

Juga simpan: jumlah penguji opt-in per hari, jumlah jawaban Google Form, screenshot obrolan masukan.

### Jumlah penguji per hari (Dasbor → "X penguji saat ini ikut serta")

| Tanggal | Penguji ikut serta | Pengguna aktif (Statistik) | Jawaban Form | Catatan |
|---|---|---|---|---|
| 25 Nov 2026 | 4 | - | - | Rilis 1.0.6 lolos review, link mulai disebar (Threads, grup, penguji Alpha lama) |
| 26 Nov 2026 | 12 | - | - | Syarat 12 penguji terpenuhi; Dasbor: "12 penguji telah diikutsertakan selama 1 hari". Hari ke-14 ≈ 9 Des 2026 |
| 27 Nov 2026 | - | - | - | Rilis 1.0.7 (15) diterbitkan ke Pengujian tertutup – Alpha (dikirim 26 Nov 21.53, disetujui 22.48, terbit 27 Nov 12.10) |

## 5. Kuesioner akses Produksi (siapkan jawabannya)

Pertanyaannya kira-kira:
1. **Bagaimana kamu merekrut penguji?** → teman/keluarga, followers Threads/IG, komunitas developer indie; berapa orang dari masing-masing.
2. **Seberapa mudah merekrut 12 penguji?**
3. **Seberapa banyak penguji memakai aplikasimu?** → jawab jujur dengan angka dari Play Console & Form.
4. **Masukan apa yang kamu terima dan bagaimana mengumpulkannya?** → Google Form, grup WA, masukan pribadi di Play Store. Sebut contoh konkret.
5. **Siapa target pemain?** → pemain Indonesia 13+ yang suka game simulasi santai & nostalgia rental PS/warnet.
6. **Apa yang membuat game ini berbeda / bernilai?**
7. **Perubahan apa yang kamu buat berdasarkan pengujian?** → daftar dari catatan bukti (bagian 4).
8. **Bagaimana kamu memutuskan game siap rilis?**

Jawab dalam **bahasa Inggris**, spesifik, pakai angka. Jawaban pendek dan umum ("testers liked the game") adalah penyebab penolakan paling umum. Kalau ditolak, Google biasanya meminta **uji tertutup 14 hari lagi**; perbaiki keterlibatan penguji, lalu ajukan ulang.

## 6. Kesalahan yang sering bikin hitungan 14 hari gagal

- Penguji gabung grup tapi **tidak menekan "Jadi penguji"** di link opt-in → tidak terhitung.
- Penguji memakai akun Gmail yang **berbeda** dari akun Play Store di HP-nya.
- Memindahkan penguji ke jalur lain atau mengubah daftar penguji di tengah jalan.
- Hanya 12 penguji pas-pasan, lalu satu orang keluar.
- Tidak ada update dan tidak ada masukan tercatat selama 14 hari.
