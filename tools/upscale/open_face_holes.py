"""Re-open the eye/mouth holes in the HD Face/ bases (alpha only, idempotent).
2026-11-18 (Enzo: mouths always open): fix_face_parts.py left the base OPAQUE in every part hole, filled with the
default frame (mouth frame 2 = open, eye frame 8 = open), assuming the game draws the parts on top. In game the part
shows only THROUGH the base's hole (original-texture shot: Leonardo's mouth closed; HD shot: Edward's mouth open while
Micaiah talks), so the opaque HD base hid every other frame: mouths always open, no blinking.
Fix: inside each part hole the base alpha is opaque only in a thin rim (RIM px at 4x, where every HD frame is already
feathered to the default frame by fix_face_parts.py) and fades to 0 over FADE px; the rest of the hole is transparent
again. Works whether the game draws parts behind or on top. Overlay parts (beards, single eyes) are not touched.
usage (from upscale/): venv/bin/python scripts/open_face_holes.py SRC_DIR OUT_DIR [BACKUP_DIR]
  SRC_DIR = original-resolution Face PNGs, OUT_DIR = HD Face PNGs (changed in place; bases backed up first)."""
import sys, os, shutil, numpy as np, cv2
from PIL import Image
src, out = sys.argv[1:3]; bak = sys.argv[3] if len(sys.argv) > 3 else out + "_bak_holes"
S, RIM, FADE = 4, 0, 1   # RIM 0 again (2026-11-25): with RIM -1 4x MSAA showed seams; ring_face_parts.py keeps the parts off the rim
code = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "face_ctx.py")).read()
g = {"np": np, "cv2": cv2, "Image": Image}
exec(code[code.index("def holes_of"):code.index("\nfiles = sorted(")], g)   # holes_of, groups_of, edge_cost, assign
holes_of, assign, OVERLAY = g["holes_of"], g["assign"], g["OVERLAY"]
os.makedirs(bak, exist_ok=True)
files = sorted(f for f in os.listdir(src) if f.endswith(".png"))
by_char = {}
for f in files: by_char.setdefault(f.rsplit("_", 1)[0], []).append(f)
n_base = n_hole = 0
for char, fs in by_char.items():
    ims = {f: Image.open(os.path.join(src, f)).convert("RGBA") for f in fs}
    for bf, im in ims.items():
        if im.width < 60 and im.height < 60: continue
        if not os.path.exists(os.path.join(out, bf)): continue
        A = assign(im, holes_of(im), ims, bf)
        holes = [(h, grp) for h, grp in A.items() if grp and (id(im), h) not in OVERLAY]
        if not holes: continue
        hd = Image.open(os.path.join(out, bf)).convert("RGBA")
        if hd.size != (im.width * S, im.height * S): continue
        a = np.array(hd); changed = False
        for (x, y, w, h), grp in holes:
            yy, xx = np.mgrid[0:h * S, 0:w * S]
            dist = np.minimum.reduce([yy, xx, h * S - 1 - yy, w * S - 1 - xx]).astype(np.float32)
            rim = np.clip(1 - (dist - RIM) / FADE, 0, 1) * 255
            # where the part itself is transparent (hole joined to a hair gap) the base stays transparent too
            pa = np.asarray(ims[grp[0]])[..., 3]
            pa = np.asarray(Image.fromarray(pa).resize((w * S, h * S), Image.NEAREST)) > 0
            new = np.where(pa, rim, 0).astype(np.uint8)
            sl = (slice(y * S, (y + h) * S), slice(x * S, (x + w) * S), 3)
            if not np.array_equal(a[sl], new): a[sl] = new; changed = True
            n_hole += 1
        if changed:
            if not os.path.exists(os.path.join(bak, bf)): shutil.copy2(os.path.join(out, bf), os.path.join(bak, bf))
            Image.fromarray(a, "RGBA").save(os.path.join(out, bf)); n_base += 1
print("bases changed", n_base, "holes", n_hole, "backup", bak)
