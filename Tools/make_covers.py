# Sampul (cover) 1080x1920 untuk 8 video promosi + tempel 0,5 dtk sampul di AKHIR video TikTok
# (supaya bisa dipilih sebagai frame sampul di editor TikTok tanpa merusak 3 detik pertama).
# Hasil: Build\Promo\Sampul\NN_nama.png  dan  Build\Promo\Sampul\TikTok\NN_nama_tiktok.mp4
#   python Tools\make_covers.py
import glob, os, subprocess
from PIL import Image, ImageDraw, ImageFilter, ImageEnhance
from make_era_posts import disp, body, text_w, YELLOW, BLUE, BROWN, CREAM, RED, LOGO

ROOT = os.path.join(os.path.dirname(__file__), "..")
CAP = os.path.join(ROOT, "Saved", "Capture")
RAW = os.path.join(ROOT, "Build", "Promo", "Era", "raw")
OLD = r"D:\Tmp\era_lama"
OUT = os.path.join(ROOT, "Build", "Promo", "Sampul")
VID1 = os.path.join(ROOT, "Build", "Promo", "UjiTertutup", "Video")
VID2 = os.path.join(ROOT, "Build", "Promo", "Fitur", "Video")
VW, VH = 1080, 1920
FF = glob.glob(os.path.join(os.environ["LOCALAPPDATA"], r"Microsoft\WinGet\Packages\*FFmpeg*\**\bin\ffmpeg.exe"), recursive=True)[0]

# (nomor, nama, judul baris, warna judul terakhir, foto, video TikTok)
COVERS = [
    (1, "dijewer_emak", ["DULU DIJEWER", "EMAK DI", "RENTAL PS"], YELLOW, os.path.join(CAP, "op_00150.png"), os.path.join(VID1, "hari1_tiktok.mp4")),
    (2, "nambah_sejam", ["\"BANG,", "NAMBAH", "SEJAM!\""], YELLOW, os.path.join(CAP, "promo3_00037.png"), os.path.join(VID1, "hari2_tiktok.mp4")),
    (3, "sebelum_sesudah", ["DIKRITIK", "PENGUJI,", "LANGSUNG FIX"], YELLOW, None, os.path.join(VID2, "devlog_tiktok.mp4")),
    (4, "jeglek", ["FINAL", "TURNAMEN...", "JEGLEK!"], RED, os.path.join(CAP, "promo2_00158.png"), os.path.join(VID1, "hari3_tiktok.mp4")),
    (5, "tur_era", ["DARI GARASI", "KE GAME", "CENTER"], YELLOW, os.path.join(CAP, "promo4_00300.png"), os.path.join(VID2, "tur_era_tiktok.mp4")),
    (6, "pak_rt", ["JAM 10", "MALAM...", "PAK RT DATANG"], YELLOW, os.path.join(CAP, "promo8_00260.png"), os.path.join(VID1, "hari4_tiktok.mp4")),
    (7, "isi_game", ["ISI GAME", "JURAGAN", "RENTAL"], YELLOW, os.path.join(RAW, "era3_Shot_GC_Lantai1.png"), os.path.join(VID2, "slideshow_tiktok.mp4")),
    (8, "turnamen", ["TURNAMEN", "PS AKHIR", "PEKAN!"], YELLOW, os.path.join(CAP, "promo7_00330.png"), os.path.join(VID1, "hari5_tiktok.mp4")),
]


def fit(path, w, h):
    im = Image.open(path).convert("RGB")
    s = max(w / im.width, h / im.height)
    im = im.resize((round(im.width * s), round(im.height * s)), Image.LANCZOS)
    x, y = (im.width - w) // 2, (im.height - h) // 2
    return im.crop((x, y, x + w, y + h))


def framed(canvas, img, x, y, r=28, border=10):
    d = ImageDraw.Draw(canvas)
    w, h = img.size
    d.rounded_rectangle((x - border + 10, y - border + 14, x + w + border + 10, y + h + border + 14), radius=r, fill=(20, 12, 6))
    d.rounded_rectangle((x - border, y - border, x + w + border, y + h + border), radius=r, fill=CREAM)
    m = Image.new("L", img.size, 0)
    ImageDraw.Draw(m).rounded_rectangle((0, 0, w, h), radius=r - 8, fill=255)
    canvas.paste(img, (x, y), m)


def outlined(d, y, t, f, fill):
    d.text(((VW - text_w(d, t, f)) / 2, y), t, font=f, fill=fill, stroke_width=10, stroke_fill=BROWN)


def cover(num, name, lines, last_color, photo):
    src = photo or os.path.join(RAW, "era1_Shot_RentalPS.png")
    bg = fit(src, VW, VH).filter(ImageFilter.GaussianBlur(28))
    im = ImageEnhance.Brightness(bg).enhance(0.45)
    d = ImageDraw.Draw(im)
    # logo (zona aman TikTok: grid profil memotong ke 3:4 di tengah, y 240..1680)
    lg = Image.open(LOGO).convert("RGBA")
    lg = lg.resize((440, round(lg.height * 440 / lg.width)), Image.LANCZOS)
    im.paste(lg, ((VW - 440) // 2, 250), lg)
    y = 250 + lg.height + 30
    size = 118
    while size > 70 and max(text_w(d, t, disp(size)) for t in lines) > VW - 110: size -= 4
    for i, t in enumerate(lines):
        outlined(d, y, t, disp(size), last_color if i == len(lines) - 1 else CREAM)
        y += size + 12
    y += 30
    if photo:
        framed(im, fit(photo, 960, 540), 60, y)
    else:   # sebelum | sesudah
        for i, (p, lab, c) in enumerate([(os.path.join(OLD, "era1_Shot_RentalPS.png"), "SEBELUM", RED),
                                         (os.path.join(RAW, "era1_Shot_RentalPS.png"), "SESUDAH", (40, 160, 90))]):
            x = 60 + i * 495
            framed(im, fit(p, 465, 540), x, y)
            lw = text_w(d, lab, disp(46)) + 40
            d.rounded_rectangle((x + (465 - lw) / 2, y + 470, x + (465 + lw) / 2, y + 530), radius=30, fill=c, outline=BROWN, width=4)
            d.text((x + (465 - lw) / 2 + 20, y + 478), lab, font=disp(46), fill=CREAM)
    p = os.path.join(OUT, "%02d_%s.png" % (num, name))
    im.save(p)
    return p


def append_cover(video, png, out):
    """Video asli + 0,5 dtk sampul (tanpa suara) di akhir."""
    fg = ("[1:v]scale=1080:1920,setsar=1,fps=30,format=yuv420p[c];[0:v]fps=30,format=yuv420p,setsar=1[v0];"
          "[2:a]aformat=sample_rates=48000:channel_layouts=stereo[s];[0:a]aformat=sample_rates=48000:channel_layouts=stereo[a0];"
          "[v0][a0][c][s]concat=n=2:v=1:a=1[v][a]")
    subprocess.run([FF, "-y", "-v", "error", "-nostdin", "-i", video, "-loop", "1", "-t", "0.5", "-i", png,
                    "-f", "lavfi", "-t", "0.5", "-i", "anullsrc=r=48000:cl=stereo", "-filter_complex", fg,
                    "-map", "[v]", "-map", "[a]", "-c:v", "libx264", "-crf", "18", "-preset", "medium", "-pix_fmt", "yuv420p",
                    "-c:a", "aac", "-b:a", "192k", "-movflags", "+faststart", out], check=True)


if __name__ == "__main__":
    os.makedirs(os.path.join(OUT, "TikTok"), exist_ok=True)
    for num, name, lines, col, photo, vid in COVERS:
        png = cover(num, name, lines, col, photo)
        out = os.path.join(OUT, "TikTok", "%02d_%s_tiktok.mp4" % (num, name))
        append_cover(vid, png, out)
        print(os.path.basename(png), "+", os.path.basename(out))
