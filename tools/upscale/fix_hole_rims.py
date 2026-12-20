"""Close the see-through line around eye/mouth holes of the HD Face/ bases (alpha only, idempotent).
2026-11-23 (Enzo: hard edges between mouth and face, e.g. Anna, prologue bandit): the upscaled base alpha is
not fully opaque just OUTSIDE a part hole (e.g. Anna_1 right/bottom of the mouth hole: 167, 234 instead of 255,
from the alpha upscale). The part frame only covers the hole rect, so the dialogue background shows through
there as a thin dark/grey line along the hole border. Fix: in a band of BAND original px around each real part
hole, every 4x pixel whose original pixel is opaque and more than NEAR px (4x) away from real transparency (silhouette, hair gaps)
gets alpha 255. The holes themselves stay as they are (transparent, see open_face_holes.py); overlay parts and
gaps without a part are not touched. Always computed from BACKUP_DIR (first run copies the bases there).
usage (from upscale/): venv/bin/python scripts/fix_hole_rims.py SRC_DIR OUT_DIR [BACKUP_DIR] [CHAR_PREFIX]"""
import sys, os, shutil, numpy as np, cv2
from PIL import Image
src, out = sys.argv[1:3]; bak = sys.argv[3] if len(sys.argv) > 3 else out + "_bak_rims"
only = sys.argv[4] if len(sys.argv) > 4 else ""
S, BAND, NEAR = 4, 3, 3
code = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "face_ctx.py")).read()
g = {"np": np, "cv2": cv2, "Image": Image}
exec(code[code.index("def holes_of"):code.index("\nfiles = sorted(")], g)
holes_of, assign, OVERLAY = g["holes_of"], g["assign"], g["OVERLAY"]
os.makedirs(bak, exist_ok=True)
files = sorted(f for f in os.listdir(src) if f.endswith(".png") and f.startswith(only))
by_char = {}
for f in files: by_char.setdefault(f.rsplit("_", 1)[0], []).append(f)
n_base = n_hole = 0; px = 0
for char, fs in by_char.items():
    ims = {f: Image.open(os.path.join(src, f)).convert("RGBA") for f in fs}
    for bf, im in ims.items():
        if im.width < 60 and im.height < 60: continue
        if not os.path.exists(os.path.join(out, bf)): continue
        holes = [h for h, grp in assign(im, holes_of(im), ims, bf).items() if grp and (id(im), h) not in OVERLAY]
        if not holes: continue
        a1 = np.asarray(im)[..., 3]; H, W = a1.shape
        inhole = np.zeros((H, W), bool)
        for x, y, w, h in holes: inhole[y:y + h, x:x + w] = True
        real_t = (a1 < 255) & ~inhole                       # real transparency (silhouette, gaps) outside part holes
        band = np.zeros((H, W), bool)
        for x, y, w, h in holes: band[max(y - BAND, 0):y + h + BAND, max(x - BAND, 0):x + w + BAND] = True
        safe = band & ~inhole & (a1 == 255)
        if not safe.any(): continue
        up = lambda b: np.repeat(np.repeat(b, S, 0), S, 1)
        # at 4x keep the model's soft alpha within NEAR px of real transparency (anti-aliased silhouette)
        dist = cv2.distanceTransform((~up(real_t)).astype(np.uint8), cv2.DIST_L2, 3)
        bp = os.path.join(bak, bf)
        if not os.path.exists(bp): shutil.copy2(os.path.join(out, bf), bp)
        hd = np.array(Image.open(bp).convert("RGBA"))
        if hd.shape[:2] != (H * S, W * S): continue
        m = up(safe) & (dist > NEAR)
        px += int((hd[..., 3][m] < 255).sum())
        hd[..., 3][m] = 255
        Image.fromarray(hd, "RGBA").save(os.path.join(out, bf)); n_base += 1; n_hole += len(holes)
print("bases changed", n_base, "holes", n_hole, "pixels made opaque", px, "backup", bak)
