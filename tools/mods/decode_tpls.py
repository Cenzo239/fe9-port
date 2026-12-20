#!/usr/bin/env python3
"""Decodes TPL files of an extracted disc to PNG (names as texkeys.py's png column: the path with
"/" -> "_", "_<index>.png"; written with and without the extension, since texkeys keeps it only
where two files share a stem). Used by build_all.py for the button-icons step.

    decode_tpls.py FILES_DIR OUTDIR PATH...
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'formats'))
import tpl  # noqa: E402


def main(argv):
    files, out, paths = argv[0], argv[1], argv[2:]
    for p in paths:
        t = tpl.TPL.from_file(os.path.join(files, *p.split('/')))
        stem = p.replace('/', '_').replace(':', '_')
        tpl.export(t, out, stem)
        tpl.export(t, out, os.path.splitext(stem)[0])
    print('decoded %d file(s) to %s' % (len(paths), out))


if __name__ == '__main__':
    main(sys.argv[1:])
