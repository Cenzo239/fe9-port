"""Vorher/Nachher sheet of whole faces (mouth + eyes composited like in game) on a dark background, German labels.
Blocks = (base, mouth frame) pairs; columns Original 4x (nearest) | HD vorher | HD nachher.
HD vorher: each file from the first of BAK_DIRS that has it (earliest backups of the day), else current.
usage (from upscale/): venv/bin/python scripts/render_vorher_nachher.py OUT.png BASE:MOUTH:LABEL [...]
  [--bak work/pt/Face_bak_rims,work/pt/Face_bak_newholes] [--maxw 1600]"""
import sys, os, argparse, numpy as np, cv2
from PIL import Image, ImageDraw, ImageFont
ap = argparse.ArgumentParser(); ap.add_argument("out"); ap.add_argument("items", nargs="+")
ap.add_argument("--src", default="work/src/all/Face"); ap.add_argument("--hd", default="work/pt/all/Face")
ap.add_argument("--bak", default="work/pt/Face_bak_rims,work/pt/Face_bak_newholes")
ap.add_argument("--maxw", type=int, default=1600); ap.add_argument("--bg", type=float, default=28.0)
a = ap.parse_args(); S, M = 4, 10
code = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "face_ctx.py")).read()
g = {"np": np, "cv2": cv2, "Image": Image}
exec(code[code.index("def holes_of"):code.index("\nfiles = sorted(")], g)
holes_of, assign, OVERLAY = g["holes_of"], g["assign"], g["OVERLAY"]
idx = lambda f: int(f.rsplit("_", 1)[1][:-4])
L = lambda p: np.asarray(Image.open(p).convert("RGBA")).astype(np.float32)
def pick(f, dirs):
    for d in dirs:
        if os.path.exists(os.path.join(d, f)): return os.path.join(d, f)
    return os.path.join(a.hd, f)

def compose(base, parts, s):
    """parts: list of (array, x, y, overlay) in base pixel units * s"""
    o = np.full(base.shape[:2] + (3,), a.bg, np.float32)
    for p, x, y, ov in parts:
        if ov: continue
        h, w = p.shape[:2]; pa = p[..., 3:] / 255; o[y:y + h, x:x + w] = p[..., :3] * pa + o[y:y + h, x:x + w] * (1 - pa)
    ba = base[..., 3:] / 255; o = base[..., :3] * ba + o * (1 - ba)
    for p, x, y, ov in parts:
        if not ov: continue
        h, w = p.shape[:2]; pa = p[..., 3:] / 255; o[y:y + h, x:x + w] = p[..., :3] * pa + o[y:y + h, x:x + w] * (1 - pa)
    return o

try: font = ImageFont.truetype("/System/Library/Fonts/Supplemental/Arial.ttf", 22)
except OSError: font = ImageFont.load_default()
rows = []
for it in a.items:
    bf, mouth, label = it.split(":", 2); bf = bf if bf.endswith(".png") else bf + ".png"; char = bf.rsplit("_", 1)[0]
    ims = {f: Image.open(os.path.join(a.src, f)).convert("RGBA") for f in os.listdir(a.src) if f.endswith(".png") and f.rsplit("_", 1)[0] == char}
    im = ims[bf]; A = assign(im, holes_of(im), ims, bf)
    sel = []   # (hole, frame file, overlay)
    for h, grp in A.items():
        if not grp: continue
        f = next((p for p in grp if idx(p) == int(mouth)), None) if 2 <= idx(grp[0]) <= 7 else grp[0]
        if f: sel.append((h, f, (id(im), h) in OVERLAY))
    xs = [h[0] for h, _, _ in sel] + [h[0] + h[2] for h, _, _ in sel]; ys = [h[1] for h, _, _ in sel] + [h[1] + h[3] for h, _, _ in sel]
    x0, y0 = max(min(xs) - M, 0), max(min(ys) - M, 0); x1, y1 = min(max(xs) + M, im.width), min(max(ys) + M, im.height)
    B1 = np.asarray(im).astype(np.float32)
    c0 = compose(B1[y0:y1, x0:x1], [(np.asarray(ims[f]).astype(np.float32), h[0] - x0, h[1] - y0, ov) for h, f, ov in sel], 1)
    cols = [cv2.resize(c0, None, fx=S, fy=S, interpolation=cv2.INTER_NEAREST)]
    for dirs in (a.bak.split(","), []):
        Bh = L(pick(bf, dirs))[y0 * S:y1 * S, x0 * S:x1 * S]
        cols.append(compose(Bh, [(L(pick(f, dirs)), (h[0] - x0) * S, (h[1] - y0) * S, ov) for h, f, ov in sel], S))
    rows.append((label, [np.clip(c, 0, 255).astype(np.uint8) for c in cols]))
gap, head = 8, 34
w0 = max(sum(c.shape[1] for c in cs) + 2 * gap for _, cs in rows); sc = min(2.0, a.maxw / w0)
titles = ["Original (4x)", "HD vorher (heute früh)", "HD nachher"]
out = []
for k, (label, cs) in enumerate(rows):
    cs = [cv2.resize(c, None, fx=sc, fy=sc, interpolation=cv2.INTER_NEAREST if sc >= 1 else cv2.INTER_AREA) for c in cs]
    top = head * (2 if k == 0 else 1)
    hh = cs[0].shape[0]; img = Image.new("RGB", (sum(c.shape[1] for c in cs) + 2 * gap, hh + top), (255, 255, 255))
    d = ImageDraw.Draw(img); x = 0
    for t, c in zip(titles, cs):
        if k == 0: d.text((x + 6, 6), t, fill=(0, 0, 0), font=font)
        img.paste(Image.fromarray(c), (x, top)); x += c.shape[1] + gap
    d.text((6, top - head + 6), label, fill=(160, 0, 0), font=font)
    out.append(np.asarray(img)); out.append(np.full((gap, img.width, 3), 255, np.uint8))
W = max(o.shape[1] for o in out); out = [np.pad(o, ((0, 0), (0, W - o.shape[1]), (0, 0)), constant_values=255) for o in out]
Image.fromarray(np.vstack(out[:-1])).save(a.out); print(a.out, out[0].shape[1], "x", sum(o.shape[0] for o in out[:-1]))
