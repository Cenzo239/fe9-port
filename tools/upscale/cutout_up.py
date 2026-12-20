"""4x upscale for small alpha-cutout sprites (map foliage: flower and tree leaf sheets), 2026-12-17.

The general model (DAT, up_pt.py) turns the 2-4 px pixel blobs of these sheets into hard
crosses / high-contrast "worm" noise, and upscales the 1-bit alpha to a jagged mask. The map
draws them with an alpha test (GX alpha compare >= 128, no blending), so in game the original
looked like soft round blobs: bilinear-filtered alpha cut at 0.5.

This keeps that look at 4x:
  RGB:   bleed under transparent pixels (no dark fringes), bicubic 4x; with --model PNG
         (the up_pt.py output) and --mix W, W * model + (1 - W) * bicubic
  alpha: bicubic 4x of the original alpha (the contour the GPU's bilinear filter gave), then a
         small Gaussian (sigma in output pixels) so the 0.5 contour is smooth, not stair-stepped

usage: cutout_up.py IN.png OUT.png [--model PT.png --mix 0.35] [--sigma 1.2] [--scale 4]
"""
import argparse
import numpy as np
from PIL import Image


def bleed(rgb, known):
    """RGB under alpha==0 from opaque neighbours (iterative 4-neighbour dilation, no wrap)."""
    rgb = rgb.astype(np.float64).copy()
    if known.all() or not known.any():
        return rgb
    rgb[~known] = 0
    for _ in range(256):
        if known.all():
            break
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
    return rgb


def resize_f(ch, w, h):
    """bicubic resize of one float channel (PIL mode F)"""
    return np.asarray(Image.fromarray(ch.astype(np.float32), "F").resize((w, h), Image.BICUBIC))


def gauss(ch, sigma):
    if sigma <= 0:
        return ch
    r = int(np.ceil(sigma * 3)); x = np.arange(-r, r + 1); k = np.exp(-x * x / (2 * sigma * sigma)); k /= k.sum()
    p = np.pad(ch, r, mode="edge")
    p = sum(k[i] * p[:, i:i + ch.shape[1]] for i in range(len(k)))
    return sum(k[i] * p[i:i + ch.shape[0], :] for i in range(len(k)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src"); ap.add_argument("dst")
    ap.add_argument("--model", help="the DAT 4x output of the same image (up_pt.py)")
    ap.add_argument("--mix", type=float, default=0.0, help="share of the model RGB (0 = bicubic only)")
    ap.add_argument("--sigma", type=float, default=1.2, help="alpha smoothing, output pixels")
    ap.add_argument("--scale", type=int, default=4)
    a = ap.parse_args()
    im = np.asarray(Image.open(a.src).convert("RGBA")).astype(np.float64)
    h, w = im.shape[:2]; W, H = w * a.scale, h * a.scale
    rgb = bleed(im[..., :3], im[..., 3] > 0)
    up = np.dstack([resize_f(rgb[..., c], W, H) for c in range(3)])
    if a.model and a.mix > 0:
        m = np.asarray(Image.open(a.model).convert("RGBA")).astype(np.float64)[..., :3]
        if m.shape[:2] != (H, W):
            raise SystemExit("model image is %dx%d, expected %dx%d" % (m.shape[1], m.shape[0], W, H))
        up = a.mix * m + (1 - a.mix) * up
    al = gauss(resize_f(im[..., 3], W, H), a.sigma)
    out = np.dstack([np.clip(up, 0, 255), np.clip(al, 0, 255)])
    Image.fromarray((out + 0.5).astype(np.uint8), "RGBA").save(a.dst)


if __name__ == "__main__":
    main()
