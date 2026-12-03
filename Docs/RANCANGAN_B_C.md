# Rancangan paket B (Era 4 Arena Esports) dan C (Cabang + Prestige)

Status 1 Des 2026: paket A (babak lanjutan) sudah dikode di `Source/JuraganRental/JRSaga.cpp`. Dokumen ini rancangan B dan C sebelum dikode. Laju Era 1–3 **tidak diubah** (keputusan pengguna).

Prinsip dari riset Threads (lihat `IDE_LANJUTAN.md`): setiap paket harus membawa **cerita baru, tekanan uang baru, sesuatu untuk dipamerkan, dan alasan kembali tiap minggu**.

---

## B. Era 4: Arena Esports (lintas zaman, ±2014–2020)

> **Status 1 Des 2026, tahap B1 sudah dikode** di `Source/JuraganRental/JRArena.cpp`: zaman HP pintar (pengunjung −2%/hari s.d. −30%), renovasi Arena Esports Rp 40 jt (HUD menampilkan "ARENA ESPORTS"), upgrade PS4 & PC gaming (Rp 300 rb/unit; tarif wajar 5rb/6rb/12rb, kepuasan +6, pengunjung +15%), tim esports maks. 5 pemain (rekrut lewat dialog, latihan harian, semangat, gaji mingguan), liga Sabtu 3 tingkat (Kota → Provinsi → Nasional, 3 menang per tingkat) dengan 3 strategi dan donasi siaran, 3 jenis sponsor 14 hari bersyarat, pemain bintang dibajak, 2 ending (Dari Rental ke Arena, Juara Nasional). Uji: `-jrautotest -jrera3 -jrsagatest -jrarenatest` (log `JR_ARENA`); simulasi mencapai Juara Nasional ±100 hari setelah Arena dibangun.
>
> **B2 tahap 1 (1 Des 2026): visual bentuk dasar sudah ada.** `AJRStation::ApplyGen4` (PS4 pipih + TV datar besar, PC gaming dengan lis RGB + monitor lebar) dan `AJRGameMode::TickArenaSet` (panggung lantai 2 + lis lampu, layar besar "ARENA ESPORTS" + nama rental, 2 meja tanding + 6 kursi gaming, kamera siaran "LIVE", 2 lampu sorot warna, spanduk sponsor, lemari piala & lemari kaset yang isinya mengikuti progres). Cek visual: `run_autotest.ps1 -GameArgs '-jrautotest -jrera3 -jrarena'` → `Saved/AutoTest/JR_Arena_*.png`. Masih dari kubus/silinder, belum model Blender.
>
> **B2 tahap 2 (1 Des 2026): model Blender sudah dipakai.** 13 model di `ArtSource/Props/JR_ArenaProps.blend` (dibuat ulang dengan `Tools/blender_arena_props.py`, ekspor FBX lalu `Tools/import_new_props.py`): SM_PS4, SM_TV_Datar, SM_PC_Gaming, SM_Monitor_Gaming, SM_Kursi_Gaming, SM_Meja_Gaming, SM_Truss_Panggung, SM_Speaker_Panggung, SM_Lampu_Sorot, SM_Kamera_Siaran, SM_Piala, SM_Lemari_Pajang, SM_Kaset_Emas. Panggung & layar masih bentuk dasar di dalam truss.
>
> **Sisa:** tab HP "Tim", uji di HP, build Android. Unit, panggung, dan arena masih memakai model lama (tampilan greybox/sama dengan Game Center). Aset yang perlu dibuat di Blender:
> 1. Konsol PS4 + TV layar datar (pengganti TV tabung saat `bGen4`)
> 2. PC gaming (casing RGB) + monitor lebar
> 3. Kursi gaming (2 warna)
> 4. Panggung arena + layar besar + kamera siaran + lampu sorot (lantai 2)
> 5. Lemari piala (menampilkan jumlah `Trophies`) dan lemari kaset legendaris (`KasetMask`)
> 6. Spanduk sponsor fiktif di panggung
> Lalu: pemasangan model sesuai `bGen4`/`ArenaStep` di `JRStation`/`JRFixtures`, tab HP "Tim" (saat ini info tim di HP > Info), dan uji di HP.

### Cerita pembuka
Setelah gedung milik sendiri (Pemilik Gedung) dan Bang Joni tutup, muncul kabar pagi "HP pintar makin murah, anak-anak main game online di HP". Pengunjung PS turun pelan-pelan (−2%/hari, maksimal −30%) sampai pemain mengambil langkah baru: **renovasi lantai 2 jadi Arena Esports** (HP > Toko, ±Rp 40 juta). Tidak pindah gedung, jadi aset & suasana Game Center tetap.

### Isi baru
| Fitur | Inti mekanik | Kode/aset |
|---|---|---|
| **Unit generasi baru** | PS4 & PC gaming (tarif lebih mahal, daya lebih besar, kepuasan +), upgrade dari unit lama | jenis unit baru di `EJRUnitType` atau level unit 4–5; prop PS4, kursi gaming, meja LED (Blender) |
| **Tim esports binaan** | Rekrut 5 pemain kampung (statistik skill & semangat), latihan di unit kosong, gaji mingguan | data tim di GameMode + tab HP "Tim" |
| **Liga mingguan** | Tiap Sabtu: simulasi pertandingan bracket (skill + latihan + keberuntungan), hadiah & reputasi; juara liga kota → nasional | kejadian pilihan (strategi) + layar hasil |
| **Sponsor** | Kontrak 2 minggu (bayar harian) dengan syarat (mis. "tim minimal semifinal", "tidak ada MCB turun") | daftar kontrak di HP |
| **Siaran langsung** | Panggung + kamera: pertandingan disiarkan, penonton → donasi; drama: koneksi putus, pemain tantrum | prop panggung, layar besar |
| **Tekanan baru** | Pemain bintang dibajak tim kota, gaji naik, komentar netizen di Viralin | kejadian pilihan |
| **Pamer** | Lemari piala liga + kaset/koleksi | prop lemari piala |

### Ending baru
- **Juara Nasional**: tim binaan menjuarai liga nasional.
- **Dari Rental ke Arena**: Arena Esports penuh di final.

### Perkiraan pekerjaan
Kode ±2 minggu, aset Blender ±1 minggu, uji & penyeimbangan ±1 minggu.

---

## C. Cabang (waralaba) + Prestige "Mulai lagi dari Garasi"

### C1. Cabang
- Terbuka setelah Arena Esports (atau Pemilik Gedung bila B belum ada).
- HP > tab **Cabang**: buka rental di 3 kota, masing-masing karakter berbeda:
  - **Jogja (kos mahasiswa)**: ramai malam, tarif murah, sering ngutang.
  - **Bandung (mal)**: sewa mahal, pelanggan royal, saingan banyak.
  - **Surabaya (kampung padat)**: ramai bocil, Emak-emak sering datang.
- Cabang **dijalankan manajer** (rekrut, gaji, kejujuran). Pendapatan harian disimulasikan (tanpa adegan 3D): pengunjung × tarif × kepuasan − biaya, ditambah kejadian acak yang dikirim lewat **WA di HP** ("Bos, MCB cabang Jogja turun, panggil tukang?").
- Pemain bisa **kunjungi cabang** sehari (adegan memakai tata letak ruko/garasi yang sudah ada dengan dekor berbeda) untuk memperbaiki masalah besar.
- Pamer: peta Indonesia di dinding kantor dengan pin cabang.

> **Keputusan 3 Des 2026 (pengguna): Prestige TIDAK dikerjakan** — mulai lagi dari garasi terasa mengulang (looping) dan membosankan. Fokus paket C = **Cabang**.

### C2. Prestige "Mulai lagi dari Garasi" (dibatalkan)
- Terbuka setelah minimal 1 ending besar (Juragan Sejati, Pemilik Gedung, Raja Rental Kampung).
- Pemain memulai permainan baru di garasi dengan **Warisan Juragan** (poin dari ending, kaset, lencana): pilih 2–3 bonus, mis. modal awal +Rp 200 rb, satu karyawan setia ikut, harga barang −10%, MCB 2.200 VA dari awal.
- Setiap putaran memilih **mode tantangan** (opsional, poin warisan lebih besar):
  - **Krismon 1998**: harga barang naik tiap minggu.
  - **Mati Lampu Bergilir**: listrik padam terjadwal.
  - **Tanpa Karyawan**: semua dikerjakan sendiri.
  - **Juragan Hemat**: tanpa iklan berhadiah.
- Progres lintas-putaran disimpan di slot pengaturan (seperti lencana sekarang).

### Perkiraan pekerjaan
Cabang ±3 minggu (simulasi + UI HP + kunjungan), Prestige ±1–2 minggu.

---

## Urutan kerja yang disarankan
1. **Rilis 1.0.8**: perbaikan teks target + paket A (sudah dikode, perlu diuji di PC lalu HP).
2. **Arena Esports (B)**: mulai dari daftar prop Blender + tab HP "Tim", lalu liga & sponsor.
3. **Prestige (C2)** sebelum Cabang, karena lebih kecil dan langsung memperpanjang umur main.
4. **Cabang (C1)**.

Catatan: pastikan B tidak bertabrakan dengan proyek terpisah **Juragan Lintas Zaman** (tema lintas zaman). Bila tema zaman akan dipakai di sana, Era 4 di sini cukup "Arena Esports" tanpa lompatan tahun yang besar.


---

## Status 3 Des 2026

**C. Cabang — sudah dikode** (`Source/JuraganRental/JRBranch.cpp`): tawaran seminggu setelah Arena, buka cabang Jogja (Rp 30 jt) / Bandung (Rp 60 jt) / Surabaya (Rp 40 jt) di HP > Toko, tambah lantai s.d. 3, pilih manajer dari 3 calon (kemampuan terlihat, kejujuran hanya "kesan"), setoran otomatis di laporan tutup toko, masalah (MCB, unit rusak, banjir) via WA dengan pilihan teknisi / datang langsung / manajer, audit kas & manajer ketahuan mengambil uang, minta naik gaji, 2 kejadian khas per kota, ending "Juragan Nusantara". Uji: `-jrautotest -jrera3 -jrsagatest -jrcabangtest` (log `JR_CABANG`). Kunjungan cabang masih berupa pilihan dialog (belum adegan 3D).

**Turnamen esports v2 — sudah dikode** (`JRArena.cpp`): roster 7 (5 main + 2 cadangan), tiap pemain punya game andalan (Bola/Fighting/Balap) dan kelelahan; laga Sabtu: 9 tim lawan bernama (3 per liga), pilih susunan (terkuat / istirahatkan yang lelah / utamakan spesialis) lalu strategi; skor sesuai jenis game tampil di layar besar; tim yang mengalahkan kita jadi **rival** (laga balas dendam: penonton ×1,5, hadiah +Rp 1 jt, reputasi +5); penonton bertiket + tribun berisi penonton di akhir pekan; **Juragan Cup** (turnamen terbuka 8/16 tim tiap 4 minggu: biaya daftar, tiket, hadiah, timmu ikut bagan gugur). Disetel ulang: simulasi juara nasional ±100–220 hari setelah Arena, ada kekalahan & rival. Penonton tribun memakai karakter pelanggan yang duduk (A_Duduk_Bangku, maks. 24). Tab HP "Tim" (muncul setelah Arena): status liga, rival, skor terakhir, latihan intensif / hari santai (sekali sehari), roster dengan kemampuan, game andalan, semangat, kelelahan, gaji, dan tombol lepas pemain.
