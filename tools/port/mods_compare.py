#!/usr/bin/env python3
"""mods_compare.py [-j N] [SAVE ...]: the battle models must not change the game.

Loads natural suspend saves with the mod off and on, ends the turn twice with a fixed random seed and
compares every unit record (place, HP, items with the equip bit, status, experience) and the random
numbers of the game at the start and after each enemy phase. No blind presses: an A press that lands on one side only
changes the game by itself (late_enemy toggled Ike's weapon that way).

  FE9_REGRESS_BIN      the port (default as regress.py)
  FE9_REGRESS_NATURAL  the saves
  FE9_MODS_DIR         folder with battle-models (needed; without it both sides would be the same)
Exit code 1: a difference, or a run that did not finish."""
import os, struct, sys
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import regress as R

UNITS, SIZE, COUNT = 0x2B14E4, 0x280, 159
FIRST = 0x188                      # before it: the map actor (model, animation), which the mod replaces
RNG = (0x367150, 0x367158)          # not the word at 0x367158: rain, snow and sparks draw it per frame, it varies without mods too
SAVES = ['ch02_t6_suspend', 'ch09_t9_suspend', 'ch10_t10_suspend', 'ch11_t8_suspend', 'ch12_t6_suspend',
         'ch16_t12_suspend', 'ch17b_t8_suspend', 'ch17d_t13_suspend', 'ch18_t7_suspend',
         'ch19_t6_suspend', 'ch20c_t13_suspend', 'ch26_suspend_t9', 'ch27_suspend_t12', 'ch28_suspend_t5',
         'ch29_suspend_t5']
STEPS = ('start', 'turn1', 'turn2')


def text(m, p):
    """the string at game address p, or None"""
    p -= 0x80000000
    if not 0 < p < len(m) - 64:
        return None
    s = m[p:p + 64].split(b'\0')[0]
    return s.decode('ascii') if len(s) > 2 and all(32 < c < 127 for c in s) else None


def word(m, o):
    """a word of a record; an address counts as the name of what it points to: the heap may lie elsewhere"""
    v = struct.unpack_from('<I', m, o)[0]
    if 0x80000000 < v < 0x80000000 + len(m) - 8:
        n = text(m, v) or text(m, struct.unpack_from('<I', m, v - 0x80000000)[0]) \
            or text(m, struct.unpack_from('<I', m, v - 0x80000000 + 4)[0])
        return n or 'address'
    return '%08x' % v


def state(m):
    r = {}
    for u in range(COUNT):
        o = UNITS + u * SIZE
        for k in range(FIRST, SIZE, 4):
            r['unit %d +%03X' % (u + 1, k)] = word(m, o + k)
    for o in range(RNG[0], RNG[1], 4):
        r['random %X' % o] = '%08x' % struct.unpack_from('<I', m, o)[0]
    return r


def run(save, on):
    tag = '_mc_%s_%s' % (save, 'on' if on else 'off')
    d = os.path.join(R.OUT, 'mods_compare' + tag)
    dump = lambda s: os.path.join(d, s + '.mem')
    ctl = R.BOOT_TO_FILEMENU[:-3] + ['a', 'settle 60', 'wait 200', 'a', 'settle 240 3000', 'wait 300', 'mapidle 60 15000 b',
                                     'mark onmap', 'memdump ' + dump('start')]
    for t in STEPS[1:]:
        ctl += ['mapidle 30', 'z', 'mapstate 15', 'up', 'wait 20', 'a', 'phase 0 15000 b', 'mapidle 60 15000 b',
                'memdump ' + dump(t)]
    sc = dict(desc='', natural=save, nocompare=True, timeout=600, ctl=ctl + ['mark ens', 'quit'],
              env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0',
                   'FE9_RNG_SEED': '1', 'FE9_MODS': 'on' if on else 'off', 'FE9_TRACE_BM': '1'}, need=[r'mark onmap', r'mark ens'])
    res = R.run_scenario('mods_compare', sc, False, tag)
    states = []
    for s in STEPS:
        if os.path.exists(dump(s)):
            states.append(state(open(dump(s), 'rb').read()))
            os.remove(dump(s))
    log = open(os.path.join(d, 'run.log'), errors='replace').read()
    return res.get('skip'), res.get('fail'), states, log.count('fe9: bm ')


def compare(save):
    a, b = run(save, False), run(save, True)
    if a[0]:
        return True, '%-20s SKIP %s' % (save, a[0])
    bad = [x for x in ('off: %s' % a[1] if a[1] else '', 'on: %s' % b[1] if b[1] else '') if x]
    if not b[3]:
        bad.append('the battle models were not active')
    for s, x, y in zip(STEPS, a[2], b[2]):
        diff = ['%s %s/%s' % (k, x[k], y[k]) for k in x if x[k] != y[k]]
        if diff:
            bad.append('%s: %d values differ: %s' % (s, len(diff), ', '.join(diff[:12])))
    ok = not bad and len(a[2]) == len(b[2]) == len(STEPS)
    return ok, '%-20s %s %s' % (save, 'ok' if ok else 'FAIL', '; '.join(bad))


if __name__ == '__main__':
    args, jobs = sys.argv[1:], 3
    if args[:1] == ['-j']:
        jobs, args = int(args[1]), args[2:]
    if not os.path.isdir(os.path.join(os.environ.get('FE9_MODS_DIR', ''), 'battle-models')):
        sys.exit('FE9_MODS_DIR: no folder with battle-models')
    good = True
    with ThreadPoolExecutor(jobs) as ex:
        for ok, line in ex.map(compare, args or SAVES):
            good &= ok
            print(line, flush=True)
    sys.exit(0 if good else 1)
