#!/usr/bin/env python3
"""Build a replacement font file (Fonts/*.cms or *.gcf) from a vector font, plus its 4x sheets.
(Copied from the FE10 port; PoR writes .gcf fonts uncompressed.)

Why a new file and not only new sheet textures (font_hd.py): the original glyph boxes are
cut tight around the original pixels (the I is 3 px wide, a g has 5 px below the baseline).
A vector font drawn into those boxes gets squeezed or clipped. This tool keeps the game's
layout data that matters for line breaking and window sizes (advance per character, line
height, ascent) and gives every glyph a new box that fits the vector glyph:

  - one size per script (Latin / Japanese), matched to the original median cap height,
  - one horizontal condensing factor per script (the original font is narrow; the median
    vector glyph is condensed to the median original ink width), no per-glyph squeezing,
  - the glyph is centred where the original glyph's ink was centred (x_off), its top is set
    from the baseline (y_off = baseline - top),
  - glyphs are re-packed onto 256x256 sheets (shelf packing, 1 px gap).

Output (a mod folder):
  OUT/files/Fonts/<name>.cms                  the new font (LZ10)
  OUT/textures/fonts/tex1_256x256_<h>_0.png   4x sheet for every 1x sheet (texture replacement)

The 1x sheets inside the file are the 4x drawing reduced and quantised to GX I4, so the font
also works with the "fonts = original" texture switch (then softer, but correctly shaped).

Usage: font_build.py FONT.cms OUTDIR VECTOR_FONT [--latin VECTOR_FONT] [--scale 4]
VECTOR_FONT may be "file.ttc#N" to pick face N. Needs Pillow (upscale/venv) and texkeys.py's
XXH64 helper.
"""
import argparse
import os
import struct
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
sys.path.insert(0, HERE)
from font import Font  # noqa: E402
from lz10 import compress, load  # noqa: E402
from texkeys import xxh64  # noqa: E402

SHEET = 256


def char_of(code):
    try:
        if code < 0x100:
            return bytes([code]).decode("cp1252")
        return bytes([code >> 8, code & 0xFF]).decode("shift_jis")
    except UnicodeDecodeError:
        return None




def encode_i4(img):
    """L image (256x256) -> GX I4 bytes (8x8 tiles, high nibble first)."""
    px = img.load()
    w, h = img.size
    out = bytearray()
    for ty in range(0, h, 8):
        for tx in range(0, w, 8):
            for y in range(8):
                for x in range(0, 8, 2):
                    a = (px[tx + x, ty + y] + 8) // 17
                    b = (px[tx + x + 1, ty + y] + 8) // 17
                    out.append(min(15, a) << 4 | min(15, b))
    return bytes(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("cms")
    ap.add_argument("outdir")
    ap.add_argument("font")
    ap.add_argument("--latin")
    ap.add_argument("--scale", type=int, default=4)
    ap.add_argument("--keep-advance", action="store_true",
                    help="UI fonts: spaces, digits and signs keep the original advances (glyph centred where the old "
                         "ink was), only letters take the vector spacing; texts in fixed columns keep their "
                         "layout (PoR status screen: \"Mag 20\", \"Rng 1-2\", \"EX --\")")
    a = ap.parse_args()
    S = a.scale
    raw = load(a.cms)
    f = Font(raw)
    origs = []
    for i in range(f.sheet_count):
        rows = f.sheet_pixels(i)
        origs.append(Image.frombytes("L", (f.sheet_width, f.sheet_height), bytes(v for r in rows for v in r)))
    fonts = {}

    def vfont(path, size):
        k = (path, size)
        if k not in fonts:
            file, _, idx = path.partition("#")
            fonts[k] = ImageFont.truetype(file, size, index=int(idx or 0))
        return fonts[k]

    # --- glyph records in file order
    recs = []
    for o in range(f.glyph_off, f.tex_off, 16):
        code, sheet, x, y = struct.unpack_from(">4H", raw, o)
        w, h, xo, yo, adv = raw[o + 8:o + 13]
        recs.append(dict(o=o, code=code, sheet=sheet, x=x, y=y, w=w, h=h,
                         xo=xo - 256 if xo > 127 else xo, yo=yo, adv=adv, tail=raw[o + 13:o + 16]))
    for r in recs:
        r["ch"] = char_of(r["code"])
        r["ink"] = None
        if r["w"] and r["h"]:
            box = origs[r["sheet"]].crop((r["x"], r["y"], r["x"] + r["w"], r["y"] + r["h"]))
            r["ink"] = box.point(lambda v: 255 if v > 40 else 0).getbbox()
        r["latin"] = r["code"] < 0x100
        r["path"] = a.latin if (a.latin and r["latin"]) else a.font

    med = lambda v: sorted(v)[len(v) // 2]
    ref = 200
    hr, wr = {}, {}
    for r in recs:
        ch, ink = r["ch"], r["ink"]
        if not ch or not ink or not ch.isalnum():
            continue
        vb = vfont(r["path"], ref).getbbox(ch, anchor="ls")
        if vb[2] <= vb[0] or vb[3] <= vb[1]:
            continue
        if not r["latin"] or ch.isupper() or ch.isdigit():
            hr.setdefault(r["latin"], []).append((ink[3] - ink[1]) / (vb[3] - vb[1]))
    size = {k: max(4, int(round(med(v) * ref * S))) for k, v in hr.items()}
    for r in recs:
        ch, ink = r["ch"], r["ink"]
        if not ch or not ink or not ch.isalnum():
            continue
        px = size.get(r["latin"]) or size.get(not r["latin"])
        vb = vfont(r["path"], px).getbbox(ch, anchor="ls")
        if vb[2] - vb[0] > 2 * S:
            wr.setdefault(r["latin"], []).append((ink[2] - ink[0]) * S / (vb[2] - vb[0]))
    cond = {k: min(1.0, med(v)) for k, v in wr.items()}

    # Latin spacing from the vector font (its own advance widths and side bearings, condensed
    # like the shapes), so letters are evenly spaced. The condensing is then set so a typical
    # English text is ~98% as wide as with the original advances (fits the game's windows).
    sample = ("The Dawn Brigade fights for Daein. Micaiah and Sothe hold the line while Ike "
              "leads the Greil Mercenaries; Attack, Hit, Avoid, Crit, Speed, Luck, Defense 0123456789")
    byc = {r["code"]: r for r in recs}
    def width(c):
        tot_new = tot_old = 0
        px = size.get(True)
        fnt = vfont(a.latin or a.font, px) if px else None
        for ch in sample:
            r = byc.get(ord(ch))
            if not r or not fnt:
                continue
            tot_old += r["adv"]
            if a.keep_advance and not ch.isalpha():
                tot_new += r["adv"]
                continue
            # Latin spaces take the vector font's space width (condensed like the letters),
            # other glyphs without ink keep their original advance
            if ch.isspace() and r["latin"]:
                tot_new += max(1, round(fnt.getlength(" ") * c / S))
            else:
                tot_new += r["adv"] if ch.isspace() or not r["ink"] else round(fnt.getlength(ch) * c / S)
        return tot_new / max(1, tot_old)
    if True in cond:
        # as little condensing as possible: widen until typical text is ~98% of the original width
        cond[True] = min(1.0, cond[True] * 0.98 / width(cond[True]))
        lat_ratio = width(cond[True])

    # Latin spaces: the original advance (e.g. 11 px in system.cms, as wide as a letter)
    # looks too wide next to the narrower Palatino letters -> vector font space width
    if True in cond and size.get(True) and not a.keep_advance:
        sfnt = vfont(a.latin or a.font, size[True])
        for r in recs:
            if r["ch"] and r["ch"].isspace() and r["latin"]:
                r["adv"] = max(1, int(round(sfnt.getlength(" ") * cond[True] / S)))

    # --- draw every glyph at 4x
    glyphs = []
    for r in recs:
        r["img"] = None
        ch = r["ch"]
        if not ch or ch.isspace() or not r["w"] or not r["h"] or not r["ink"]:
            continue
        px = size.get(r["latin"]) or size.get(not r["latin"])
        fnt = vfont(r["path"], px)
        vb = fnt.getbbox(ch, anchor="ls")
        if vb[2] <= vb[0] or vb[3] <= vb[1]:
            continue
        pad = 8
        tmp = Image.new("L", (vb[2] - vb[0] + 2 * pad, vb[3] - vb[1] + 2 * pad), 0)
        ImageDraw.Draw(tmp).text((pad - vb[0], pad - vb[1]), ch, fill=255, font=fnt, anchor="ls")
        tb = tmp.getbbox()
        if not tb:
            continue
        g = tmp.crop(tb)
        top4 = vb[1] + (tb[1] - pad)  # ink top relative to the baseline, 4x pixels (negative = above)
        c = cond.get(r["latin"], 1.0)
        g = g.resize((max(1, int(round(g.size[0] * c))), g.size[1]), Image.LANCZOS)
        ink = r["ink"]
        if r["latin"] and a.keep_advance and not ch.isalpha():
            # never wider than the original advance (no touching neighbours in fixed layouts)
            lim = max(S, r["adv"] * S - S // 2)
            if g.size[0] > lim:
                g = g.resize((lim, g.size[1]), Image.LANCZOS)
            xo1 = None
        elif r["latin"]:
            # vector font spacing: ink left = pen + left bearing (condensed); advance condensed.
            # The advance must be whole 1x pixels; the glyph is shifted by half of that rounding
            # so it sits centred in its rounded advance, and the ink keeps its sub-pixel position
            # inside the 4x cell (x_off is whole pixels). Rounding x_off and the advance
            # separately left up to 1 px extra gap in narrow fonts (talk_w: "yesterd ay").
            adv4 = fnt.getlength(ch) * c
            r["adv"] = max(1, int(round(adv4 / S)))
            left4 = (vb[0] + (tb[0] - pad)) * c + (r["adv"] * S - adv4) / 2.0
            xo1 = int(left4 // S)
            dx = int(round(left4 - xo1 * S))
        else:
            xo1 = None
        # 1x box: whole pixels around the 4x drawing
        if xo1 is None:
            w1 = (g.size[0] + S - 1) // S
            dx = (w1 * S - g.size[0]) // 2
        else:
            w1 = (dx + g.size[0] + S - 1) // S
        h1 = (g.size[1] + S - 1) // S
        top1 = top4 // S  # floor: 1x row of the ink top relative to the baseline
        cell = Image.new("L", (w1 * S, h1 * S + S), 0)
        cell.paste(g, (dx, top4 - top1 * S))
        h1 = (cell.getbbox()[3] + S - 1) // S
        cell = cell.crop((0, 0, w1 * S, h1 * S))
        if xo1 is not None:
            r["new_xo"] = xo1
        else:
            # Japanese is monospaced (and --keep-advance Latin): centre where the original ink was, keep the advance
            ocx = r["xo"] + (ink[0] + ink[2]) / 2.0
            r["new_xo"] = int(round(ocx - w1 / 2.0))
        r["new_yo"] = -top1  # baseline - top
        r["new_w"], r["new_h"] = w1, h1
        r["img"] = cell
        glyphs.append(r)

    # --- shelf packing
    order = sorted(glyphs, key=lambda r: (-r["new_h"], r["code"]))
    sheets = []
    cur = None
    sx = sy = shelf = 0
    for r in order:
        w, h = r["new_w"], r["new_h"]
        if cur is not None and sx + w > SHEET:
            sx, sy, shelf = 0, sy + shelf + 1, 0
        if cur is None or sy + h > SHEET:
            cur = Image.new("L", (SHEET * S, SHEET * S), 0)
            sheets.append(cur)
            sx = sy = shelf = 0
        cur.paste(r["img"], (sx * S, sy * S))
        r["new_sheet"], r["new_x"], r["new_y"] = len(sheets) - 1, sx, sy
        sx += w + 1
        shelf = max(shelf, h)

    # --- 1x sheets (I4) and file
    small = [s.resize((SHEET, SHEET), Image.BOX) for s in sheets]
    tex = b"".join(encode_i4(s) for s in small)
    out = bytearray(raw[:f.tex_off])
    for r in recs:
        o = r["o"]
        if r.get("img") is not None:
            struct.pack_into(">4H", out, o, r["code"], r["new_sheet"], r["new_x"], r["new_y"])
            out[o + 8] = r["new_w"]
            out[o + 9] = r["new_h"]
            out[o + 10] = r["new_xo"] & 0xFF
            out[o + 11] = max(0, min(255, r["new_yo"]))
            out[o + 12] = r["adv"]
        else:  # spaces and glyphs without ink keep their metrics, empty box on sheet 0
            struct.pack_into(">4H", out, o, r["code"], 0, 0, 0)
            out[o + 8] = 0
            out[o + 9] = 0
            out[o + 12] = r["adv"]
    struct.pack_into(">I", out, 0x18, len(sheets))
    struct.pack_into(">I", out, 0x28, len(tex))
    out += tex
    name = os.path.basename(a.cms)
    fdir = os.path.join(a.outdir, "files", "Fonts")
    tdir = os.path.join(a.outdir, "textures", "fonts")
    os.makedirs(fdir, exist_ok=True)
    os.makedirs(tdir, exist_ok=True)
    with open(os.path.join(fdir, name), "wb") as fo:
        # PoR: Fonts/*.gcf are stored raw, Fonts/system.cms LZ10
        fo.write(compress(bytes(out)) if name.endswith(".cms") else bytes(out))
    for i, s in enumerate(sheets):
        key = "tex1_%dx%d_%016x_0" % (SHEET, SHEET, xxh64(encode_i4(small[i])))
        Image.merge("RGBA", (s, s, s, s)).save(os.path.join(tdir, key + ".png"))
    print("%s: %d glyphs on %d sheets (was %d), size %s, condense %s, Latin text width %.3f of original" % (
        name, len(glyphs), len(sheets), f.sheet_count, size, {k: round(v, 2) for k, v in cond.items()},
        lat_ratio if True in cond else 1.0))


if __name__ == "__main__":
    main()
