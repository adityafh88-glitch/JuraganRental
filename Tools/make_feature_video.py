# Video vertikal 1080x1920 dari gambar (tanpa menjalankan game):
#   slideshow_*.mp4 : carousel Build\Promo\Fitur jadi video + musik radio
#   devlog_*.mp4    : "sebelum vs sesudah" perbaikan silau (foto era lama di D:\Tmp\era_lama vs Build\Promo\Era\raw)
# Hasil: Build\Promo\Fitur\Video\{slideshow,devlog}_{threads,tiktok}.mp4
#   python Tools\make_feature_video.py
import glob, os, shutil, subprocess
from PIL import Image, ImageDraw, ImageFilter, ImageEnhance
import make_feature_posts as fp
from make_era_posts import disp, body, framed, text_w, YELLOW, BLUE, BROWN, CREAM, RED

ROOT = os.path.join(os.path.dirname(__file__), "..")
FITUR = os.path.join(ROOT, "Build", "Promo", "Fitur")
OUT = os.path.join(FITUR, "Video")
TMP = r"D:\Tmp\fitur_video"
OLD = r"D:\Tmp\era_lama"
NEW = os.path.join(ROOT, "Build", "Promo", "Era", "raw")
MUSIC = os.path.join(ROOT, "ArtSource", "Audio", "Music")
VW, VH = 1080, 1920
FF = glob.glob(os.path.join(os.environ["LOCALAPPDATA"], r"Microsoft\WinGet\Packages\*FFmpeg*\**\bin\ffmpeg.exe"), recursive=True)[0]
LABELS = {"threads": "LINK DI KOMENTAR", "tiktok": "LINK DI BIO"}


def center(d, y, t, f, fill):
    d.text(((VW - text_w(d, t, f)) / 2, y), t, font=f, fill=fill)


def on_blur(slide_path):
    """Slide 1080x1350 di tengah, latar = slide yang sama diperbesar + buram + digelapkan."""
    s = Image.open(slide_path).convert("RGB")
    bg = s.resize((round(s.width * VH / s.height), VH)).crop((0, 0, VW, VH))
    bg = ImageEnhance.Brightness(bg.filter(ImageFilter.GaussianBlur(30))).enhance(0.6)
    bg.paste(s, (0, (VH - s.height) // 2))
    return bg


def render(scenes, music, name, xf=0.35, trans="slideleft"):
    """scenes: [(path_png, detik, transisi_masuk)]. Transisi berbaur xf detik."""
    args = [FF, "-y", "-v", "error", "-nostdin"]
    for p, dur, _ in scenes:
        args += ["-loop", "1", "-t", str(dur + xf), "-framerate", "30", "-i", p]
    total = sum(d for _, d, _ in scenes) + xf
    args += ["-i", os.path.join(MUSIC, music)]
    fg, last, off = [], "[0:v]", 0.0
    for i in range(1, len(scenes)):
        off += scenes[i - 1][1]
        t = scenes[i][2] or trans
        fg.append("%s[%d:v]xfade=transition=%s:duration=%s:offset=%.3f[v%d]" % (last, i, t, xf, off, i))
        last = "[v%d]" % i
    fg.append("%sformat=yuv420p[vout]" % last)
    fg.append("[%d:a]atrim=0:%.3f,volume=0.5,afade=t=in:d=0.3,afade=t=out:st=%.3f:d=0.8[aout]" % (len(scenes), total, total - 0.8))
    args += ["-filter_complex", ";".join(fg), "-map", "[vout]", "-map", "[aout]", "-t", "%.3f" % total,
             "-c:v", "libx264", "-crf", "18", "-preset", "medium", "-pix_fmt", "yuv420p", "-c:a", "aac", "-b:a", "192k",
             "-movflags", "+faststart", os.path.join(OUT, name)]
    subprocess.run(args, check=True)
    print("%s  %.1f dtk  %.1f MB" % (name, total, os.path.getsize(os.path.join(OUT, name)) / 1e6))


def slideshow(kind):
    slides = sorted(glob.glob(os.path.join(FITUR, "0*.png")))
    cta = os.path.join(TMP, "cta_%s.png" % kind)
    fp.cta(LABELS[kind], cta)
    slides[-1] = cta
    scenes = []
    for i, s in enumerate(slides):
        p = os.path.join(TMP, "slide_%s_%d.png" % (kind, i))
        on_blur(s).save(p)
        scenes.append((p, 2.0 if i == 0 else (3.6 if i == len(slides) - 1 else 2.6), None))
    render(scenes, "MUS_Radio_2.wav", "slideshow_%s.mp4" % kind)


def card(title, sub, img, label, label_bg, path):
    im = Image.new("RGB", (VW, VH), YELLOW)
    d = ImageDraw.Draw(im)
    y = 230
    for ln in fp.wrap(d, title, disp(92), VW - 140):
        center(d, y, ln, disp(92), BROWN); y += 100
    if sub:
        center(d, y + 10, sub, body(40), BLUE); y += 70
    ph = fp.photo(img, 940, 940 * 9 // 16)
    py = 760
    framed(im, ph, 70, py)
    lw = text_w(d, label, disp(70)) + 70
    d.rounded_rectangle(((VW - lw) / 2, py + ph.height + 50, (VW + lw) / 2, py + ph.height + 160), radius=55, fill=label_bg, outline=BROWN, width=6)
    center(d, py + ph.height + 66, label, disp(70), CREAM)
    center(d, VH - 200, "JURAGAN RENTAL", disp(64), BROWN)
    center(d, VH - 120, "simulator rental PS & warnet", body(34, False), BROWN)
    im.save(path)
    return path


def text_card(lines, path, bg=YELLOW, extra=None):
    im = Image.new("RGB", (VW, VH), bg)
    d = ImageDraw.Draw(im)
    y = (VH - sum(f.size + 24 for _, f, _ in lines)) / 2 - 60
    for t, f, c in lines:
        center(d, y, t, f, c); y += f.size + 24
    if extra: extra(im, d, y)
    im.save(path)
    return path


def devlog(kind):
    s = []
    s.append((text_card([("MASUKAN PENGUJI:", disp(80), RED),
                         ("\"GAMBARNYA SILAU,", disp(100), BROWN),
                         ("TULISANNYA NGGAK", disp(100), BROWN),
                         ("KELIHATAN\"", disp(100), BROWN),
                         ("...langsung aku perbaiki malam itu", body(44), BLUE)], os.path.join(TMP, "dv_0.png")), 3.0, None))
    pairs = [("era1_Shot_RentalPS.png", "Garasi"), ("era2_Shot_Ruko_Warnet.png", "Ruko"), ("era1_Fasad_Era1.png", "Depan rental")]
    for i, (f, nama) in enumerate(pairs):
        a = card(nama, None, os.path.join(OLD, f), "SEBELUM", RED, os.path.join(TMP, "dv_%da.png" % (i + 1)))
        b = card(nama, None, os.path.join(NEW, f), "SESUDAH", (40, 160, 90), os.path.join(TMP, "dv_%db.png" % (i + 1)))
        s.append((a, 1.8, None if i == 0 else "slideleft"))
        s.append((b, 2.2, "wiperight"))

    def cta(im, d, y):
        bw = 900
        d.rounded_rectangle(((VW - bw) / 2, y + 30, (VW + bw) / 2, y + 200), radius=40, fill=YELLOW, outline=BROWN, width=6)
        center(d, y + 62, LABELS[kind], disp(96), BROWN)
    s.append((text_card([("+ PILIHAN KECERAHAN", disp(76), YELLOW), ("DI PENGATURAN", disp(76), YELLOW), ("", body(20), CREAM),
                         ("Makasih para penguji!", body(52), CREAM), ("Bantu jadi penguji 14 hari:", body(46, False), CREAM)],
                        os.path.join(TMP, "dv_end_%s.png" % kind), BLUE, cta), 4.0, "slideleft"))
    render(s, "MUS_Radio_4.wav", "devlog_%s.mp4" % kind)


if __name__ == "__main__":
    shutil.rmtree(TMP, ignore_errors=True)
    os.makedirs(TMP); os.makedirs(OUT, exist_ok=True)
    for k in LABELS:
        slideshow(k)
        devlog(k)
