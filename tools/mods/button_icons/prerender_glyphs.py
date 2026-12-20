#!/usr/bin/env python3
"""Pre-render the Kenney "Input Prompts" glyphs the button-icons mod uses (styles.tsv) and this
mod's own glyphs (glyphs/*.svg) to PNG, for packages: build_button_icons.py --kenney OUT then
needs no swiftc and no SVG renderer, only Pillow (the app's mod builder, docs/port/RELEASE.md).

    prerender_glyphs.py --kenney KENNEY_DIR --out OUT [--size 512]

OUT/<Kenney set>/<name>.png and OUT/own/<name>.png, each fitted into SIZE x SIZE (longer side
SIZE, transparent), plus LICENSE.txt (Kenney's CC0 license). macOS: svg2png.swift (AppKit);
elsewhere rsvg-convert (librsvg) or resvg.
"""
import argparse
import os
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from build_button_icons import KENNEY_SET, STYLES, read_tsv  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--kenney', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--size', type=int, default=512)
    a = ap.parse_args()
    tmp = tempfile.mkdtemp(prefix='fe9-svg2png-')
    if sys.platform == 'darwin':
        tool = os.path.join(tmp, 'svg2png')
        subprocess.run(['swiftc', '-O', os.path.join(HERE, 'svg2png.swift'), '-o', tool], check=True)
        render = lambda svg, png, n: subprocess.run([tool, svg, png, str(n)], check=True)  # noqa: E731
    elif shutil.which('rsvg-convert'):
        # -a: keep the aspect ratio, fit into n x n (longer side n), as svg2png
        render = lambda svg, png, n: subprocess.run(['rsvg-convert', '-a', '-w', str(n), '-h', str(n), '-b', 'none',
                                                     '-o', png, svg], check=True)  # noqa: E731
    elif shutil.which('resvg'):
        def render(svg, png, n):
            out = subprocess.run(['resvg', '--query-all', svg], capture_output=True, text=True).stdout
            w, h = (float(x) for x in out.splitlines()[0].split(',')[3:5]) if out else (1, 1)
            subprocess.run(['resvg', '-w' if w >= h else '-h', str(n), svg, png], check=True)
    else:
        sys.exit('no SVG renderer: needs swiftc (macOS), rsvg-convert or resvg')
    want = set()
    for p in read_tsv('styles.tsv', 4):
        for style, names in zip(STYLES, p[1:4]):
            for n in names.split('+'):
                if n:
                    want.add(('own', n[4:], os.path.join(HERE, 'glyphs', n[4:] + '.svg')) if n.startswith('own:') else
                             (KENNEY_SET[style], n, os.path.join(a.kenney, KENNEY_SET[style], 'Vector', n + '.svg')))
    for d, n, svg in sorted(want):
        if not os.path.isfile(svg):
            sys.exit('missing %s' % svg)
        os.makedirs(os.path.join(a.out, d), exist_ok=True)
        render(svg, os.path.join(a.out, d, n + '.png'), a.size)
    lic = os.path.join(a.kenney, 'License.txt')
    shutil.copy(lic if os.path.isfile(lic) else os.path.join(HERE, 'LICENSE.txt'), os.path.join(a.out, 'LICENSE.txt'))
    shutil.rmtree(tmp, ignore_errors=True)
    print('%d glyphs -> %s' % (len(want), a.out))


if __name__ == '__main__':
    main()
