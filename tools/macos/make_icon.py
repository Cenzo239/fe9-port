#!/usr/bin/env python3
"""Draws the app icon of the Path of Radiance Mac port (original artwork, no game assets).

A sword standing in a ring of light on a deep blue rounded square ("radiance"). Pure Python
(no Pillow): writes a 1024x1024 RGBA PNG. Usage: make_icon.py out.png
"""
import math
import struct
import sys
import zlib

S = 1024
BODY = 824                 # macOS icon grid: 824 px body in a 1024 canvas
OFF = (S - BODY) / 2
RAD = 185                  # corner radius
CX, CY = S / 2, S / 2 + 10


def clamp(v, a=0.0, b=1.0):
    return a if v < a else b if v > b else v


def smooth(edge, d):
    """coverage of a shape whose signed distance is d (negative inside), 1 px soft edge"""
    return clamp(0.5 - d / edge)


def rrect_dist(x, y):
    # signed distance to the rounded square body
    qx = abs(x - S / 2) - (BODY / 2 - RAD)
    qy = abs(y - S / 2) - (BODY / 2 - RAD)
    ox, oy = max(qx, 0.0), max(qy, 0.0)
    return math.hypot(ox, oy) + min(max(qx, qy), 0.0) - RAD


def box_dist(x, y, cx, cy, hw, hh):
    qx, qy = abs(x - cx) - hw, abs(y - cy) - hh
    return math.hypot(max(qx, 0.0), max(qy, 0.0)) + min(max(qx, qy), 0.0)


def blade_dist(x, y):
    # blade: from the guard (y 560) up to a point (y 200), half width 34 tapering to 0
    top, base = 205.0, 585.0
    if y < top:
        return math.hypot(x - CX, y - top)
    hw = 34.0 if y > 300 else 34.0 * (y - top) / 95.0
    d = abs(x - CX) - hw
    if y > base:
        d = max(d, y - base)
    return d


def sword(x, y):
    """coverage and shade of the sword (blade, guard, grip, pommel)"""
    parts = [
        (blade_dist(x, y), 0),
        (box_dist(x, y, CX, 600, 150, 20) - 6, 1),       # guard
        (box_dist(x, y, CX, 680, 20, 62) - 4, 2),        # grip
        (math.hypot(x - CX, y - 768) - 32, 1),           # pommel
    ]
    cov, kind = 0.0, -1
    for d, k in parts:
        c = smooth(1.2, d)
        if c > cov:
            cov, kind = c, k
    return cov, kind


def pixel(x, y):
    body = smooth(1.2, rrect_dist(x, y))
    if body <= 0.0:
        return (0, 0, 0, 0)
    # background: deep blue, lighter toward the centre
    r = math.hypot(x - CX, y - CY) / (BODY * 0.75)
    t = clamp(r)
    bg = (24 + (60 - 24) * (1 - t), 30 + (70 - 30) * (1 - t), 70 + (150 - 70) * (1 - t))
    # light ring and rays
    rr = math.hypot(x - CX, y - CY)
    ring = math.exp(-((rr - 250) / 26.0) ** 2)
    ang = math.atan2(y - CY, x - CX)
    rays = (0.5 + 0.5 * math.cos(ang * 16)) ** 6 * clamp(1 - abs(rr - 300) / 220)
    glow = math.exp(-(rr / 230.0) ** 2) * 0.55
    light = clamp(ring * 0.95 + rays * 0.35 + glow)
    gold = (255, 214, 120)
    col = [bg[i] + (gold[i] - bg[i]) * light for i in range(3)]
    # sword
    cov, kind = sword(x, y)
    if cov > 0:
        if kind == 0:   # steel with a central ridge
            k = 1 - clamp(abs(x - CX) / 34.0)
            s = (205 + 50 * k, 215 + 40 * k, 230 + 25 * k)
        elif kind == 1:
            s = (226, 178, 72)
        else:
            s = (92, 52, 40)
        col = [col[i] * (1 - cov) + s[i] * cov for i in range(3)]
    return (int(col[0]), int(col[1]), int(col[2]), int(255 * body))


def main(path):
    rows = []
    for y in range(S):
        row = bytearray([0])
        for x in range(S):
            row.extend(pixel(x + 0.5, y + 0.5))
        rows.append(bytes(row))
    raw = b"".join(rows)

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)

    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", S, S, 8, 6, 0, 0, 0)) + \
        chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b"")
    with open(path, "wb") as f:
        f.write(png)


if __name__ == "__main__":
    main(sys.argv[1])
