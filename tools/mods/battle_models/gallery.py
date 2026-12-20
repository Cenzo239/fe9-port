#!/usr/bin/env python3
"""Model gallery of the battle models on the map (docs/port/MODS.md "Model gallery").

    gallery.py list FE8Data.bin > gal.txt          every playable unit in all its versions
    gallery.py ctl gal.txt SHOTDIR [opts] > pad.ctl   FE9_PAD_CTL program after a map resume
    gallery.py sheet gal.txt SHOTDIR OUTDIR         contact sheets (Pillow) per unit

A version is a person with a class: the join class, its promotion (the class's counterpart),
and for laguz the transformed class. Every version carries a standard weapon: the iron weapon
of the type the person (else the class) is best at, physical weapons first.
The game side is port/dol-extra/battlemodels.cpp (FE9_BM_GALLERY, bmpage / bmyaw / bmwalk).
"""
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..', '..'))

# the 46 playable units in recruitment order, with their English names
PLAYABLE = [
    ('PID_IKE', 'Ike'), ('PID_TIAMAT', 'Titania'), ('PID_OSCAR', 'Oscar'), ('PID_BOLE', 'Boyd'),
    ('PID_LOFA', 'Rolf'), ('PID_SENERIO', 'Soren'), ('PID_MIST', 'Mist'), ('PID_CHINON', 'Shinon'),
    ('PID_GATRIE', 'Gatrie'), ('PID_KILROY', 'Rhys'), ('PID_WAYU', 'Mia'), ('PID_LETHE', 'Lethe'),
    ('PID_MORDY', 'Mordecai'), ('PID_VOKE', 'Volke'), ('PID_KEVIN', 'Kieran'), ('PID_BROM', 'Brom'),
    ('PID_CHAP', 'Brom'), ('PID_NEPENEE', 'Nephenee'), ('PID_ZIHARK', 'Zihark'), ('PID_SOTHE', 'Sothe'),
    ('PID_JILL', 'Jill'), ('PID_MARCIA', 'Marcia'), ('PID_ERINCIA_QUEEN', 'Elincia'),
    ('PID_MAKAROV', 'Makalov'), ('PID_STELLA', 'Astrid'), ('PID_TOPUCK', 'Tormod'),
    ('PID_MWARIM', 'Muarim'), ('PID_DALAHOWE', 'Devdan'), ('PID_TANIS', 'Tanith'),
    ('PID_RIEUSION', 'Reyson'), ('PID_ELAICE', 'Ilyana'), ('PID_LAY', 'Ranulf'),
    ('PID_VULCI', 'Ulki'), ('PID_JANAFF', 'Janaff'), ('PID_CALILL', 'Calill'),
    ('PID_TAURONEO', 'Tauroneo'), ('PID_SOANVALCKE', 'Stefan'), ('PID_HAAR', 'Haar'),
    ('PID_ULYSSES', 'Bastian'), ('PID_LARGO', 'Largo'), ('PID_GEOFFRAY', 'Geoffrey'),
    ('PID_OLIVER', 'Oliver'), ('PID_NASIR', 'Nasir'), ('PID_ENA', 'Ena'),
    ('PID_TIBARN', 'Tibarn'), ('PID_NAESALA', 'Naesala'), ('PID_GIFFCA', 'Giffca'),
]
NO_PROMOTION = {'PID_SOTHE'}   # Sothe has no promoted animation set and no promotion in PoR
TYPES = ['sword', 'lance', 'axe', 'bow', 'flame', 'thunder', 'wind', 'rod']
PHYSICAL = ['sword', 'lance', 'axe', 'bow']
IRON = {'sword': 'IID_IRONSWORD', 'lance': 'IID_IRONLANCE', 'axe': 'IID_IRONAXE', 'bow': 'IID_IRONBOW',
        'flame': 'IID_FIRE', 'thunder': 'IID_THUNDER', 'wind': 'IID_WIND', 'rod': 'IID_LIVE',
        'knife': 'IID_KNIFE'}
RANK = {'S': 6, 'A': 5, 'B': 4, 'C': 3, 'D': 2, 'E': 1}
JOB_NAMES = {}


def table(fe8, name):
    out = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'formats', 'fe8data.py'), fe8,
                          '--table', name], capture_output=True, text=True, check=True).stdout
    return [json.loads(l) for l in out.splitlines() if l.strip()]


def weapon(person, job):
    jr, pr = job['weapon_ranks'], person['weapon_ranks']
    if job['jid'].startswith(('JID_THIEF', 'JID_ASSASSIN')):
        return IRON['knife']
    for group in (PHYSICAL, TYPES):
        allowed = [t for t in group if jr.get(t, '-') != '-']
        if allowed:
            best = max(allowed, key=lambda t: (RANK.get(pr.get(t, '-'), 0), RANK.get(jr.get(t, '-'), 0), -group.index(t)))
            return IRON[best]
    return '-'


def versions(person, jobs):
    job = jobs[person['job']]
    out = [job]
    word0 = job['runtime']['1c_skill_bits'][0]
    laguz, promoted = word0 & (1 << 8), word0 & (1 << 2)
    cp = jobs.get(job['counterpart'] or '')
    if cp and (laguz or (not promoted and person['pid'] not in NO_PROMOTION)):
        out.append(cp)
    return out


def cmd_list(fe8):
    persons = {p['pid']: p for p in table(fe8, 'persons')}
    jobs = {j['jid']: j for j in table(fe8, 'classes')}
    seen = set()
    for pid, name in PLAYABLE:
        if pid not in persons or pid in seen:
            continue
        seen.add(pid)
        p = persons[pid]
        for j in versions(p, jobs):   # one version per page: one model at a time on the stage
            print('P %s %s' % (pid, name))
            print('E %s %s %s' % (pid, j['jid'], weapon(p, j)))
    print('P _bg')   # empty page: all units out of sight (background for the sheets)


def pages(gal):
    out = []
    for line in open(gal):
        t = line.split()
        if t and t[0] == 'P' and t[1] == '_bg':
            break
        if t and t[0] == 'P':
            out.append({'pid': t[1], 'name': ' '.join(t[2:]) or t[1], 'v': []})
        elif t and t[0] == 'E' and out:
            out[-1]['v'].append(t[1:4])
    return out


YAWS = [0, 45, 90, 135, 180, 225, 270, 315]
# big models drawn smaller on the stage (factor of the ctl scale)
SCALE = [('JID_REDDRAGON', 0.5), ('JID_WHITEDRAGON', 0.5), ('JID_BLACKDRAGON', 0.5), ('JID_LION', 0.7),
         ('JID_TIGER', 0.75), ('JID_CAT', 0.85), ('JID_HAWK', 0.75), ('JID_CROW', 0.75), ('JID_HERON', 0.75),
         ('JID_DRAGONKNIGHT', 0.75), ('JID_DRAGONMASTER', 0.75), ('JID_PEGASUS', 0.75), ('JID_FALCON', 0.75),
         ('JID_SOCIALKNIGHT', 0.8), ('JID_PALADIN', 0.8), ('JID_TIAMAT', 0.8)]


def cmd_ctl(gal, shots, first=0, last=None, walk_frames=(0, 9, 18), scale=2.0, space=3.0, only=None):
    pg = pages(gal)
    last = len(pg) if last is None else min(last, len(pg))
    sel = [int(v) for v in only.split(',')] if only else range(first, last)
    prog = ['bmscale %g' % scale, 'bmspace %g' % space]
    for n in sel:
        tag = '%02d_%s' % (n, pg[n]['name'].lower())
        jid = pg[n]['v'][0][1] if pg[n]['v'] else ''
        k = scale * next((v for pre, v in SCALE if jid.startswith(pre)), 1.0)
        # this page's background first (all units out of sight; textures still streaming in
        # and the light of the moment are the same as in the page's shots)
        prog += ['bmwalk 0', 'bmpage %d' % len(pg), 'settle 30 3000', 'wait 30', 'shot %s/%s_bg.png' % (shots, tag)]
        prog += ['bmscale %g' % k, 'bmpage %d' % n, 'settle 30 3000', 'wait 90']
        for y in YAWS:
            prog += ['bmyaw %d' % y, 'wait 12', 'shot %s/%s_stand_%03d.png' % (shots, tag, y)]
        prog += ['bmwalk 1', 'settle 30 3000', 'wait 60']
        for y in YAWS:
            prog += ['bmyaw %d' % y]
            last_f = 0
            for f in walk_frames:
                prog += ['wait %d' % max(1, f - last_f + (8 if f == walk_frames[0] else 0)),
                         'shot %s/%s_walk%d_%03d.png' % (shots, tag, f, y)]
                last_f = f
        prog += ['mark page%d' % n]
    # the background (every unit out of sight: the empty page after the last) for the sheets;
    # at the end, when the HD textures of the map have all been loaded
    prog += ['bmpage %d' % len(pg), 'settle 30 3000', 'wait 120', 'shot %s/bg.png' % shots]
    print('\n'.join(prog))


YAW_NAMES = {0: 'vorn', 45: 'vorn rechts', 90: 'rechts', 135: 'hinten rechts', 180: 'hinten',
             225: 'hinten links', 270: 'links', 315: 'vorn links'}


def cmd_sheet(gal, shots, outdir, cell=300, stage='0,0,1,1'):
    """one contact sheet per unit: per version the stand and walk frames (rows) from 8 sides
    (columns), cut out by the difference to bg.png (all units out of sight) inside the stage
    rectangle (fractions x0,y0,x1,y1 of the picture: leave out the cursor and the windows)"""
    import glob
    import numpy as np
    from PIL import Image, ImageDraw, ImageFont
    cell = int(cell)
    os.makedirs(outdir, exist_ok=True)
    bg = np.asarray(Image.open(os.path.join(shots, 'bg.png')).convert('RGB')).astype(np.int16)
    H, W = bg.shape[:2]
    st = [float(v) for v in stage.split(',')]
    sx0, sy0, sx1, sy1 = int(st[0] * W), int(st[1] * H), int(st[2] * W), int(st[3] * H)
    try:
        font = ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial.ttf', 22)
        big = ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial Bold.ttf', 34)
    except OSError:
        font = big = ImageFont.load_default()
    pg = pages(gal)
    groups = []
    for n, page in enumerate(pg):
        if groups and groups[-1][0] == page['pid']:
            groups[-1][1].append(n)
        else:
            groups.append((page['pid'], [n]))
    made = []
    for gi, (pid, idx) in enumerate(groups):
        blocks = []
        name = pg[idx[0]]['name']
        for n in idx:
            page = pg[n]
            tag = '%02d_%s' % (n, page['name'].lower())
            files = sorted(f for f in glob.glob(os.path.join(shots, tag + '_*.*')) if not f.endswith('_bg.png'))
            if not files or not page['v']:
                continue
            pbg = os.path.join(shots, tag + '_bg.png')
            bgp = np.asarray(Image.open(pbg).convert('RGB')).astype(np.int16) if os.path.exists(pbg) else bg
            rows = sorted({os.path.basename(f)[len(tag) + 1:].rsplit('_', 1)[0] for f in files},
                          key=lambda r: (r != 'stand', int(r[4:]) if r.startswith('walk') else 0))
            imgs, union = {}, None
            for f in files:
                im = np.asarray(Image.open(f).convert('RGB'))
                if im.shape[:2] != (H, W):
                    continue
                # the model: a strong change (the map's cloud shadows move slowly over the ground
                # and change it a little)
                m = np.abs(im.astype(np.int16) - bgp).sum(axis=2) > 100
                m[:sy0], m[sy1:], m[:, :sx0], m[:, sx1:] = False, False, False, False
                imgs[os.path.basename(f)[len(tag) + 1:].rsplit('.', 1)[0]] = im
                union = m if union is None else union | m
            ys, xs = np.nonzero(union)
            if not len(xs):
                continue
            # the box of all frames, without the last few stray pixels (the cursor's light,
            # the hint window)
            mg = 16
            qx, qy = np.quantile(xs, [0.002, 0.998]), np.quantile(ys, [0.002, 0.998])
            x0, y0 = max(0, int(qx[0]) - mg), max(0, int(qy[0]) - mg)
            x1, y1 = min(W, int(qx[1]) + mg), min(H, int(qy[1]) + mg)
            sc = cell / max(1, y1 - y0)
            cw, ch = int((x1 - x0) * sc), cell
            head = 46
            pid_, jid, iid = page['v'][0]
            blk = Image.new('RGB', (110 + 8 * (cw + 6), head + len(rows) * (ch + 6) + 30), (24, 24, 28))
            d = ImageDraw.Draw(blk)
            d.text((10, 8), '%s   %s   %s' % (name, jid.replace('JID_', ''), iid.replace('IID_', '') if iid != '-' else '(ohne Waffe)'),
                   fill=(240, 240, 240), font=big)
            for c, yaw in enumerate(YAWS):
                d.text((110 + c * (cw + 6), head + len(rows) * (ch + 6) + 2), YAW_NAMES[yaw], fill=(200, 200, 200), font=font)
            for r, row in enumerate(rows):
                label = 'stehen' if row == 'stand' else 'laufen %d' % (r)
                d.text((8, head + r * (ch + 6) + ch // 2 - 12), label, fill=(200, 200, 200), font=font)
                for c, yaw in enumerate(YAWS):
                    key = '%s_%03d' % (row, yaw)
                    if key in imgs:
                        crop = Image.fromarray(imgs[key][y0:y1, x0:x1]).resize((cw, ch), Image.LANCZOS)
                        blk.paste(crop, (110 + c * (cw + 6), head + r * (ch + 6)))
            blocks.append(blk)
        if not blocks:
            continue
        sheet = Image.new('RGB', (max(b.width for b in blocks), sum(b.height for b in blocks)), (24, 24, 28))
        y = 0
        for b in blocks:
            sheet.paste(b, (0, y))
            y += b.height
        out = os.path.join(outdir, '%02d_%s.jpg' % (gi + 1, name.lower()))
        sheet.save(out, quality=90)
        made.append(out)
        print(out, sheet.size)
    return made


def cmd_web(gal, mod, orig, outdir, cell=220, stage='0,0,1,1', quality=82):
    """images for the review page: per version one JPEG with the rows mod/original, standing and
    walking (middle frame), 8 sides; both cut out with the same box, so the sizes compare;
    data.json lists units and versions"""
    import json
    import numpy as np
    from PIL import Image, ImageDraw, ImageFont
    cell, quality = int(cell), int(quality)
    os.makedirs(outdir, exist_ok=True)
    try:
        font = ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial Bold.ttf', 20)
    except OSError:
        font = ImageFont.load_default()
    pg = pages(gal)
    st = [float(v) for v in stage.split(',')]
    units = []
    for n, page in enumerate(pg):
        if not page['v']:
            continue
        tag = '%02d_%s' % (n, page['name'].lower())
        rows = [('Mod', mod, 'stand'), ('Original', orig, 'stand'), ('Mod', mod, 'walk9'), ('Original', orig, 'walk9')]
        imgs, union = {}, None
        for src in (mod, orig):
            pbg = os.path.join(src, tag + '_bg.png')
            if not os.path.exists(pbg):
                continue
            bgp = np.asarray(Image.open(pbg).convert('RGB')).astype(np.int16)
            H, W = bgp.shape[:2]
            sx0, sy0, sx1, sy1 = int(st[0] * W), int(st[1] * H), int(st[2] * W), int(st[3] * H)
            for kind in ('stand', 'walk9'):
                for yaw in YAWS:
                    f = os.path.join(src, '%s_%s_%03d.png' % (tag, kind, yaw))
                    if not os.path.exists(f):
                        continue
                    im = np.asarray(Image.open(f).convert('RGB'))
                    m = np.abs(im.astype(np.int16) - bgp).sum(axis=2) > 100
                    m[:sy0], m[sy1:], m[:, :sx0], m[:, sx1:] = False, False, False, False
                    imgs[(src, kind, yaw)] = im
                    union = m if union is None else union | m
        if union is None or not union.any():
            continue
        ys, xs = np.nonzero(union)
        mg = 12
        qx, qy = np.quantile(xs, [0.002, 0.998]), np.quantile(ys, [0.002, 0.998])
        x0, y0 = max(0, int(qx[0]) - mg), max(0, int(qy[0]) - mg)
        x1, y1 = min(W, int(qx[1]) + mg), min(H, int(qy[1]) + mg)
        sc = cell / max(1, y1 - y0)
        cw = int((x1 - x0) * sc)
        lab = 34
        out = Image.new('RGB', (lab + 8 * (cw + 4), len(rows) * (cell + 4)), (22, 22, 26))
        d = ImageDraw.Draw(out)
        for r, (name, src, kind) in enumerate(rows):
            col = (255, 170, 60) if name == 'Mod' else (120, 190, 255)
            ty = r * (cell + 4)
            d.rectangle([0, ty, lab - 6, ty + cell], fill=col)
            txt = Image.new('RGB', (cell, lab - 6), col)
            ImageDraw.Draw(txt).text((8, 3), ('%s %s' % (name, 'steht' if kind == 'stand' else 'läuft')), fill=(10, 10, 10), font=font)
            out.paste(txt.rotate(90, expand=True), (0, ty))
            for c, yaw in enumerate(YAWS):
                im = imgs.get((src, kind, yaw))
                if im is not None:
                    out.paste(Image.fromarray(im[y0:y1, x0:x1]).resize((cw, cell), Image.LANCZOS), (lab + c * (cw + 4), ty))
        fn = 'v%02d.jpg' % n
        out.save(os.path.join(outdir, fn), quality=quality)
        pid, jid, iid = page['v'][0]
        v = {'id': 'v%02d' % n, 'img': fn, 'job': jid.replace('JID_', ''), 'item': iid.replace('IID_', '') if iid != '-' else ''}
        if units and units[-1]['pid'] == page['pid']:
            units[-1]['v'].append(v)
        else:
            units.append({'pid': page['pid'], 'name': page['name'], 'v': [v]})
        print(fn, out.size)
    json.dump(units, open(os.path.join(outdir, 'data.json'), 'w'), ensure_ascii=False)


if __name__ == '__main__':
    a = sys.argv[1:]
    if a and a[0] == 'list':
        cmd_list(a[1])
    elif a and a[0] == 'ctl':
        kw = {}
        for o in a[3:]:
            k, v = o.split('=')
            kw[k] = int(v) if k in ('first', 'last') else v if k == 'only' else float(v)
        cmd_ctl(a[1], a[2], **kw)
    elif a and a[0] == 'sheet':
        cmd_sheet(a[1], a[2], a[3], **dict(o.split('=') for o in a[4:]))
    elif a and a[0] == 'web':
        cmd_web(a[1], a[2], a[3], a[4], **dict(o.split('=') for o in a[5:]))
    else:
        print(__doc__)
        sys.exit(2)
