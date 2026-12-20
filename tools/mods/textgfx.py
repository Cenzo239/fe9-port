"""Re-render small text graphics (UI labels baked into textures) as crisp 4x textures.

The original label (e.g. "Time" on save slots) is a tiny pixel-font bitmap. AI upscaling turns
it into soft blobs. Here we fit a real font to it instead: per text line we search font size,
horizontal scale, letter spacing and position so that the rendered glyphs (plus outline /
drop shadow) match the original's coverage, then take the colours (vertical gradient of the
fill, outline colour, shadow colour) from the original pixels and render at 4x.

usage: textgfx.py SPEC.json SRC_DIR OUT_DIR [name ...]
  SRC_DIR: the original textures as PNG (one per TPL image, names as in texkeys.tsv "png")
  The PoR label set: SPEC = tools/mods/textgfx_labels.json; TEXTGFX_BASE default ../upscale/work/pt/window.
  Fonts are the macOS system fonts (not shipped). Needs numpy, opencv, Pillow (upscale venv).
SPEC.json: {"<png name without .png>": {"lines": ["Hit","Dmg","Crt"], "font": "rounded",
             "outline": 1, "shadow": [1,1], "fill": "light"}, ...}
  "parts": [{"box": [x0,y0,x1,y1], "text": "Turn"}, ...] instead of "lines": only these boxes of a
  sheet are re-set, the rest is taken from the AI upscale in TEXTGFX_BASE.
  font: key of FONTS, a FONT_GROUPS name or a list of keys (best total fit wins); outline: radius in original pixels
  (0 = none); shadow: [dx, dy] start values in original pixels or null; fill: "light"/"dark"
  = which colour cluster is the letter body (ignored without outline/shadow).
"""
import sys, os, json
import numpy as np, cv2
from PIL import Image, ImageDraw, ImageFont

S = 4  # output scale
# AI-upscaled sheets (4x) that "parts" entries keep outside their text boxes
BASE = os.environ.get("TEXTGFX_BASE", os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", "upscale", "work", "pt", "window"))
SUP = "/System/Library/Fonts/Supplemental/"
FONTS = {  # key: (path, index)
    "rounded": (SUP + "Arial Rounded Bold.ttf", 0),
    "arial": (SUP + "Arial.ttf", 0),
    "arialb": (SUP + "Arial Bold.ttf", 0),
    "arialnb": (SUP + "Arial Narrow Bold.ttf", 0),
    "arialn": (SUP + "Arial Narrow.ttf", 0),
    "helv": ("/System/Library/Fonts/Helvetica.ttc", 0),
    "helvb": ("/System/Library/Fonts/Helvetica.ttc", 1),
    "helvnb": ("/System/Library/Fonts/HelveticaNeue.ttc", 1),
    "helvnm": ("/System/Library/Fonts/HelveticaNeue.ttc", 10),
    "helvcb": ("/System/Library/Fonts/HelveticaNeue.ttc", 4),
    "verdana": (SUP + "Verdana.ttf", 0),
    "verdanab": (SUP + "Verdana Bold.ttf", 0),
    "tahoma": (SUP + "Tahoma.ttf", 0),
    "tahomab": (SUP + "Tahoma Bold.ttf", 0),
    "trebuc": (SUP + "Trebuchet MS.ttf", 0),
    "trebucb": (SUP + "Trebuchet MS Bold.ttf", 0),
    "futuram": (SUP + "Futura.ttc", 0),
    "futurab": (SUP + "Futura.ttc", 2),
    "gill": (SUP + "GillSans.ttc", 0),
    "gillb": (SUP + "GillSans.ttc", 1),
    "gillsb": (SUP + "GillSans.ttc", 4),
    "avenir": ("/System/Library/Fonts/Avenir Next.ttc", 7),
    "avenirm": ("/System/Library/Fonts/Avenir Next.ttc", 5),
    "avenird": ("/System/Library/Fonts/Avenir Next.ttc", 2),
    "avenirb": ("/System/Library/Fonts/Avenir Next.ttc", 0),
    "avenircd": ("/System/Library/Fonts/Avenir Next Condensed.ttc", 2),
    "avenircb": ("/System/Library/Fonts/Avenir Next Condensed.ttc", 0),
    "dinb": (SUP + "DIN Alternate Bold.ttf", 0),
    "dincb": (SUP + "DIN Condensed Bold.ttf", 0),
    "sfround": ("/System/Library/Fonts/SFNSRounded.ttf", 0),
    "timesb": ("/System/Library/Fonts/Times.ttc", 1),
    "timesi": ("/System/Library/Fonts/Times.ttc", 2),
    "palab": ("/System/Library/Fonts/Palatino.ttc", 2),
    "palabi": ("/System/Library/Fonts/Palatino.ttc", 3),
    "optimab": ("/System/Library/Fonts/Optima.ttc", 1),
    "optima": ("/System/Library/Fonts/Optima.ttc", 0),
    "georgia": (SUP + "Georgia.ttf", 0),
    "palai": ("/System/Library/Fonts/Palatino.ttc", 1),
    "hoefi": (SUP + "Hoefler Text.ttc", 2), "baski": (SUP + "Baskerville.ttc", 2), "baskbi": (SUP + "Baskerville.ttc", 5),
    "cochi": (SUP + "Cochin.ttc", 2), "athi": (SUP + "Athelas.ttc", 1), "athbi": (SUP + "Athelas.ttc", 2), "iowbi": (SUP + "Iowan Old Style.ttc", 3), "iowi": (SUP + "Iowan Old Style.ttc", 2),
    "charti": (SUP + "Charter.ttc", 1), "marioni": (SUP + "Marion.ttc", 1), "chancery": (SUP + "Apple Chancery.ttf", 0),
    "georgiai": (SUP + "Georgia Italic.ttf", 0),
    "optimai": ("/System/Library/Fonts/Optima.ttc", 2), "optimabi": ("/System/Library/Fonts/Optima.ttc", 3),
    "georgiab": (SUP + "Georgia Bold.ttf", 0),
}
FONT_GROUPS = {
    "sans": ["rounded", "arialb", "helvb", "verdanab", "tahomab", "trebucb", "futurab", "avenird", "avenirb", "dinb", "gillb"],
    "sansr": ["arial", "helv", "verdana", "tahoma", "trebuc", "futuram", "avenir", "avenirm", "gill", "helvnm"],
    "serifi": ["palai", "timesi", "georgiai", "optimai"],
    "narrow": ["arialnb", "helvcb", "avenircd", "avenircb", "dincb", "tahomab", "arialb"],
}
_fc = {}
def font(key, size):
    k = (key, int(round(size * 4)))
    if k not in _fc:
        p, i = FONTS[key]
        _fc[k] = ImageFont.truetype(p, k[1] / 4, index=i)
    return _fc[k]

def glyph_mask(key, text, size, track):
    """text rendered at `size` px (output pixels), extra spacing `track` px between letters.
    returns float mask cropped to its ink box"""
    f = font(key, size)
    pad = int(size) + 8
    W = int(f.getlength(text) + abs(track) * len(text) + 2 * pad)
    H = int(size * 2 + 2 * pad)
    im = Image.new("L", (W, H), 0); d = ImageDraw.Draw(im)
    # draw per character with kerning-aware advances
    for i, ch in enumerate(text):
        adv = f.getlength(text[:i]) if i else 0.0
        d.text((pad + adv + i * track, pad), ch, font=f, fill=255)
    a = np.asarray(im, np.float32) / 255
    ys, xs = np.nonzero(a > 0.02)
    if len(ys) == 0: return np.zeros((1, 1), np.float32)
    return a[ys.min():ys.max() + 1, xs.min():xs.max() + 1]

def place(mask, xscale, X, Y, shape):
    """scale mask horizontally, put its top-left ink corner at (X, Y) (float, output px)"""
    h, w = mask.shape
    nw = max(1, w * xscale)
    M = np.float32([[nw / w, 0, X], [0, 1, Y]])
    return cv2.warpAffine(mask, M, (shape[1], shape[0]), flags=cv2.INTER_LINEAR, borderValue=0)

def disk(r):
    r = max(r, 0.01); n = int(np.ceil(r)); yy, xx = np.mgrid[-n:n + 1, -n:n + 1]
    k = np.clip(r + 0.5 - np.sqrt(xx * xx + yy * yy), 0, 1).astype(np.float32)
    return k

def dilate(m, r):
    if r <= 0: return m
    k = disk(r)
    # grey dilation with a soft disk: max over (m * k)
    n = k.shape[0] // 2; out = np.zeros_like(m)
    H, W = m.shape; P = np.pad(m, n)
    for dy in range(k.shape[0]):
        for dx in range(k.shape[1]):
            if k[dy, dx] > 0: np.maximum(out, P[dy:dy + H, dx:dx + W] * k[dy, dx], out=out)
    return out

def shift(m, dx, dy):
    M = np.float32([[1, 0, dx], [0, 1, dy]])
    return cv2.warpAffine(m, M, (m.shape[1], m.shape[0]), flags=cv2.INTER_LINEAR, borderValue=0)

def layers(st, p, shape4):
    """p: dict size xs track X Y ow sx sy -> (glyph, outline, shadow) coverage at 4x"""
    g = place(glyph_mask(st["font"], st["text"], p["size"], p["track"]), p["xs"], p["X"], p["Y"], shape4)
    o = dilate(g, p["ow"] * S) if st["outline"] else np.zeros_like(g)
    body = np.maximum(g, o)
    if st["shadow"] is not None:
        # hard drop shadow: the body smeared from (0,0) to (sx,sy)
        sh = np.zeros_like(g); n = 4
        for t in range(1, n + 1):
            np.maximum(sh, shift(body, p["sx"] * S * t / n, p["sy"] * S * t / n), out=sh)
    else:
        sh = np.zeros_like(g)
    return g, o, sh

def down(m, shape):
    return cv2.resize(m, (shape[1], shape[0]), interpolation=cv2.INTER_AREA)

PAD = 4 * S  # ink pushed past the texture edge is cut off in the game: rendered on a padded canvas, penalised

def score(st, p, a0, f0):
    H4, W4 = a0.shape[0] * S, a0.shape[1] * S
    q = dict(p, X=p["X"] + PAD, Y=p["Y"] + PAD)
    g, o, sh = layers(st, q, (H4 + 2 * PAD, W4 + 2 * PAD))
    A = np.maximum(np.maximum(g, o), sh)
    inner = (slice(PAD, PAD + H4), slice(PAD, PAD + W4))
    M = 3  # keep 3 output px free at the left/right edge: the game's filtering eats the outer texels
    lost = A.sum() - A[PAD:PAD + H4, PAD + M:PAD + W4 - M].sum()
    e = ((down(A[inner], a0.shape) - a0) ** 2).sum() + 200 * lost / (S * S)
    if f0 is not None: e += ((down(g[inner], a0.shape) - f0) ** 2).sum()
    return e

def fit_line(st, a0, f0, bbox, fix=None):
    """bbox of the body pixels in original px: x0,y0,x1,y1 (exclusive)"""
    x0, y0, x1, y1 = bbox
    ref = glyph_mask(st["font"], st["text"], 100, 0)
    ow = st["outline"]; sx, sy = (st["shadow"] or [0, 0])
    th = (y1 - y0 - 2 * ow - sy) * S; tw = (x1 - x0 - 2 * ow - sx) * S
    size = 100 * th / ref.shape[0]
    xs = tw / (ref.shape[1] * size / 100)
    p = dict(size=size, xs=xs, track=0.0, X=(x0 + ow) * S, Y=(y0 + ow) * S, ow=float(ow), sx=float(sx), sy=float(sy))
    steps = dict(size=size * 0.08, xs=0.08, track=size * 0.04, X=2.0, Y=2.0, ow=0.25, sx=0.5, sy=0.5)
    free = ["size", "xs", "track", "X", "Y"] + (["ow"] if ow else []) + (["sx", "sy"] if st["shadow"] else [])
    if fix:  # values shared with other parts (uniform digits): kept, only the rest is fitted
        p.update(fix); free = [k for k in free if k not in fix]
    best = score(st, p, a0, f0)
    for it in range(8):
        improved = True
        while improved:
            improved = False
            for k in free:
                for sgn in (1, -1):
                    q = dict(p); q[k] += sgn * steps[k]
                    if k == "ow" and q[k] < 0.3: continue
                    if k == "xs" and q[k] < max(0.3, 0.6 * xs): continue  # no collapse on thin, faint glyphs
                    if k == "size" and q[k] < max(4, 0.75 * size): continue
                    e = score(st, q, a0, f0)
                    if e < best - 1e-6: best, p, improved = e, q, True
        for k in steps: steps[k] *= 0.5
    return p, best

def lum(rgb): return rgb @ np.float32([0.299, 0.587, 0.114])

def two_clusters(rgb):
    L = lum(rgb)
    lo, hi = np.percentile(L, 15), np.percentile(L, 85)
    for _ in range(10):
        m = np.abs(L - lo) > np.abs(L - hi)  # True = closer to hi
        if m.all() or (~m).all(): break
        lo, hi = L[~m].mean(), L[m].mean()
    return lo, hi

def bands(a, n):
    """split rows with ink into n bands (largest empty-row gaps)"""
    rows = (a > 0.05).any(1); ys = np.nonzero(rows)[0]
    if n == 1: return [(ys.min(), ys.max() + 1)]
    gaps = []
    for i in range(len(ys) - 1):
        if ys[i + 1] - ys[i] > 1: gaps.append((ys[i + 1] - ys[i], ys[i], ys[i + 1]))
    gaps = sorted(sorted(gaps, reverse=True)[:n - 1], key=lambda g: g[1])
    out = []; start = ys.min()
    for _, e, s in gaps: out.append((start, e + 1)); start = s
    out.append((start, ys.max() + 1))
    if len(out) != n:  # no clean gaps: split evenly
        h = (ys.max() + 1 - ys.min()) / n
        out = [(int(ys.min() + i * h), int(ys.min() + (i + 1) * h)) for i in range(n)]
    return out

def row_colours(img, w, shape4, smooth=0):
    """median colour per original row of pixels with weight w > .6, as a 4x-row gradient (RGB, alpha)"""
    H = img.shape[0]; cols = np.full((H, 4), np.nan, np.float32)
    for y in range(H):
        sel = w[y] > 0.6
        if sel.sum() >= 1: cols[y] = np.median(img[y][sel], 0)
    if np.isnan(cols[:, 0]).all():
        sel = w > 0.3
        c = np.median(img[sel], 0) if sel.any() else np.float32([0, 0, 0, 255]); cols[:] = c
    ok = ~np.isnan(cols[:, 0]); yy = np.arange(H)
    for c in range(4): cols[:, c] = np.interp(yy, yy[ok], cols[ok, c])
    if smooth:  # gradient over neighbouring rows: no stripes from 1-px shading bands of the pixel art
        k = np.ones(2 * smooth + 1, np.float32) / (2 * smooth + 1)
        cols = np.stack([np.convolve(np.pad(cols[:, c], smooth, mode="edge"), k, "valid") for c in range(4)], 1)
    y4 = (np.arange(shape4[0]) + 0.5) / S - 0.5
    return np.stack([np.interp(y4, yy, cols[:, c]) for c in range(4)], 1)  # (H4, 4)

def flat_dark(img, w, shape4):
    """one outline colour for the whole label: the darker half of the outline pixels (per-row medians let
    fill pixels leak in where the fit is off by a texel, giving a gold rim without dark edge at the bottom)"""
    px = img[w > 0.6]
    if len(px) < 4: return row_colours(img, w, shape4)
    L = lum(px[:, :3]); c = np.median(px[L <= np.median(L)], 0)
    return np.repeat(c[None], shape4[0], 0)

def over(dst, rgb_rows, cov):
    """paint colour rows (H4,4 rgba 0..255) with coverage cov over dst (premultiplied float rgba)"""
    a = cov * rgb_rows[:, None, 3] / 255
    for c in range(3): dst[..., c] = rgb_rows[:, None, c] / 255 * a + dst[..., c] * (1 - a)
    dst[..., 3] = a + dst[..., 3] * (1 - a)

def prep(img, a, box, spec):
    """per-line target: alpha a0 inside box (x0,y0,x1,y1), body coverage f0 (None = plain text), ink bbox"""
    bx0, by0, bx1, by1 = box
    a0 = np.zeros_like(a); a0[by0:by1, bx0:bx1] = a[by0:by1, bx0:bx1]
    f0 = None
    if spec.get("outline", 0) or spec.get("shadow") is not None:
        sel = a0 > 0.5
        lo, hi = two_clusters(img[..., :3][sel])
        L = lum(img[..., :3])
        light = np.abs(L - hi) < np.abs(L - lo)
        body = light if spec.get("fill", "light") == "light" else ~light
        f0 = (body & (a0 > 0.5)).astype(np.float32) * a0
    nz = a0[a0 > 0.02]
    if len(nz):  # translucent labels: fit coverage, not opacity (opacity comes back with the colours)
        amax = np.percentile(nz, 95)
        if amax < 0.9:
            a0 = np.clip(a0 / amax, 0, 1)
            if f0 is not None: f0 = np.clip(f0 / amax, 0, 1)
    ys, xs = np.nonzero(a0 > 0.25)
    return a0, f0, (xs.min(), ys.min(), xs.max() + 1, ys.max() + 1)

def render(name, spec, src, fonts=None, verbose=True):
    img = np.asarray(Image.open(os.path.join(src, name + ".png")).convert("RGBA")).astype(np.float32)
    a = img[..., 3] / 255
    H, W = a.shape; shape4 = (H * S, W * S)
    if "parts" in spec:  # text in sub-rectangles of a sheet; the rest stays the AI upscale (BASE dir)
        lines = [q["text"] for q in spec["parts"]]; boxes = [q["box"] for q in spec["parts"]]
        own = [q.get("font") for q in spec["parts"]]  # a part may fix its own font
    else:
        lines = spec["lines"]; boxes = [(0, y0, W, y1) for y0, y1 in bands(a, len(lines))]
        own = [None] * len(lines)
    if fonts is None:
        fonts = spec.get("font", "sans")
        fonts = FONT_GROUPS.get(fonts, [fonts]) if isinstance(fonts, str) else fonts
    targets = [prep(img, a, b, spec) for b in boxes]
    best = None
    for fk in fonts:
        fits, tot = [], 0.0
        for (a0, f0, bbox), text, ofk in zip(targets, lines, own):
            st = dict(text=text, outline=spec.get("outline", 0), shadow=spec.get("shadow"), font=ofk or fk)
            p, e = fit_line(st, a0, f0, bbox)
            fits.append((st, p)); tot += e
        if spec.get("uniform"):  # single characters of one set (digits): one size and width for all
            idx = [i for i, t in enumerate(lines) if len(t) == 1]
            fix = {k: float(np.median([fits[i][1][k] for i in idx])) for k in ("size", "xs", "ow", "track")}
            for i in idx:
                a0, f0, bbox = targets[i]
                p, e = fit_line(fits[i][0], a0, f0, bbox, fix)
                fits[i] = (fits[i][0], p)
            tot = sum(score(st, p, t[0], t[1]) for (st, p), t in zip(fits, targets))
        if verbose: print(f"  {name} {fk:9s} err {tot:8.3f}  " + " | ".join(f"{st['text']} {st['font']} {p['size']:.0f}/{p['xs']:.2f}/{p['track']:.1f}" for st, p in fits))
        if best is None or tot < best[0]: best = (tot, fk, fits)
    tot, fk, fits = best
    out = np.zeros(shape4 + (4,), np.float32)
    if "parts" in spec:
        bp = os.path.join(BASE, name + ".png")  # no AI upscale (text-only sheet): transparent base
        base = (np.asarray(Image.open(bp).convert("RGBA")).astype(np.float32) / 255 if os.path.exists(bp)
                else np.zeros(shape4 + (4,), np.float32))
        for x0, y0, x1, y1 in boxes: base[y0 * S:y1 * S, x0 * S:x1 * S] = 0
        out[..., :3] = base[..., :3] * base[..., 3:]; out[..., 3] = base[..., 3]
    shared = None
    if spec.get("uniform"):  # one fill gradient for the whole character set (no per-digit banding)
        wsum = np.zeros_like(a)
        for (a0, f0, bbox), (st, p) in zip(targets, fits):
            if len(st["text"]) != 1: continue
            g1 = down(layers(st, p, shape4)[0], a.shape)
            wsum += g1 * (a0 > 0.5) if f0 is None else np.where(g1 > 0.9, np.minimum(g1, f0 + 0.2), 0)
        shared = row_colours(img, wsum, shape4, spec.get("smooth", 0))
    for (a0, f0, bbox), (st, p) in zip(targets, fits):
        g, o, sh = layers(st, p, shape4)
        g1, o1, s1 = down(g, a.shape), down(o, a.shape), down(sh, a.shape)
        if st["shadow"] is not None:
            w = np.clip(s1 - np.maximum(g1, o1) * 1.5, 0, 1) * (a0 > 0.5)
            over(out, flat_dark(img, w, shape4) if spec.get("crisp") else row_colours(img, w, shape4), sh)
        if st["outline"]:
            w = np.clip(o1 - g1 * 1.5, 0, 1) * (a0 > 0.5)
            over(out, flat_dark(img, w, shape4), o)
        if f0 is None: w = g1 * (a0 > 0.5)
        else: w = np.where(g1 > 0.9, np.minimum(g1, f0 + 0.2), 0)
        fill = shared if shared is not None and len(st["text"]) == 1 else row_colours(img, w, shape4, spec.get("smooth", 0))
        if spec.get("gain"): fill = fill * np.float32([1, 1, 1, spec["gain"]])  # sharp glyphs carry more ink than soft 1x ones (additive glow letters)
        over(out, fill, g)
    if spec.get("crisp"):  # steeper alpha ramp: edges stay sharp after the game's bilinear minification
        k = float(spec["crisp"]); a4 = out[..., 3]
        a2 = np.clip((a4 - 0.5) * k + 0.5, 0, 1); r = np.where(a4 > 0, a2 / np.maximum(a4, 1e-6), 0)
        out[..., :4] *= r[..., None]
    rgba = np.zeros_like(out)
    al = out[..., 3:4]
    rgba[..., :3] = np.where(al > 0, out[..., :3] / np.maximum(al, 1e-6), 0)
    rgba[..., 3] = out[..., 3]
    return Image.fromarray(np.clip(rgba * 255 + 0.5, 0, 255).astype(np.uint8), "RGBA"), fk, round(float(tot), 2)

def twin(name):
    """16:9 variant of an _en texture (same text, squeezed): window_x_en_N -> window_x_en_w_N etc."""
    import re
    m = re.match(r"(.*?)(_en)_(\d+)$", name)
    return None if not m else [m.group(1) + "_en_w_" + m.group(3), m.group(1) + "_w_en_" + m.group(3),
                                m.group(1).replace("divforce", "divforce_wide") + "_en_" + m.group(3)]

if __name__ == "__main__":
    spec_path, src, dst = sys.argv[1:4]
    spec = json.load(open(spec_path)); names = sys.argv[4:] or list(spec)
    os.makedirs(dst, exist_ok=True)
    log = open(os.path.join(dst, "_fit.tsv"), "a")
    for n in names:
        im, fk, e = render(n, spec[n], src)
        im.save(os.path.join(dst, n + ".png")); print(n, fk, e); log.write(f"{n}\t{fk}\t{e}\n")
        for t in twin(n) or []:
            if t != n and os.path.exists(os.path.join(src, t + ".png")):
                im, fk2, e2 = render(t, spec[n], src, fonts=[fk], verbose=False)
                im.save(os.path.join(dst, t + ".png")); print(" ", t, fk2, e2); log.write(f"{t}\t{fk2}\t{e2}\n")
        log.flush()
