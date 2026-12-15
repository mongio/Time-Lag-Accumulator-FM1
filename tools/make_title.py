"""1.27: the start-up lettering of Mario Texture's Timelag Accumulator (fonts: Roboto, OFL).
   title_top  240 x 52: "Mario Texture's" small over TIMELAG, 16 levels of ink, PackBits
              (n < 128 copies n+1 pixels, n >= 128 repeats one n-125 times);
   accum      240 x 36: ACCUMULATOR, 16 levels, two pixels a byte (high nibble first), so the start-up can
              draw it letter by letter; accum_x[] holds each letter's left and right edges;
   mtxt_logo  40 x 40 RGB565: the MTXT badge (ring cyan to violet, a sine, MTXT, a dotted bar).
   Writes firmware/gen/mt_title.h; with an argument, also a PNG preview."""
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
root = Path(__file__).resolve().parents[1]
RF = '/usr/share/fonts/truetype/google-fonts/ofl/roboto/'
def face(italic, size, wght, wdth):
    f = ImageFont.truetype(RF + ('Roboto-Italic[wdth,wght].ttf' if italic else 'Roboto[wdth,wght].ttf'), size)
    f.set_variation_by_axes([wght, wdth]); return f
W = 240
def centred(d, y, text, f, fill=255, spacing=0):
    widths = [f.getlength(c) for c in text]
    x = (W - sum(widths) - spacing * (len(text) - 1)) / 2
    edges = []
    for c, w in zip(text, widths):
        d.text((x, y), c, font=f, fill=fill); edges.append((x, x + w)); x += w + spacing
    return edges
# top: Mario Texture's / TIMELAG
top = Image.new('L', (W, 52), 0); d = ImageDraw.Draw(top)
centred(d, 0, "Mario Texture's", face(True, 14, 300, 75), 190)
centred(d, 13, 'TIMELAG', face(False, 38, 750, 75), 255, 4)
# bottom: ACCUMULATOR, letter by letter
bot = Image.new('L', (W, 36), 0); d = ImageDraw.Draw(bot)
edges = centred(d, 0, 'ACCUMULATOR', face(False, 30, 500, 75), 255, 2)
accum_x = []
for a, b in edges: accum_x += [max(0, int(a) - 1), min(W, int(b + 0.999) + 1)]
# the MTXT badge, drawn at 8x and reduced
S = 320; big = Image.new('RGB', (S, S), (0, 0, 0)); d = ImageDraw.Draw(big)
cyan, violet = (84, 200, 222), (164, 120, 226)
def mix(t): return tuple(int(cyan[i] + (violet[i] - cyan[i]) * t) for i in range(3))
for a in range(0, 360, 2):                                   # the ring, cyan at the left to violet at the right
    import math
    t = (1 - math.cos(math.radians(a))) / 2
    d.arc((14, 14, S - 14, S - 14), a, a + 3, fill=mix(t), width=14)
d.ellipse((30, 30, S - 30, S - 30), fill=(14, 20, 34))
pts = [(80 + i, 100 - 16 * math.sin(i / 160 * 3 * 2 * math.pi)) for i in range(0, 161, 2)]
d.line(pts, fill=cyan, width=7)
f = face(False, 92, 800, 85)
w = f.getlength('MTXT'); d.text(((S - w) / 2, 120), 'MTXT', font=f, fill=cyan)
for i in range(8): d.rectangle((84 + i * 19, 228, 84 + i * 19 + 13, 246), fill=mix(i / 7))
logo = big.resize((40, 40), Image.LANCZOS)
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
def lv(im): return [v * 15 // 255 for v in im.getdata()]
p_top = pack(lv(top))
b = lv(bot); p_bot = [b[i] << 4 | b[i + 1] for i in range(0, len(b), 2)]
p_logo = []
for r, g, bl in logo.getdata(): p_logo.append(((r >> 3) << 11) | ((g >> 2) << 5) | (bl >> 3))
def table(kind, name, data, per=40):
    rows = [','.join(map(str, data[i:i + per])) for i in range(0, len(data), per)]
    return f'static const {kind} {name}[] = {{\n' + ',\n'.join(rows) + '\n};\n'
(root / 'firmware/gen/mt_title.h').write_text(
    '/* 1.27: the start-up lettering and the MTXT badge (tools/make_title.py). */\n'
    'enum { TOP_W = 240, TOP_H = 52, ACC_W = 240, ACC_H = 36, ACC_LETTERS = 11, LOGO_W = 40 };\n'
    + table('unsigned char', 'title_top', p_top) + table('unsigned char', 'accum', p_bot)
    + table('unsigned char', 'accum_x', accum_x) + table('uint16_t', 'mtxt_logo', p_logo, 20))
print('top', len(p_top), 'accum', len(p_bot), 'logo', len(p_logo) * 2, 'edges', accum_x)
if len(sys.argv) > 1:
    prev = Image.new('RGB', (W, 140), 0)
    prev.paste(top.convert('RGB'), (0, 0)); prev.paste(bot.convert('RGB'), (0, 60)); prev.paste(logo, (100, 100))
    prev.resize((W * 3, 420), Image.NEAREST).save(sys.argv[1])
