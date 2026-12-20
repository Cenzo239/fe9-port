"""Remove the remaining brightness/colour step at the rectangle border of Face/ part frames (RGB only).
2026-11-23 (Enzo: Anna closed mouth, thin light line along the mouth rectangle): non-default frames carry a small tone
offset against the base right at the hole border (base rim is only 1 px, open_face_holes RIM=0/FADE=1), visible as a
light/dark line along the rectangle. For every real part frame (face_ctx assign, non-overlay) except the default frame
(first of the group, cut from the base), with the biggest base using that group as reference (like fix_face_parts):
- the base is opaque in the hole's outermost 4x row (open_face_holes), so the visible step is base (row -1, 0) vs frame
  (rows 1, 2); per side, per 4x border pixel: delta = [mean(base, 2 px just outside) - mean(frame, 2 px just inside)] minus the same
  difference on a bicubic 4x upscale of the ORIGINAL composite (so real shading gradients and lines are kept), only where the
  base outside is opaque, the frame is opaque and the ORIGINAL frame/base are continuous there (1x mean |diff| < CONT,
  so outlines that really cross the border are kept); delta smoothed along the border (gaussian SIG px, normalised
  over valid pixels) and faded out next to invalid stretches;
- added to the frame with weight 1 at the border falling linearly to 0 at DEPTH px inside; corners: deltas weighted
  by their side weight, normalised, times the largest side weight.
Alpha untouched, bases untouched. Always computed from BACKUP_DIR (first run copies there) -> idempotent.
Pipeline order (Face/): face_ctx -> fix_face_parts -> open_face_holes -> refeather_face_parts -> fix_hole_rims ->
smooth_part_silhouette -> match_part_borders (this one runs LAST).
usage (from upscale/): venv/bin/python scripts/match_part_borders.py SRC_DIR OUT_DIR [BACKUP_DIR]"""
import sys, os, shutil, numpy as np, cv2
from PIL import Image
src, out = sys.argv[1:3]; bak = sys.argv[3] if len(sys.argv) > 3 else "work/pt/Face_bak_borders"
S, CONT, SIG, DEPTH, BW, E = 4, 24.0, 3.0, 6.0, 2, 1   # E: base covers the hole's outermost 4x row (open_face_holes rim)
code = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "face_ctx.py")).read()
g = {"np": np, "cv2": cv2, "Image": Image}
exec(code[code.index("def holes_of"):code.index("\nfiles = sorted(")], g)
holes_of, assign, OVERLAY = g["holes_of"], g["assign"], g["OVERLAY"]
os.makedirs(bak, exist_ok=True)

def gauss1d(v, s):   # along axis 0, v: (n, ...) float
    r = int(3 * s + 0.5); k = np.exp(-0.5 * (np.arange(-r, r + 1) / s) ** 2); k /= k.sum()
    pad = np.pad(v, [(r, r)] + [(0, 0)] * (v.ndim - 1))
    return np.stack([np.tensordot(k, pad[i:i + 2 * r + 1], axes=(0, 0)) for i in range(v.shape[0])])

def side_delta(P, B, P1, B1, R, x, y, w, h, side):
    """delta (n, 3) and coverage (n,) along one side of the hole, n = border length at 4x"""
    H4, W4 = B.shape[:2]; H1, W1 = B1.shape[:2]
    if side in ("t", "b"):
        n = w * S
        if side == "t":
            oy = y * S - BW + E; iy = E; o1 = y - 1; i1 = 0
        else:
            oy = (y + h) * S - E; iy = h * S - BW - E; o1 = y + h; i1 = h - 1
        if oy < 0 or oy + BW > H4 or o1 < 0 or o1 >= H1: return None
        out_ = B[oy:oy + BW, x * S:(x + w) * S]; in_ = P[iy:iy + BW]
        ro = R[oy:oy + BW, x * S:(x + w) * S]; ri = R[y * S + iy:y * S + iy + BW, x * S:(x + w) * S]
        po, pi = B1[o1, x:x + w], P1[i1]
        out_ = out_.transpose(1, 0, 2); in_ = in_.transpose(1, 0, 2); ro = ro.transpose(1, 0, 2); ri = ri.transpose(1, 0, 2)
    else:
        n = h * S
        if side == "l":
            ox = x * S - BW + E; ix = E; o1 = x - 1; i1 = 0
        else:
            ox = (x + w) * S - E; ix = w * S - BW - E; o1 = x + w; i1 = w - 1
        if ox < 0 or ox + BW > W4 or o1 < 0 or o1 >= W1: return None
        out_ = B[y * S:(y + h) * S, ox:ox + BW]; in_ = P[:, ix:ix + BW]
        ro = R[y * S:(y + h) * S, ox:ox + BW]; ri = R[y * S:(y + h) * S, x * S + ix:x * S + ix + BW]
        po, pi = B1[y:y + h, o1], P1[:, i1]
    # out_, in_: (n, BW, 4)
    ok1 = (po[:, 3] == 255) & (pi[:, 3] == 255) & (np.abs(po[:, :3] - pi[:, :3]).mean(-1) < CONT)
    ok = np.repeat(ok1, S) & (out_[..., 3].min(1) >= 250) & (in_[..., 3].min(1) >= 250)
    d = (out_[..., :3].mean(1) - in_[..., :3].mean(1)) - (ro.mean(1) - ri.mean(1))
    okf = ok.astype(np.float32)
    num = gauss1d(d * okf[:, None], SIG); den = gauss1d(okf, SIG)
    ds = np.where(den[:, None] > 1e-3, num / np.maximum(den[:, None], 1e-3), 0)
    cov = np.clip(den / gauss1d(np.ones(n, np.float32), SIG), 0, 1) * (den > 0.3)   # fade out near invalid stretches
    return ds * cov[:, None]

files = sorted(f for f in os.listdir(src) if f.endswith(".png"))
by_char = {}
for f in files: by_char.setdefault(f.rsplit("_", 1)[0], []).append(f)
done = set(); n_part = 0; maxd = []
for char, fs in by_char.items():
    ims = {f: Image.open(os.path.join(src, f)).convert("RGBA") for f in fs}
    bases = sorted([f for f, im in ims.items() if im.width >= 60 or im.height >= 60], key=lambda f: -ims[f].width * ims[f].height)
    for bf in bases:
        im = ims[bf]
        if not os.path.exists(os.path.join(out, bf)): continue
        holes = [(h, grp) for h, grp in assign(im, holes_of(im), ims, bf).items() if grp and (id(im), h) not in OVERLAY]
        if not holes: continue
        B = np.asarray(Image.open(os.path.join(out, bf)).convert("RGBA")).astype(np.float32)
        B1 = np.asarray(im).astype(np.float32)
        if B.shape[:2] != (im.height * S, im.width * S): continue
        for (x, y, w, h), grp in holes:
            for pf in grp[1:]:
                if pf in done or not os.path.exists(os.path.join(out, pf)): continue
                bp = os.path.join(bak, pf)
                if not os.path.exists(bp): shutil.copy2(os.path.join(out, pf), bp)
                P = np.asarray(Image.open(bp).convert("RGBA")).astype(np.float32)
                P1 = np.asarray(ims[pf]).astype(np.float32)
                if P.shape[:2] != (h * S, w * S) or P1.shape[:2] != (h, w): continue
                C1 = B1[..., :3].copy(); C1[y:y + h, x:x + w] = P1[..., :3]   # original composite (border: both opaque)
                R = cv2.resize(C1, (C1.shape[1] * S, C1.shape[0] * S), interpolation=cv2.INTER_CUBIC)
                yy, xx = np.mgrid[0:h * S, 0:w * S].astype(np.float32)
                acc = np.zeros((h * S, w * S, 3), np.float32); wsum = np.zeros((h * S, w * S), np.float32)
                wmax = np.zeros((h * S, w * S), np.float32)
                for side, dist in (("t", yy), ("b", h * S - 1 - yy), ("l", xx), ("r", w * S - 1 - xx)):
                    ds = side_delta(P, B, P1, B1, R, x, y, w, h, side)
                    if ds is None: continue
                    wt = np.clip(1 - (dist - E) / DEPTH, 0, 1)
                    full = ds[None, :, :] if side in ("t", "b") else ds[:, None, :]
                    acc += wt[..., None] * full; wsum += wt; wmax = np.maximum(wmax, wt)
                    maxd.append(float(np.abs(ds).max()) if ds.size else 0.0)
                corr = np.where(wsum[..., None] > 0, acc / np.maximum(wsum[..., None], 1e-6), 0) * wmax[..., None]
                res = P.copy(); res[..., :3] = np.clip(P[..., :3] + corr, 0, 255)
                Image.fromarray((res + 0.5).astype(np.uint8), "RGBA").save(os.path.join(out, pf))
                done.add(pf); n_part += 1
md = np.array(maxd) if maxd else np.zeros(1)
print("parts changed", n_part, "sides >4:", int((md > 4).sum()), ">10:", int((md > 10).sum()), "backup", bak)
