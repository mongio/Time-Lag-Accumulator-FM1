"""1.26: the start-up title of Mario Texture's Time Lag Accumulator, 240 x 88, 16 levels of one warm ink,
packed like the old intro (PackBits: n < 128 copies n+1 pixels, n >= 128 repeats one n-125 times).
Fonts: Roboto (OFL), condensed. Writes firmware/gen/mt_title.h; with an argument, also a PNG preview."""
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
root = Path(__file__).resolve().parents[1]
RF = '/usr/share/fonts/truetype/google-fonts/ofl/roboto/'
def face(italic, size, wght, wdth):
    f = ImageFont.truetype(RF + ('Roboto-Italic[wdth,wght].ttf' if italic else 'Roboto[wdth,wght].ttf'), size)
    f.set_variation_by_axes([wght, wdth]); return f
W, H = 240, 88
im = Image.new('L', (W, H), 0)
d = ImageDraw.Draw(im)
def centre(y, text, f, fill=255, spacing=0):
    w = sum(f.getlength(c) for c in text) + spacing * (len(text) - 1)
    x = (W - w) / 2
    for c in text:
        d.text((x, y), c, font=f, fill=fill); x += f.getlength(c) + spacing
centre(0, "Mario Texture's", face(True, 15, 300, 75), 200)
centre(18, 'TIME LAG', face(False, 33, 700, 75), 255, 3)
centre(52, 'ACCUMULATOR', face(False, 33, 700, 75), 255, 0)
px = [v * 15 // 255 for v in im.getdata()]
def pack(a):
    out, i, n = [], 0, len(a)
    while i < n:
        j = i
        while j < n and a[j] == a[i] and j - i < 130: j += 1
        if j - i >= 3: out += [125 + j - i, a[i]]; i = j; continue
        k = i
        while k < n and k - i < 128 and not (k + 2 < n and a[k] == a[k + 1] == a[k + 2]): k += 1
        out += [k - i - 1] + a[i:k]; i = k
    return out
p = pack(px)
rows = [','.join(map(str, p[i:i + 40])) for i in range(0, len(p), 40)]
(root / 'firmware/gen/mt_title.h').write_text(
    '/* 1.26: the start-up title (tools/make_title.py), 240 x 88, 16 levels of ink, PackBits. */\n'
    'enum { TITLE_W = 240, TITLE_H = 88 };\nstatic const unsigned char title_art[] = {\n' + ',\n'.join(rows) + '\n};\n')
print(len(p), 'bytes')
if len(sys.argv) > 1: im.resize((W * 3, H * 3), Image.NEAREST).save(sys.argv[1])
