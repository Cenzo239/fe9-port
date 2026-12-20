"""Post-fix for Face/ results of face_ctx.py (no re-upscaling needed).
Bugs fixed (Enzo, 2026-11-16, screenshot b_shot_10500: box around Micaiah's eye, background rectangles on Edward):
 1. face_ctx re-punched EVERY interior transparent component as its full bounding rectangle. Components without a
    part (real gaps, e.g. between Edward's arm and body) are irregular -> opaque body pixels got erased.
    Fix: in those rects restore alpha from the original (4x bicubic) and only keep alpha 0 in real part holes.
 2. Part frames had upscaled alpha < 255 at their edges (background shows through) and a slightly different tone than
    the base around them (upscaled in a small context crop). Fix: part alpha = original alpha (nearest 4x); the default
    frame (first of its group) is cut from the HD base itself (the base was upscaled with it filled in -> identical);
    other frames get the tone offset of their border ring removed and their edges feathered into the default frame.
usage (from upscale/): venv/bin/python scripts/fix_face_parts.py SRC_DIR OUT_DIR [BACKUP_DIR]
  SRC_DIR = original-resolution Face PNGs, OUT_DIR = face_ctx output (fixed in place; touched files backed up first)."""
import sys, os, json, shutil, numpy as np, cv2
from PIL import Image
src, out = sys.argv[1:3]; bak = sys.argv[3] if len(sys.argv) > 3 else out + "_bak_fix"
S, FEATHER, RING = 4, 8, 4
code = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "face_ctx.py")).read()
g = {"np": np, "cv2": cv2, "Image": Image}
exec(code[code.index("def holes_of"):code.index("\nfiles = sorted(")], g)   # holes_of, groups_of, edge_cost, assign
holes_of, assign = g["holes_of"], g["assign"]
os.makedirs(bak, exist_ok=True)
def backup(f):
    if not os.path.exists(os.path.join(bak, f)): shutil.copy2(os.path.join(out, f), os.path.join(bak, f))
def load(d, f): return np.asarray(Image.open(os.path.join(d, f)).convert("RGBA")).astype(np.float32)
def save(a, f): Image.fromarray(np.clip(a + 0.5, 0, 255).astype(np.uint8), "RGBA").save(os.path.join(out, f))
def up_alpha(a1, nearest=True):
    return np.asarray(Image.fromarray(a1.astype(np.uint8)).resize((a1.shape[1] * S, a1.shape[0] * S), Image.NEAREST if nearest else Image.BICUBIC)).astype(np.float32)

files = sorted(f for f in os.listdir(src) if f.endswith(".png"))
by_char = {}
for f in files: by_char.setdefault(f.rsplit("_", 1)[0], []).append(f)
done_parts = set(); n_base = n_part = 0
for char, fs in by_char.items():
    ims = {f: Image.open(os.path.join(src, f)).convert("RGBA") for f in fs}
    bases = [(f, holes_of(im)) for f, im in ims.items()]
    bases = sorted([b for b in bases if b[1] or ims[b[0]].width >= 60 or ims[b[0]].height >= 60], key=lambda b: -ims[b[0]].width * ims[b[0]].height)  # biggest base = reference
    for bf, hs in bases:
        if not os.path.exists(os.path.join(out, bf)): continue
        A = assign(ims[bf], hs, ims, bf)
        base = load(out, bf); a1 = np.asarray(ims[bf])[..., 3].astype(np.float32); abic = up_alpha(a1, False)
        for (x, y, w, h), grp in A.items():
            sl = (slice(y * S, (y + h) * S), slice(x * S, (x + w) * S))
            if grp and (id(ims[bf]), (x, y, w, h)) in g["OVERLAY"]: continue   # overlay on the opaque face: base untouched
            if grp: base[sl + (3,)] = 255                   # real part hole: keep the default frame opaque in the base (the game draws the part on top; a punched hole gives a filtered see-through rim)
            else: base[sl + (3,)] = abic[sl]                # gap without part: original alpha shape, not a rectangle
        backup(bf); save(base, bf); n_base += 1
        for (x, y, w, h), grp in A.items():
            if not grp: continue
            ref = base[y * S:(y + h) * S, x * S:(x + w) * S, :3]          # HD pixels of the default frame
            yy, xx = np.mgrid[0:h * S, 0:w * S]
            dist = np.minimum.reduce([yy, xx, h * S - 1 - yy, w * S - 1 - xx]).astype(np.float32)
            ring = dist < RING; wgt = np.clip(dist / FEATHER, 0, 1)[..., None]
            for k, pf in enumerate(grp):
                if pf in done_parts or not os.path.exists(os.path.join(out, pf)): continue
                p = load(out, pf)
                if p.shape[:2] != ref.shape[:2]: continue
                if k == 0 and (id(ims[bf]), (x, y, w, h)) not in g["OVERLAY"]: rgb = ref.copy()
                else:
                    rm = ring & (up_alpha(np.asarray(ims[pf])[..., 3].astype(np.float32)) > 0)
                    rgb = p[..., :3] - ((p[..., :3][rm] - ref[rm]).mean(0) if rm.any() else 0)   # remove tone offset
                    rgb = wgt * rgb + (1 - wgt) * ref                                 # feather edges into the base
                    if (id(ims[bf]), (x, y, w, h)) in g["OVERLAY"]:                 # overlay: only where the part has pixels
                        pa = up_alpha(np.asarray(ims[pf])[..., 3].astype(np.float32))[..., None] > 0
                        rgb = np.where(pa, rgb, p[..., :3])
                al = up_alpha(np.asarray(ims[pf])[..., 3].astype(np.float32))
                backup(pf); save(np.dstack([rgb, al]), pf); done_parts.add(pf); n_part += 1
print("bases", n_base, "parts", n_part, "backup", bak)
