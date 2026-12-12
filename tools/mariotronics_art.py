"""Downsample the approved HOME panels and preserve their RGB565 colours."""
import math
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

root = Path(__file__).resolve().parents[1]

def array(out, name, values, typ, attr=''):
    out.write(f'static const {typ} {name}[]{attr} = {{\n')
    for j in range(0, len(values), 24):
        out.write(','.join(map(str, values[j:j+24])) + ',\n')
    out.write('};\n')

with (root/'firmware/gen/mt_art.h').open('w') as out:
    for skin in ('fripp', 'eno'):
        art = Image.open(root / 'assets' / (skin + '.png')).convert('RGB')
        # Seven reference pixels per LCD pixel. Reel hubs land at (69,31)
        # and (31,31); each cropped deck includes its full circular flange.
        for i, left in enumerate((90, 805)):
            frame = art.crop((left, 20, left+707, 825)).resize((101,115), Image.Resampling.LANCZOS)
            # 1.25: 256 colours and a palette (half the flash). The RGB565 colours are quantized with
            # MAXCOVERAGE and every pixel takes its nearest palette colour: at most 1 step off in RGB565.
            q565 = [(r>>3, g>>2, b>>3) for r,g,b in frame.getdata()]
            img = Image.new('RGB', frame.size)
            img.putdata([(r<<3|r>>2, g<<2|g>>4, b<<3|b>>2) for r,g,b in q565])
            pal8 = img.quantize(256, method=Image.Quantize.MAXCOVERAGE, dither=Image.Dither.NONE).getpalette()[:768]
            pal = [(pal8[3*k]>>3, pal8[3*k+1]>>2, pal8[3*k+2]>>3) for k in range(len(pal8)//3)]
            pal += [(0,0,0)] * (256 - len(pal))
            best = {}
            def nearest(c):
                if c not in best:
                    best[c] = min(range(256), key=lambda k: (2*(pal[k][0]-c[0]))**2 + (pal[k][1]-c[1])**2 + (2*(pal[k][2]-c[2]))**2)
                return best[c]
            index = [nearest(c) for c in q565]
            words = []
            for r,g,b in pal:
                c = (r<<11) | (g<<5) | b
                words.append((c>>8) | ((c&255)<<8))
            array(out, skin+str(i)+'_pal', words, 'uint16_t')
            array(out, skin+str(i), index, 'uint8_t')
    font = ImageFont.truetype('DejaVuSans.ttf',13)
    glyphs, widths = [], []
    for c in range(32,127):
        cell = Image.new('L',(15,18))
        ImageDraw.Draw(cell).text((0,0),chr(c),font=font,fill=255)
        widths.append(round(font.getlength(chr(c))))
        glyphs.extend(cell.getdata())
    array(out,'font_width',widths,'uint8_t')
    array(out,'font_alpha',[(glyphs[i]//17)*16+glyphs[i+1]//17 for i in range(0,len(glyphs),2)],'uint8_t')
    array(out,'sine256',[round(127*math.sin(i*math.tau/256)) for i in range(256)],'int8_t',' AUDIO_TABLE')
    array(out,'period256',[max(512,min(2046*256,round((44100/(440*2**((n-69)/12))-.25)*256))) for n in range(128)],'uint32_t',' AUDIO_TABLE')
