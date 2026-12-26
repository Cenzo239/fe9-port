#!/usr/bin/env python3
"""Sharp sheets for the Ancient Language script (Fonts/fe_font.gcf), part of the sharp-font mod:
the text of the herons and of everybody else who speaks the Ancient Language.
(From the FE10 port's font_trace.py; PoR has the script in one sampling only, FE10 in two.)

font_build.py redraws a font from a vector font. This script exists nowhere else, so its shapes
are traced from the game's own glyphs instead. Only sheet textures are written: the font file,
and with it all boxes, offsets and advances, stays the original one (also inside system.cmp).

For every character one shape is searched on a 16x grid that gives the small picture when it is
reduced to its pixels: start from the smoothed glyph, then repeat (a) reduce the shape, compare
with the original pixels, push the difference back in, (b) smooth the outline. Differences below
the original's own quantisation (4x4 coverage) are ignored, so steps of the pixel grid do not end
up in the outline.

The capitals share one large stroke, drawn at slightly different sub-pixel positions: 26 samplings
of the same outline. It is searched once for all of them (the median of their differences, so the
letters inside do not count); a capital's pixels that agree with it are replaced by its pixels before
the capital is traced.

Output: OUTDIR/textures/fonts/tex1_128x128_<hash>_0.png, one per sheet

Usage: font_trace.py FILES/Fonts/fe_font.gcf OUTDIR [--scale 8]
Needs Pillow and numpy.
"""
import argparse
import os
import sys
from concurrent.futures import ThreadPoolExecutor

import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
sys.path.insert(0, HERE)
from font import Font  # noqa: E402
from lz10 import _fast_lib, load  # noqa: E402
from texkeys import xxh64  # noqa: E402

S = 16         # sub-pixels per pixel, both axes
PAD = 3        # empty pixels around a glyph while it is traced
DEAD = 0.09    # coverage difference that counts as equal
CRISP = 3.0    # edge contrast of the finished shape
AGREE = 0.35   # a pixel of a capital belongs to the shared stroke: largest difference
WARN = 0.13    # rms coverage error of a glyph that is worth a warning


def weights(sigma):
    r = max(1, int(np.ceil(2.6 * sigma)))
    k = np.exp(-np.arange(-r, r + 1) ** 2 / (2.0 * sigma * sigma))
    return r, (k / k.sum()).astype("f4")


def blur(a, sigma):
    r, k = weights(sigma)
    lib = _fast_lib()
    if lib and hasattr(lib, "fe9_blur") and a.dtype == np.float32 and a.flags.c_contiguous:
        # the C helper: the same bits as below, about ten times as fast
        h, w = a.shape
        half, tmp, mid, out = k[:r + 1].copy(), np.empty(w + 2 * r, "f4"), np.empty((h, w), "f4"), np.empty((h, w), "f4")
        lib.fe9_blur(a.ctypes.data, h, w, half.ctypes.data, r, tmp.ctypes.data, mid.ctypes.data, out.ctypes.data)
        return out
    for ax in (0, 1):
        n = a.shape[ax]
        p = np.pad(a, [(r, r) if i == ax else (0, 0) for i in (0, 1)], mode="edge")
        if ax:
            p = p.T
        o = k[r] * p[r:r + n]
        for i in range(r):
            o += k[i] * (p[i:i + n] + p[2 * r - i:2 * r - i + n])
        a = o.T if ax else o
    return a


def reduce_to(u):
    h, w = u.shape
    return u.reshape(h // S, S, w // S, S).mean((1, 3))


def enlarge(e):
    return np.repeat(np.repeat(e, S, 0), S, 1)


def dead(e):
    return np.sign(e) * np.maximum(np.abs(e) - DEAD, 0)


def cut(sheet, g):
    """a glyph's coverage; the faint hatching inside filled shapes counts as filled"""
    o = sheet[g["y"]:g["y"] + g["h"], g["x"]:g["x"] + g["w"]]
    p = np.pad(o, 1)
    m = np.minimum.reduce([o, p[:-2, 1:-1], p[2:, 1:-1], p[1:-1, :-2], p[1:-1, 2:]])
    return np.where(m >= 0.55, 1, o).astype("f4")


def solve(os_, at=((0, 0),), steps=80):
    """the shape (0..1 on the sub-pixel grid) that gives the pictures `os_`, each at its offset
    `at` (y, x in sub-pixels); several pictures: what most of them have in common"""
    f = blur(enlarge(np.median(os_, 0)), 0.5 * S) * 2 - 0.6     # level set: the outline is at 0
    lib = _fast_lib()
    fast = lib and hasattr(lib, "fe9_solve") and S == 16 and len(os_) < 96 and f.dtype == np.float32
    if fast:
        pics = np.array(os_)
        fast = pics.dtype == np.float32
        f, off = np.ascontiguousarray(f), np.array(at, np.int64).reshape(-1, 2)
        tmp = np.empty(8 * (f.size + 1024) + len(os_) * (pics[0].size + f.shape[1]), "f4")
        r1, k1 = weights(0.4 * S)
    for i in range(steps + 1):
        # the edge (width in pixels) gets crisp slowly; step and smoothing follow it, else the
        # outline starts to oscillate
        edge = 3.0 - 2.0 * i / steps
        u = np.clip(0.5 + f * S / edge, 0, 1)
        if i == steps:
            # even out small ripples; the soft ramp becomes the narrow edge of a rendered outline,
            # placed where the shape keeps its area
            b, lo, hi = blur(u, 0.25 * S), 0.0, 1.0
            area = u.mean()
            for _ in range(10):
                mid = (lo + hi) / 2
                if fast and _ < 9:   # the same mean from the C helper, without the picture
                    b = np.ascontiguousarray(b)
                    more = np.float32(lib.fe9_level(b.ctypes.data, b.size, mid, CRISP)) / np.float32(b.size) > area
                    lo, hi = (mid, hi) if more else (lo, mid)
                    continue
                r = np.clip(0.5 + (b - mid) * CRISP, 0, 1)
                lo, hi = (mid, hi) if r.mean() > area else (lo, mid)
            return r
        if fast:   # the C helper: the steps below, the same bits
            r2, k2 = weights(0.07 * edge ** 0.5 * S)
            lib.fe9_solve(f.ctypes.data, pics.ctypes.data, off.ctypes.data, len(os_), i % 3, *pics.shape[1:], edge,
                          0.1 * edge, DEAD, k1.ctypes.data, r1, k2.ctypes.data, r2, tmp.ctypes.data)
            continue
        c = [np.roll(enlarge(dead(o - reduce_to(np.roll(u, (-y, -x), (0, 1))))), (y, x), (0, 1))
             for o, (y, x) in zip(os_, at)]
        c = c[0] if len(c) == 1 else np.median(c[i % 3::3], 0)   # a third of them per step: speed
        f = np.clip(f + 0.1 * edge * blur(c, 0.4 * S), -1, 1)
        f = blur(f, 0.07 * edge ** 0.5 * S)


def moved(u, pool):
    """the shape `u` reduced at every offset (y, x) a picture may have"""
    at = [(y, x) for y in range(-6, 7, 2) for x in range(-S, S + 1)]
    return list(zip(at, pool.map(lambda p: reduce_to(np.roll(u, (-p[0], -p[1]), (0, 1))), at)))


def align(us, o):
    """the offset of the picture `o` on the shape (moved) with the smallest difference; pixels that
    differ much (the letter inside the stroke) count the same everywhere"""
    best = None
    for p, u in us:
        r = float(np.minimum(np.abs(u - o), 0.3).sum())
        if best is None or r < best[0]:
            best = (r, p)
    return best[1]


def capitals(os_, pool):
    """the capitals' pictures with the pixels of the shared stroke taken from its outline: free of
    the hatching that differs from capital to capital"""
    stroke, at = solve([np.median(os_, 0)], steps=40), None
    for _ in range(2):
        us = moved(stroke, pool)
        at = list(pool.map(lambda o: align(us, o), os_))
        stroke = solve(os_, at, steps=60)
    rs = [reduce_to(np.roll(stroke, (-y, -x), (0, 1))) for y, x in at]
    # where many capitals differ from it, the letters are, and what they have in common is no stroke
    shared = np.mean([np.abs(r - o) < AGREE for r, o in zip(rs, os_)], 0) > 0.8
    # (a letter only adds to the stroke: a darker pixel is hatching)
    return [np.where(shared & (o < r + AGREE), r, o) for r, o in zip(rs, os_)]


def trace(o, clean):
    """padded glyph picture and the one to trace -> the shape, and its rms error"""
    u = solve([clean])
    return u, float(((reduce_to(u) - o)[PAD:-PAD, PAD:-PAD] ** 2).mean()) ** 0.5


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("font")
    ap.add_argument("outdir")
    ap.add_argument("--scale", type=int, default=8)
    a = ap.parse_args()
    f = Font(load(a.font))
    sheets = [np.array(f.sheet_pixels(i), "f4") / 255 for i in range(f.sheet_count)]
    # unused codes have a 1x1 dummy glyph
    codes = [c for c, g in sorted(f.glyphs.items()) if g["w"] > 1 and g["h"] > 1]
    # (numpy releases the GIL in the array loops)
    with ThreadPoolExecutor(max(1, min(8, (os.cpu_count() or 2) - 1))) as ex:
        pics = {c: np.pad(cut(sheets[f.glyphs[c]["sheet"]], f.glyphs[c]), PAD) for c in codes}
        caps = [c for c in codes if chr(c).isupper()]
        w = max(pics[c].shape[1] for c in caps)
        clean = dict(pics)
        wide = [np.pad(pics[c], ((0, 0), (0, w - pics[c].shape[1]))) for c in caps]
        for c, o in zip(caps, capitals(wide, ex)):
            clean[c] = o[:, :pics[c].shape[1]]
        shapes = list(ex.map(lambda c: trace(pics[c], clean[c]), codes))
    for c, (_, e) in zip(codes, shapes):
        if e > WARN:
            print("warning: %r differs from the original (rms %.3f)" % (chr(c), e))

    ims = [Image.new("L", (f.sheet_width * a.scale, f.sheet_height * a.scale), 0) for _ in sheets]
    for c, (u, _) in zip(codes, shapes):
        g = f.glyphs[c]
        cell = Image.fromarray(np.rint(u[PAD * S:-PAD * S, PAD * S:-PAD * S] * 255).astype("u1"))
        cell = cell.resize((g["w"] * a.scale, g["h"] * a.scale), Image.BOX)
        ims[g["sheet"]].paste(cell, (g["x"] * a.scale, g["y"] * a.scale))
    d = os.path.join(a.outdir, "textures", "fonts")
    os.makedirs(d, exist_ok=True)
    for i, im in enumerate(ims):
        o = f.tex_off + i * f.sheet_bytes
        key = "tex1_%dx%d_%016x_0.png" % (f.sheet_width, f.sheet_height, xxh64(f.raw[o:o + f.sheet_bytes]))
        Image.merge("RGBA", (im,) * 4).save(os.path.join(d, key))
    worst = max((e, c) for c, (_, e) in zip(codes, shapes))
    print("Ancient Language script: %d glyphs on %d sheets traced at %dx, largest rms error %.3f (%r)" % (
        len(codes), len(ims), a.scale, worst[0], chr(worst[1])))


if __name__ == "__main__":
    main()
