"""Measure the visible seam around every eye/mouth part of the HD Face/ portraits (read only).
For each base, each real part hole (not overlays) and each frame of its group, the HD frame is composited the way
the game shows it (frame in the hole, base drawn over it with its alpha, grey background behind) and the
discontinuity across the hole border is measured: |step across the border| minus the local gradient next to it,
mean and 95th percentile over the border (brightness 0-255). 2026-11-23: also side_max = the largest excess (hd - ref)
of a RUN of WIN border pixels on one side (moving average), so a short clear line on one side (Anna frame 4) is caught
even when the mean over the whole border is small; side = t/b/l/r. The same is measured on a bicubic 4x upscale of the
original composite (ref), so outlines that really cross the border do not count as seams; border stretches next to
transparency in the original (silhouette, hair gaps) are skipped. excess = seam_hd - seam_ref.
Also reports the alpha deficit just outside the hole where the original is opaque (see fix_hole_rims.py).
usage (from upscale/): venv/bin/python scripts/seam_audit.py SRC_DIR OUT_DIR REPORT.tsv [CHAR_PREFIX] [SHEET_DIR]
SHEET_DIR (optional) gets one zoomed crop per (base, hole) with excess > 1.5 for its worst frame: original | HD."""
import sys, os, numpy as np, cv2
from PIL import Image
src, out, rep = sys.argv[1:4]; only = sys.argv[4] if len(sys.argv) > 4 else ""
sheet = sys.argv[5] if len(sys.argv) > 5 else ""
S, M, WIN = 4, 6, 9
SIDES = "tblr"
code = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "face_ctx.py")).read()
g = {"np": np, "cv2": cv2, "Image": Image}
exec(code[code.index("def holes_of"):code.index("\nfiles = sorted(")], g)
holes_of, assign, OVERLAY = g["holes_of"], g["assign"], g["OVERLAY"]

def L(p): return np.asarray(Image.open(p).convert("RGBA")).astype(np.float32)

def comp(base, part, x, y, bg=128.0):
    o = np.full(base.shape[:2] + (3,), bg, np.float32); h, w = part.shape[:2]; pa = part[..., 3:] / 255
    o[y:y + h, x:x + w] = part[..., :3] * pa + o[y:y + h, x:x + w] * (1 - pa)
    ba = base[..., 3:] / 255; return base[..., :3] * ba + o * (1 - ba)

def seam(I, x, y, w, h, ok, sh=0):
    """ok: bool image (same scale as I) of the pixels that count"""
    I = I.mean(-1); v = []; per = {}
    xs, ys = np.arange(x + 2, x + w - 2), np.arange(y + 2, y + h - 2)
    sides = [(lambda d: (y + d, xs)), (lambda d: (y + h - 1 - d, xs)), (lambda d: (ys, x + d)), (lambda d: (ys, x + w - 1 - d))]
    for sn, p in zip(SIDES, sides):
        try:
            i0, i1, i2, o0, o1 = (I[p(d + sh)] for d in (0, 1, 2, -1, -2)); k = ok[p(-1)] & ok[p(-2)]
        except IndexError: continue
        if not k.any(): continue
        e = np.maximum(np.abs(i0 - o0) - 0.5 * (np.abs(i1 - i0) + np.abs(o0 - o1)) - 0.25 * np.abs(i2 - i1), 0)
        v.append(e[k]); per[sn] = (e, k)
    v = np.concatenate(v) if v else np.zeros(1); return float(v.mean()), float(np.percentile(v, 95)), per

def side_max(ph, pr):
    """largest moving-average (WIN px) of hd-ref excess over valid border pixels, and its side"""
    best, bs = 0.0, "-"; kern = np.ones(WIN, np.float32)
    for sn, (eh, k) in ph.items():
        if sn not in pr: continue
        d = (eh - pr[sn][0]) * k; c = np.convolve(k.astype(np.float32), kern, "same")
        m = np.where(c >= WIN * 0.75, np.convolve(d, kern, "same") / np.maximum(c, 1), 0)
        if m.size and m.max() > best: best, bs = float(m.max()), sn
    return best, bs

up = lambda b: np.repeat(np.repeat(b, S, 0), S, 1)
files = sorted(f for f in os.listdir(src) if f.endswith(".png") and f.startswith(only))
by_char = {}
for f in files: by_char.setdefault(f.rsplit("_", 1)[0], []).append(f)
if sheet: os.makedirs(sheet, exist_ok=True)
rows = []
for char, fs in by_char.items():
    ims = {f: Image.open(os.path.join(src, f)).convert("RGBA") for f in fs}
    for bf, im in ims.items():
        if im.width < 60 and im.height < 60: continue
        if not os.path.exists(os.path.join(out, bf)): continue
        A = assign(im, holes_of(im), ims, bf)
        hs = [(h, grp) for h, grp in A.items() if grp and (id(im), h) not in OVERLAY]
        if not hs: continue
        B = L(os.path.join(out, bf)); B1 = np.asarray(im).astype(np.float32); H, W = B1.shape[:2]
        if B.shape[:2] != (H * S, W * S): continue
        for (x, y, w, h), grp in hs:
            x0, y0, x1, y1 = max(x - M, 0), max(y - M, 0), min(x + w + M, W), min(y + h + M, H)
            a1 = B1[y0:y1, x0:x1, 3]; inh = np.zeros(a1.shape, bool); inh[y - y0:y - y0 + h, x - x0:x - x0 + w] = True
            ring = (~inh) & (a1 == 255) & (cv2.dilate(inh.astype(np.uint8), np.ones((5, 5), np.uint8)) > 0)
            ah = B[y0 * S:y1 * S, x0 * S:x1 * S, 3]; r4 = up(ring)
            adef = float((255 - ah[r4]).mean()) if r4.any() else 0.0
            okm = up(cv2.erode(((a1 == 255) | inh).astype(np.uint8), np.ones((3, 3), np.uint8)) > 0) | up(inh)
            worst = None
            for pf in grp:
                if not os.path.exists(os.path.join(out, pf)): continue
                P = L(os.path.join(out, pf)); P1 = np.asarray(ims[pf]).astype(np.float32)
                if P.shape[:2] != (h * S, w * S): continue
                c = comp(B[y0 * S:y1 * S, x0 * S:x1 * S], P, (x - x0) * S, (y - y0) * S)
                c1 = comp(B1[y0:y1, x0:x1], P1, x - x0, y - y0)
                r = cv2.resize(c1, (c.shape[1], c.shape[0]), interpolation=cv2.INTER_CUBIC)
                sh, sr = (seam(z, (x - x0) * S, (y - y0) * S, w * S, h * S, okm) for z in (c, r))
                ex = sh[0] - sr[0]
                # side_max at the VISIBLE transition: the base covers the hole's outermost 4x row (open_face_holes)
                smx, sside = side_max(seam(c.copy(), (x - x0) * S, (y - y0) * S, w * S, h * S, okm, 1)[2],
                                      seam(r.copy(), (x - x0) * S, (y - y0) * S, w * S, h * S, okm, 1)[2])
                rows.append((ex, sh[0], sh[1], sr[0], adef, bf, pf, x, y, w, h, smx, sside))
                if worst is None or ex > worst[0]: worst = (ex, pf, c, c1)
            if sheet and worst and worst[0] > 1.5:
                ex, pf, c, c1 = worst
                n = cv2.resize(c1, (c.shape[1], c.shape[0]), interpolation=cv2.INTER_NEAREST)
                im2 = cv2.resize(np.hstack([n, c]), None, fx=3, fy=3, interpolation=cv2.INTER_NEAREST)
                Image.fromarray(np.clip(im2, 0, 255).astype(np.uint8)).save(os.path.join(sheet, "%06.2f_%s_%s.png" % (ex, bf[:-4], pf[:-4])))
rows.sort(reverse=True)
with open(rep, "w") as f:
    f.write("excess\tseam_hd\tseam_hd_p95\tseam_ref\talpha_deficit\tbase\tpart\tx\ty\tw\th\tside_max\tside\n")
    for r in rows: f.write("%.2f\t%.2f\t%.2f\t%.2f\t%.1f\t%s\t%s\t%d\t%d\t%d\t%d\t%.2f\t%s\n" % r)
ex = np.array([r[0] for r in rows]) if rows else np.zeros(1)
print("frames", len(rows), "excess>3:", int((ex > 3).sum()), "excess>6:", int((ex > 6).sum()),
      "bases with excess>3:", len({r[5] for r in rows if r[0] > 3}),
      "mean alpha deficit", round(float(np.mean([r[4] for r in rows])), 2) if rows else 0,
      "side_max>6:", sum(r[11] > 6 for r in rows), "side_max>10:", sum(r[11] > 10 for r in rows))
