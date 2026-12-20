"""Pixel-art 4x upscale for small icon sheets (window/icon*.cms), 2026-12-09.

DAT (the general model) keeps the pixel staircases of 18-24 px icons, so they still look
pixelated in game. This uses ffmpeg's xBR/hqx filters instead (edge-directed pixel-art
scalers, no download needed):
  RGB:   transparent pixels are bled from opaque neighbours first (bleed.py), then FILTER=4
  alpha: alpha as grey image through the same filter (keeps the smoothed outline in step)

usage: venv/bin/python scripts/pixelart_up.py IN.png OUT.png [xbr|hqx]
"""
import os, subprocess, sys, tempfile
import numpy as np
from PIL import Image

def bleed(a):
    """RGB under alpha==0 from nearest opaque neighbours (iterative 4-neighbour dilation)."""
    rgb = a[..., :3].astype(np.float64); known = a[..., 3] > 0
    if known.all() or not known.any(): return a[..., :3]
    rgb[~known] = 0
    for _ in range(64):
        if known.all(): break
        s = np.zeros_like(rgb); n = np.zeros(known.shape)
        for dy, dx in ((0, 1), (0, -1), (1, 0), (-1, 0)):
            k = np.roll(known, (dy, dx), (0, 1)); v = np.roll(rgb, (dy, dx), (0, 1))
            if dy == 1: k[0] = False
            if dy == -1: k[-1] = False
            if dx == 1: k[:, 0] = False
            if dx == -1: k[:, -1] = False
            s += v * k[..., None]; n += k
        new = (~known) & (n > 0)
        rgb[new] = s[new] / n[new][:, None]; known = known | new
    return np.clip(rgb + 0.5, 0, 255).astype(np.uint8)

def ff(img, filt):
    with tempfile.TemporaryDirectory() as d:
        i, o = os.path.join(d, "i.png"), os.path.join(d, "o.png")
        img.save(i)
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", i, "-vf", filt,
                        "-pix_fmt", "rgb24", o], check=True)
        return Image.open(o).convert("RGB")

def up(src, filt="xbr"):
    a = np.asarray(Image.open(src).convert("RGBA"))
    f = f"{filt}=4"
    rgb = ff(Image.fromarray(bleed(a)), f)
    al = ff(Image.fromarray(np.repeat(a[..., 3:4], 3, 2)), f)
    out = np.dstack([np.asarray(rgb), np.asarray(al)[..., 0]])
    return Image.fromarray(out, "RGBA")

if __name__ == "__main__":
    src, dst = sys.argv[1:3]; filt = sys.argv[3] if len(sys.argv) > 3 else "xbr"
    up(src, filt).save(dst)
