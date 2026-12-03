# Carousel Threads "Isi game" (1080x1350) untuk posting promosi no. 1 (Docs/posting_threads_5_hari.md).
# Sumber foto: Build\Promo\Era\raw (Tools\rekam_era.ps1) + frame video promo di Saved\Capture (Tools\rekam_promo.ps1 -Id 2/3/7).
# Hasil: Build\Promo\Fitur\01_sampul.png ... 08_ajakan.png
import os
from PIL import Image, ImageDraw
from make_era_posts import disp, body, framed, text_w, pill, W, H, YELLOW, BLUE, BROWN, CREAM, RED, TEAL, LOGO

ROOT = os.path.join(os.path.dirname(__file__), "..")
RAW = os.path.join(ROOT, "Build", "Promo", "Era", "raw")
CAP = os.path.join(ROOT, "Saved", "Capture")
OUT = os.path.join(ROOT, "Build", "Promo", "Fitur")
PAGE_URL = "kahgamedev.github.io/penguji-juragan-rental"
TOTAL = 8


def photo(path, w, h, focus=(0.5, 0.5)):
    im = Image.open(path).convert("RGB")
    s = max(w / im.width, h / im.height)
    im = im.resize((round(im.width * s), round(im.height * s)), Image.LANCZOS)
    x = round((im.width - w) * focus[0]); y = round((im.height - h) * focus[1])
    return im.crop((x, y, x + w, y + h))


def raw(n): return os.path.join(RAW, n)
def cap(n): return os.path.join(CAP, n)


def page(n, bg=YELLOW):
    im = Image.new("RGB", (W, H), bg)
    d = ImageDraw.Draw(im)
    t = "%d/%d" % (n, TOTAL)
    d.text((W - 70 - text_w(d, t, disp(40)), 52), t, font=disp(40), fill=BROWN if bg == YELLOW else CREAM)
    return im, d


def wrap(d, t, f, maxw):
    lines, cur = [], ""
    for wd in t.split():
        s = (cur + " " + wd).strip()
        if text_w(d, s, f) > maxw and cur: lines.append(cur); cur = wd
        else: cur = s
    return lines + [cur]


def feature(n, emoji_tag, title, sub, main, side=None, focus=(0.5, 0.5), side_focus=(0.5, 0.5)):
    im, d = page(n)
    pill(d, 70, 48, emoji_tag, disp(40), BLUE, CREAM, pad=24)
    y = 140
    for ln in wrap(d, title, disp(86), W - 140):
        d.text((70, y), ln, font=disp(86), fill=BROWN); y += 92
    y += 14
    if side:
        framed(im, photo(main, 940, 470, focus), 70, y)
        framed(im, photo(side, 940, 300, side_focus), 70, y + 500)
        y += 830
    else:
        framed(im, photo(main, 940, 700, focus), 70, y)
        y += 730
    f = body(36)
    lines = wrap(d, sub, f, W - 200)
    bh = len(lines) * 46 + 44
    by = max(y + 10, H - 70 - bh)
    d.rounded_rectangle((70, by, W - 70, by + bh), radius=24, fill=CREAM, outline=BROWN, width=5)
    for i, ln in enumerate(lines):
        d.text((100, by + 20 + i * 46), ln, font=f, fill=BROWN)
    im.save(os.path.join(OUT, "%02d_%s.png" % (n, emoji_tag.lower().replace(" ", "_"))))


def cover():
    im, d = page(1, BLUE)
    lg = Image.open(LOGO).convert("RGBA")
    lg = lg.resize((600, round(lg.height * 600 / lg.width)), Image.LANCZOS)
    im.paste(lg, ((W - 600) // 2, 60), lg)
    y = 60 + lg.height + 20
    t = "ISI GAME-NYA"
    d.text(((W - text_w(d, t, disp(110))) / 2, y), t, font=disp(110), fill=CREAM)
    t2 = "simulator juragan rental PS & warnet"
    d.text(((W - text_w(d, t2, body(40))) / 2, y + 122), t2, font=body(40), fill=YELLOW)
    y += 200
    framed(im, photo(raw("era3_Shot_GC_Lantai1.png"), 940, 1350 - y - 190), 70, y)
    d.rounded_rectangle((W - 330, H - 150, W - 70, H - 70), radius=40, fill=YELLOW, outline=BROWN, width=5)
    d.text((W - 300, H - 140), "GESER  >", font=disp(52), fill=BROWN)
    d.text((70, H - 132), "Dibuat developer indie Indonesia", font=body(32), fill=CREAM)
    im.save(os.path.join(OUT, "01_sampul.png"))


def cta(label="LINK DI KOMENTAR", out=None):
    im, d = page(TOTAL, BLUE)
    lg = Image.open(LOGO).convert("RGBA")
    lg = lg.resize((520, round(lg.height * 520 / lg.width)), Image.LANCZOS)
    im.paste(lg, ((W - 520) // 2, 70), lg)
    y = 70 + lg.height + 40
    for ln in ["MAU JADI YANG", "PERTAMA MAIN?"]:
        d.text(((W - text_w(d, ln, disp(100))) / 2, y), ln, font=disp(100), fill=CREAM); y += 108
    y += 20
    for ln in ["Lagi uji coba resmi di Google Play sebelum rilis.", "Gratis, HP Android 8+ (64-bit)."]:
        d.text(((W - text_w(d, ln, body(36, False))) / 2, y), ln, font=body(36, False), fill=CREAM); y += 50
    y += 40
    d.rounded_rectangle((70, y, W - 70, y + 180), radius=30, fill=YELLOW, outline=BROWN, width=6)
    d.text(((W - text_w(d, label, disp(84))) / 2, y + 22), label, font=disp(84), fill=BROWN)
    d.text(((W - text_w(d, PAGE_URL, body(34))) / 2, y + 118), PAGE_URL, font=body(34), fill=BLUE)
    y += 230
    steps = ["1  Gabung grup", "2  Tekan \"Jadi penguji\"", "3  Pasang dari Play Store"]
    for s in steps:
        d.text(((W - text_w(d, s, body(38))) / 2, y), s, font=body(38), fill=CREAM); y += 56
    im.save(out or os.path.join(OUT, "%02d_ajakan.png" % TOTAL))


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    cover()
    feature(2, "ERA 1", "Mulai dari garasi rumah",
            "Modal pas-pasan: 2 TV tabung, 1 PC, MCB 1.300 VA. Semua dikerjakan sendiri.",
            raw("era1_Shot_RentalPS.png"), raw("era1_Fasad_Era1.png"))
    feature(3, "ERA 2", "Naik ke ruko: warnet & mi instan",
            "Tambah PC warnet, jualan mi, rekrut kasir, teknisi & koki.",
            raw("era2_Shot_Ruko_Warnet.png"), raw("era2_Shot_Ruko_PS.png"))
    feature(4, "ERA 3", "Game Center 2 lantai + VIP Lounge",
            "Booth VIP di lantai atas, kulkas minuman, konter pulsa, sampai printer & fotokopi.",
            raw("era3_Shot_GC_VIP.png"), raw("era3_Fasad_Era3.png"))
    feature(5, "LISTRIK", "Jangan sampai MCB jeglek!",
            "Kebanyakan TV & PC nyala, MCB turun. Atur daya, tambah VA, matikan unit kosong.",
            cap("promo2_00158.png"), cap("promo2_00221.png"))
    feature(6, "TURNAMEN", "Turnamen PS tiap akhir pekan",
            "Pendaftar datang, final adu penalti, rental pecah. Hadiah & reputasi buat juragan.",
            cap("promo7_00282.png"), cap("promo7_00040.png"), side_focus=(0.5, 0.0))
    feature(7, "PELANGGAN", "\"Bang, nambah sejam!\"",
            "Pelanggan minta nambah, Emak datang menjemput, yang kalah rage quit, Pak RT protes jam 10 malam.",
            cap("promo3_00037.png"), cap("promo3_00187.png"))
    cta()
    print("ok")
