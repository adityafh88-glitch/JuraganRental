/**
 * Membuat Google Form "Masukan Penguji Juragan Rental" + spreadsheet jawabannya.
 *
 * Cara pakai:
 * 1. Buka https://script.google.com dengan akun Google developer, klik "Proyek baru".
 * 2. Hapus isi Code.gs, tempel seluruh file ini, simpan (Ctrl+S).
 * 3. Pilih fungsi buatFormulir lalu klik "Jalankan". Izinkan akses Google Forms & Sheets.
 * 4. Buka "Log eksekusi": salin LINK UNTUK PENGUJI ke Web/penguji/index.html (LINKS.form).
 */
function buatFormulir() {
  var form = FormApp.create('Masukan Penguji Juragan Rental');
  form.setDescription(
    'Terima kasih sudah ikut uji coba Juragan Rental! 🙏\n' +
    'Isi kapan saja setelah main minimal 15 menit (±3 menit). Boleh diisi lebih dari sekali, ' +
    'misalnya setelah ada update. Semua pertanyaan pribadi bersifat opsional.');
  form.setCollectEmail(false);
  form.setAllowResponseEdits(false);
  form.setProgressBar(true);
  form.setConfirmationMessage(
    'Masukanmu sudah diterima. Jangan uninstall game selama 14 hari ya, terima kasih banyak! 🎮');

  // ---------- Bagian 1: tentang kamu ----------
  form.addTextItem().setTitle('Nama panggilan (opsional)');
  form.addTextItem()
    .setTitle('Nama rentalmu di game (opsional)')
    .setHelpText('Akan dipajang di kredit game sebagai ucapan terima kasih.');
  form.addTextItem()
    .setTitle('Merek/tipe HP dan versi Android')
    .setHelpText('Contoh: Redmi Note 12, Android 13')
    .setRequired(true);
  form.addMultipleChoiceItem()
    .setTitle('Versi game yang kamu mainkan')
    .setHelpText('Lihat di Play Store > Juragan Rental > Tentang game ini.')
    .setChoiceValues(['1.0.5', '1.0.6', '1.0.7', 'Tidak tahu'])
    .showOtherOption(true);
  form.addMultipleChoiceItem()
    .setTitle('Sudah main berapa lama (total)?')
    .setChoiceValues(['Kurang dari 15 menit', '15–60 menit', '1–3 jam', 'Lebih dari 3 jam'])
    .setRequired(true);
  form.addMultipleChoiceItem()
    .setTitle('Sudah sampai mana?')
    .setChoiceValues(['Masih tutorial', 'Garasi', 'Ruko', 'Game Center'])
    .setRequired(true);

  // ---------- Bagian 2: kesan pertama ----------
  form.addPageBreakItem().setTitle('Kesan bermain');
  form.addScaleItem()
    .setTitle('Seberapa seru game ini?')
    .setBounds(1, 10).setLabels('Membosankan', 'Seru banget')
    .setRequired(true);
  form.addParagraphTextItem()
    .setTitle('Ada yang membingungkan di 10 menit pertama?')
    .setHelpText('Misalnya tidak tahu harus ke mana, tombol tidak jelas, tutorial terlalu cepat.');
  form.addGridItem()
    .setTitle('Seberapa nyaman kontrolnya?')
    .setRows(['Joystick (berjalan)', 'Geser layar (melihat)', 'Tombol AKSI', 'Ukuran teks & tombol'])
    .setColumns(['Tidak nyaman', 'Biasa saja', 'Nyaman']);
  form.addParagraphTextItem().setTitle('Bagian paling seru apa?');
  form.addParagraphTextItem().setTitle('Bagian paling membosankan atau menyebalkan apa?');

  // ---------- Bagian 3: performa & bug ----------
  form.addPageBreakItem().setTitle('Performa dan bug');
  form.addMultipleChoiceItem()
    .setTitle('Bagaimana kelancaran game di HP-mu?')
    .setChoiceValues(['Lancar', 'Kadang patah-patah', 'Sering patah-patah', 'Berat sekali'])
    .setRequired(true);
  form.addCheckboxItem()
    .setTitle('Pernah mengalami ini? (boleh pilih lebih dari satu)')
    .setChoiceValues([
      'Game keluar sendiri (crash)',
      'Game macet / tidak merespons',
      'HP terasa panas',
      'Baterai cepat habis',
      'Teks terpotong atau tombol tertutup poni kamera',
      'Progres hilang setelah keluar game',
      'Iklan berhadiah tidak muncul / hadiah tidak masuk',
      'Tidak ada masalah'
    ]);
  form.addParagraphTextItem()
    .setTitle('Ceritakan bug-nya')
    .setHelpText('Sedang apa, apa yang terjadi, bisa diulang atau tidak. ' +
                 'Screenshot/rekaman layar bisa dikirim ke grup chat penguji.');

  // ---------- Bagian 4: ide & penutup ----------
  form.addPageBreakItem().setTitle('Ide dan penutup');
  form.addScaleItem()
    .setTitle('Seberapa mengganggu iklan berhadiahnya?')
    .setBounds(1, 5).setLabels('Tidak mengganggu', 'Sangat mengganggu');
  form.addParagraphTextItem()
    .setTitle('Kejadian lucu/absurd di rental PS atau warnet zaman dulu?')
    .setHelpText('Yang paling seru bisa kami masukkan ke game!');
  form.addParagraphTextItem().setTitle('Ide fitur atau saran lain');
  form.addScaleItem()
    .setTitle('Seberapa mungkin kamu merekomendasikan game ini ke teman?')
    .setBounds(0, 10).setLabels('Tidak mungkin', 'Pasti');

  // Spreadsheet jawaban
  var ss = SpreadsheetApp.create('Jawaban Masukan Penguji Juragan Rental');
  form.setDestination(FormApp.DestinationType.SPREADSHEET, ss.getId());

  // Formulir baru buatan skrip bisa berstatus "belum dipublikasikan".
  try { if (typeof form.setPublished === 'function') form.setPublished(true); } catch (e) {}

  Logger.log('LINK UNTUK PENGUJI : ' + form.getPublishedUrl());
  Logger.log('LINK EDIT (pribadi): ' + form.getEditUrl());
  Logger.log('SPREADSHEET JAWABAN: ' + ss.getUrl());
}
