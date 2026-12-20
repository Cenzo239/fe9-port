"""Repair upscaled GX intensity textures (I4 / I8) whose colour channel was bled, 2026-12-17.

up_pt.py (before the R = G = B = A check) bled RGB under alpha == 0 for every image. For an
I4 / I8 texture the GPU reads the intensity in R, G, B and A, and the map terrain uses I4 masks
whose colour channel is the blend factor between two ground textures. The bled colour spread the
mask up to 64 source pixels past its edge, with straight cut-offs: a second ground texture (a
"not upscaled" looking patch) with a hard line in the prologue map (zmap/bmap01 texpack 1).

The alpha channel of those outputs is the model's upscale of the intensity without any bleed,
so the repair is R = G = B = A. Writes repaired copies to OUT (same png names, a list in
OUT/fixed.tsv); never touches the inputs.

usage: fix_intensity.py TEXKEYS.tsv OUT PT_DIR [PT_DIR ...] [--prefix zmap/ --prefix zbg/] [--min-dev 2]
"""
import argparse
import os
import numpy as np
from PIL import Image


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("keys"); ap.add_argument("out"); ap.add_argument("dirs", nargs="+")
    ap.add_argument("--prefix", action="append", default=[], help="only sources starting with this (repeatable)")
    ap.add_argument("--min-dev", type=float, default=2.0, help="skip images whose mean |RGB - A| is below this")
    a = ap.parse_args()
    rows = [l.rstrip("\n").split("\t") for l in open(a.keys)][1:]
    os.makedirs(a.out, exist_ok=True)
    done = {}
    for r in rows:
        src, fmt, key, png = r[0], r[4], r[5], r[6]
        if fmt not in ("I4", "I8") or (a.prefix and not src.startswith(tuple(a.prefix))) or png in done:
            continue
        path = next((os.path.join(d, png) for d in a.dirs if os.path.exists(os.path.join(d, png))), None)
        if not path:
            continue
        im = np.asarray(Image.open(path).convert("RGBA")).copy()
        dev = float(np.abs(im[..., :3].astype(int).mean(2) - im[..., 3]).mean())
        if dev < a.min_dev:
            continue
        im[..., 0] = im[..., 1] = im[..., 2] = im[..., 3]
        Image.fromarray(im, "RGBA").save(os.path.join(a.out, png))
        done[png] = (key, src, path, dev)
    with open(os.path.join(a.out, "fixed.tsv"), "w") as f:
        f.write("png\tkey\tsource\tfrom\tmean_dev\n")
        for png, (key, src, path, dev) in sorted(done.items()):
            f.write("%s\t%s\t%s\t%s\t%.1f\n" % (png, key, src, path, dev))
    print(len(done), "images repaired ->", a.out)


if __name__ == "__main__":
    main()
