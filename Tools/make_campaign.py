# Poster kampanye "Tantangan Era 3" selama uji tertutup (carousel 1080x1350 + story 1080x1920).
# Hasil: Build\Promo\Kampanye\01_hadiah.png, 02_cara_ikut.png, 03_syarat.png, 04_story.png
#   python Tools\make_campaign.py
import os
from PIL import Image, ImageDraw
from make_era_posts import disp, body, framed, text_w, pill, W, H, YELLOW, BLUE, BROWN, CREAM, RED, TEAL, LOGO
from make_feature_posts import photo, wrap

ROOT = os.path.join(os.path.dirname(__file__), "..")
RAW = os.path.join(ROOT, "Build", "Promo", "Era", "raw")
OUT = os.path.join(ROOT, "Build", "Promo", "Kampanye")

# ---- Ubah di sini kalau ada yang berubah ----
HADIAH = "Rp50.000"
KUOTA = 12
BATAS = "uji 14 hari selesai"
HANDLE = "@kahgamedev"
TAGAR = "#TantanganEra3 #JuraganRental"
PAGE_URL = "kahgamedev.github.io/penguji-juragan-rental"
GREEN = (40, 160, 90)


def page(n, total=3, bg=YELLOW, h=H):
    im = Image.new("RGB", (W, h), bg)
    d = ImageDraw.Draw(im)
    if n:
        t = "%d/%d" % (n, total)
        d.text((W - 70 - text_w(d, t, disp(40)), 52), t, font=disp(40), fill=BROWN if bg == YELLOW else CREAM)
    return im, d


def center(d, y, t, f, fill, stroke=0):
    d.text(((W - text_w(d, t, f)) / 2, y), t, font=f, fill=fill, stroke_width=stroke, stroke_fill=BROWN)


def prize_badge(im, d, cx, cy, scale=1.0):
    """Lencana hadiah: 'SALDO E-WALLET' + nominal besar."""
    w, h = int(760 * scale), int(250 * scale)
    x, y = cx - w // 2, cy - h // 2
    d.rounded_rectangle((x + 12, y + 16, x + w + 12, y + h + 16), radius=40, fill=BROWN)
    d.rounded_rectangle((x, y, x + w, y + h), radius=40, fill=GREEN, outline=BROWN, width=7)
    f1, f2 = body(int(36 * scale)), disp(int(128 * scale))
    t1 = "SALDO E-WALLET @"
    d.text((cx - text_w(d, t1, f1) / 2, y + 14 * scale), t1, font=f1, fill=CREAM)
    d.text((cx - text_w(d, HADIAH, f2) / 2, y + 92 * scale), HADIAH, font=f2, fill=YELLOW, stroke_width=int(8 * scale), stroke_fill=BROWN)


def slide_hadiah():
    im, d = page(1, bg=BLUE)
    lg = Image.open(LOGO).convert("RGBA")
    lg = lg.resize((300, round(lg.height * 300 / lg.width)), Image.LANCZOS)
    im.paste(lg, (70, 40), lg)
    pill(d, 70, 40 + lg.height + 16, "KAMPANYE UJI TERTUTUP", body(30), YELLOW, BROWN, pad=22)
    y = 40 + lg.height + 90
    center(d, y, "TANTANGAN", disp(96), CREAM, 8)
    center(d, y + 98, "ERA 3!", disp(140), YELLOW, 10)
    y += 262
    prize_badge(im, d, W // 2, y + 100, 0.8)
    y += 236
    for ln in ["untuk %d penguji TERCEPAT yang sampai" % KUOTA, "Era 3: GAME CENTER + ikut uji 14 hari"]:
        center(d, y, ln, body(42), CREAM); y += 54
    y += 30
    framed(im, photo(os.path.join(RAW, "era3_Shot_GC_VIP.png"), 940, H - y - 150), 70, y)
    center(d, H - 110, "Total hadiah Rp%s  |  sampai %s" % (format(KUOTA * 50000, ",").replace(",", "."), BATAS), body(32), CREAM)
    im.save(os.path.join(OUT, "01_hadiah.png"))


STEPS = [
    ("JADI PENGUJI 14 HARI", "Gabung grup, tekan \"Jadi penguji\", pasang dari Play Store, dan ikut uji 14 hari sampai selesai. Link: " + PAGE_URL),
    ("MAIN SAMPAI ERA 3", "Dari garasi, naik ke ruko, lalu buka GAME CENTER 2 lantai."),
    ("SCREENSHOT BUKTINYA", "Ambil screenshot di dalam Game Center, tulisan GAME CENTER di pojok kiri atas harus terlihat."),
    ("UPLOAD & TAG KAMI", "Posting video/foto keseruanmu + screenshot Era 3 di Threads, TikTok, atau Instagram. Tag %s dan pakai %s." % (HANDLE, TAGAR)),
    ("KIRIM LINK POSTINGANMU", "Kirim link postingan + Gmail penguji lewat DM %s. Pemenang dihitung dari waktu posting." % HANDLE),
]


def slide_cara():
    im, d = page(2)
    d.text((70, 60), "CARA IKUT", font=disp(100), fill=BROWN)
    d.text((72, 172), "5 langkah, gampang!", font=body(38), fill=BLUE)
    y = 250
    for i, (t, s) in enumerate(STEPS):
        d.ellipse((70, y, 70 + 86, y + 86), fill=BLUE, outline=BROWN, width=5)
        n = str(i + 1)
        d.text((70 + 43 - text_w(d, n, disp(58)) / 2, y + 12), n, font=disp(58), fill=CREAM)
        d.text((180, y - 2), t, font=disp(54), fill=BROWN)
        yy = y + 58
        for ln in wrap(d, s, body(31, False), W - 250):
            d.text((182, yy), ln, font=body(31, False), fill=BROWN); yy += 40
        y = max(y + 110, yy + 24)
    d.rounded_rectangle((70, H - 150, W - 70, H - 64), radius=24, fill=BROWN)
    t = "Hadiah %s x %d orang tercepat" % (HADIAH, KUOTA)
    d.text(((W - text_w(d, t, disp(46))) / 2, H - 140), t, font=disp(46), fill=YELLOW)
    im.save(os.path.join(OUT, "02_cara_ikut.png"))


RULES = [
    "Hanya untuk penguji resmi: Gmail terdaftar di grup penguji dan sudah menekan \"Jadi penguji\".",
    "Wajib ikut serta dalam pengujian 14 hari sampai selesai: game tidak di-uninstall dan tidak keluar dari grup/program penguji.",
    "Urutan pemenang = waktu posting yang memenuhi semua syarat. Kuota %d orang, 1 orang 1 hadiah." % KUOTA,
    "Screenshot asli dari game, tanpa edit. Manipulasi atau akun palsu = diskualifikasi.",
    "Postingan bersifat publik dan tidak dihapus sampai pemenang diumumkan.",
    "Berlaku sampai uji 14 hari selesai (tanggalnya diumumkan di Threads & grup penguji) atau sampai kuota penuh.",
    "Pemenang diumumkan setelah masa uji selesai, di Threads & grup penguji, lalu dihubungi lewat DM. Saldo dikirim ke DANA, OVO, GoPay, atau ShopeePay maks. 3 hari kerja.",
    "Kami tidak akan meminta PIN, OTP, atau kata sandi. Waspada penipuan!",
    "Kegiatan ini diadakan KAH Gamedev, tidak disponsori atau terkait dengan Google, Meta, maupun TikTok.",
]


def slide_syarat():
    im, d = page(3, bg=CREAM)
    d.text((70, 60), "SYARAT &", font=disp(96), fill=BROWN)
    d.text((70, 160), "KETENTUAN", font=disp(96), fill=RED)
    y = 290
    f = body(30, False)
    for r in RULES:
        lines = wrap(d, r, f, W - 190)
        d.ellipse((74, y + 12, 92, y + 30), fill=RED)
        for ln in lines:
            d.text((112, y), ln, font=f, fill=BROWN); y += 38
        y += 14
    d.rounded_rectangle((70, H - 160, W - 70, H - 64), radius=24, fill=BLUE, outline=BROWN, width=5)
    t = "Belum jadi penguji? Link di komentar"
    d.text(((W - text_w(d, t, body(38))) / 2, H - 136), t, font=body(38), fill=CREAM)
    im.save(os.path.join(OUT, "03_syarat.png"))


def story():
    SH = 1920
    im, d = page(0, bg=BLUE, h=SH)
    lg = Image.open(LOGO).convert("RGBA")
    lg = lg.resize((460, round(lg.height * 460 / lg.width)), Image.LANCZOS)
    im.paste(lg, ((W - 460) // 2, 200), lg)
    y = 200 + lg.height + 30
    center(d, y, "TANTANGAN", disp(130), CREAM, 8)
    center(d, y + 130, "ERA 3!", disp(190), YELLOW, 10)
    y += 380
    prize_badge(im, d, W // 2, y + 125)
    y += 300
    for ln in ["%d penguji TERCEPAT yang sampai" % KUOTA, "Era 3: GAME CENTER", "+ ikut uji 14 hari sampai selesai"]:
        center(d, y, ln, body(48), CREAM); y += 62
    y += 30
    framed(im, photo(os.path.join(RAW, "era3_Shot_GC_Lantai1.png"), 940, 290), 70, y)
    y += 340
    for ln in ["Upload keseruanmu + screenshot Era 3,", "tag %s  %s" % (HANDLE, TAGAR.split()[0])]:
        center(d, y, ln, body(38), CREAM); y += 52
    center(d, y + 16, "Berlaku sampai %s" % BATAS, body(34, False), YELLOW)
    im.save(os.path.join(OUT, "04_story.png"))


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    slide_hadiah(); slide_cara(); slide_syarat(); story()
    print("ok")
