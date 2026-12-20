#!/usr/bin/env python3
"""monkey.py: crash hunting with weighted-random pad input (docs/port/MONKEY.md).

Each run boots fe9_host offscreen from a start (new game, Enzo's base / late save, a chapter save
made like regress.py's, a map), reaches it with regress.py's state-tied FE9_PAD_CTL prelude, then
drives weighted-random pad input until its time is up. Crashes (fatal signal, stub called, ...)
and stalls (no new frame for STALL seconds; the stalled process is sampled for its stack) are
reduced to signatures (first game function + offset, signal, window address), deduplicated and
ranked: build/monkey/summary.txt, with the seed and start of every run that hit each one
(`--repro SEED START [SEED START ...]` reruns some).

  tools/port/monkey.py --runs 32 -j 12 --minutes 5            # all starts, round robin
  tools/port/monkey.py --runs 8 --starts map_late,chap26       # some starts
  tools/port/monkey.py --repro 1234 chap19 --minutes 5         # one run again (same input)

Only processes this script started are killed (their own process groups). Saves come from
FE9_REGRESS_SAVES (never copied into the repo); everything is written under build/monkey/.
"""
import argparse
import json
import os
import random
import re
import shutil
import signal
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import regress  # noqa: E402  (preludes, chapter saves, paths)

OUT = os.path.join(regress.ROOT, 'build', 'monkey')


def upto(prog, mark):
    return prog[:prog.index(mark) + 1]


def chapter_start(n, prep=False, map_=False):
    c = regress.chapter_ctl(prep)
    return dict(save=True, chapter=(n, 0xE000 if prep else 0xA000, 'bmap%02d' % (n if prep else n - 1)),
                ctl=upto(c, 'mark onmap' if map_ else 'mark atbase'), speed=3, map=map_)


# where a run starts: the prelude ends at its last mark; the random input starts there
STARTS = {
    'newgame': dict(ctl=upto(regress.NEWGAME, 'shot tutorial'), map=True),
    'base_enzo': dict(save=True, ctl=regress.SAVE_TO_FILEMENU + ['down', 'wait 60', 'a'] + regress.BASE_READY),
    'base_late': dict(save=True, ctl=regress.LATE_TO_BASE, speed=3),
    'map_late': dict(save=True, ctl=upto(regress.LATE_ENEMY, 'mark onmap'), speed=3, map=True),
    'chap05': chapter_start(5, prep=True),
    'chap12': chapter_start(12),
    'chap19': chapter_start(19),
    'chap26': chapter_start(26),
    'chap26_map': chapter_start(26, map_=True),
    'chap12_map': chapter_start(12, map_=True),
    'chap05_map': chapter_start(5, prep=True, map_=True),
    'chap28': chapter_start(28),
}

# weighted random input: (command, weight). Taps of A dominate (menus, talk, unit selection,
# attack confirm), then the d-pad (cursor), B (cancel), and the rarer buttons.
KEYS = [('a', 30), ('b', 12), ('up', 8), ('down', 8), ('left', 8), ('right', 8), ('s', 3), ('x', 3),
        ('y', 3), ('z', 3), ('l', 2), ('r', 2), ('up*3', 2), ('down*3', 2), ('left*3', 2), ('right*3', 2),
        ('a+right', 1)]


def random_program(seed, reads):
    rng = random.Random(seed)
    keys, weights = zip(*KEYS)
    out, n = [], 0
    while n < reads:
        k = rng.choices(keys, weights)[0]
        w = rng.choice((6, 10, 20, 30, 45, 60, 90, 150))
        if rng.random() < 0.03:
            w = rng.choice((300, 600))   # let animations / the enemy phase play
        out += [k, 'wait %d' % w]
        n += 8 * (3 if '*3' in k else 1) + w
    return out


SIG_RE = re.compile(r'fe9: signal (\d+) at address (0x[0-9a-f]+)(?: \(window address (0x[0-9a-f]+)\))?')
FRAME_RE = re.compile(r'^\s*\d+\s+(\S+)\s+0x[0-9a-f]+\s+(\S+) \+ (\d+)')
SKIP_FN = ('backtraceToStderr', 'crash', '_sigtramp', 'fe9_dbg', 'abort', 'pthread', 'thread_start')


def demangle(name):
    m = re.match(r'_?_ZL?\d+(\w+)', name)
    return m.group(1) if m and not name.startswith('fn_') else name


def crash_signature(log):
    for pat, kind in ((r'stub called: ?(\S+)', 'stub'), (r'fe9: no host function[^\n]*', 'nohost'),
                      (r'Assertion failed[^\n]*', 'assert')):
        m = re.search(pat, log)
        if m:
            return '%s %s' % (kind, m.group(0)[:80])
    m = SIG_RE.search(log)
    if not m:
        return None
    sig, addr, win = m.group(1), m.group(2), m.group(3) or m.group(2)
    frames, lib = [], ''
    for line in log[m.end():].split('\n')[1:16]:
        f = FRAME_RE.match(line)
        if not f:
            continue
        if any(s in f.group(2) for s in SKIP_FN):
            continue
        if f.group(1) != 'fe9_host':          # a system library frame: context only
            lib = lib or f.group(2)
            continue
        name = '%s+%s' % (demangle(f.group(2)), f.group(3))
        if not frames or frames[-1] != name:   # recursion / duplicated top frame
            frames.append(name)
    top = frames[0] if frames else '?'
    caller = frames[1] if len(frames) > 1 else ''
    if lib:
        top = '%s (in %s)' % (top, lib)
    # the fault address varies with heap layout: keep it in the detail, not the signature
    return 'SIG%s %s <- %s' % (sig, top, caller), win


def frames_of(log):
    return [int(x) for x in re.findall(r'VIFlush (\d+)', log)]


def sample_stack(pid, save=None):
    """the game main thread's innermost game frames while stalled (`sample`: the thread whose
    stack holds bootThread; its call tree is indented, deeper lines are deeper frames). The whole
    sample is kept in `save` (sample.txt in the run directory)."""
    try:
        r = subprocess.run(['sample', str(pid), '1'], capture_output=True, text=True, timeout=60)
    except Exception:
        return '?'
    out = r.stdout
    if save:
        with open(save, 'w') as f:
            f.write(out)
    best = None
    for blk in re.split(r'\n(?=\s{4}\d+ Thread_)', out):
        if 'bootThread' not in blk:
            continue
        deepest = []
        sig_depth = None   # interrupts delivered on this thread (_sigtramp: audio, preemption) are
        for line in blk.split('\n'):   # not where it is stuck: their subtrees are skipped
            ind = re.match(r'^([\s+!:|]*)', line).end()
            if sig_depth is not None and ind > sig_depth:
                continue
            sig_depth = None
            if '_sigtramp' in line:
                sig_depth = ind
                continue
            m = re.match(r'^([\s+!:|]*)\d+\s+(fn_8[0-9A-F]{7}|OS\w+|fe9_\w+|\w*sleepOn\w*)', line)
            if m:
                deepest.append((len(m.group(1)), m.group(2)))
        if deepest:
            deepest.sort(key=lambda x: -x[0])
            names = []
            for _d, n in deepest:
                if n not in names:
                    names.append(n)
                if len(names) == 4:
                    break
            best = ' < '.join(names)
        break
    return best or '?'


def run_one(idx, start, seed, minutes, stall_secs):
    st = STARTS[start]
    d = os.path.join(OUT, 'run%03d_%s_%d' % (idx, start, seed))
    shutil.rmtree(d, ignore_errors=True)
    card = os.path.join(d, 'card')
    os.makedirs(card)
    res = dict(idx=idx, start=start, seed=seed, dir=d, sig=None, detail='')
    if st.get('save'):
        src = os.path.join(regress.SAVES, regress.SAVE_BASE)
        if not os.path.exists(src):
            res['sig'] = 'skip: saves not found (FE9_REGRESS_SAVES)'
            return res
        if st.get('chapter'):
            ch, slot, mapname = st['chapter']
            regress.make_chapter_save(src, os.path.join(card, regress.SAVE_BASE), ch, slot, mapname)
        else:
            shutil.copy(src, card)
    speed = st.get('speed', 1)
    prelude = [c for c in st['ctl'] if not c.startswith('shot ')]   # regress screenshots: not here
    if st.get('map') and seed % 2:
        # battle animations toggled through the map menu (Options, first row), as regress.py's
        # newgame_levelup does: odd seeds play with the other setting than the save's
        prelude += ['z', 'wait 80', 'down', 'wait 20', 'down', 'wait 20', 'a', 'settle 60', 'wait 120',
                    'right', 'wait 20', 'b', 'settle 60', 'wait 80', 'b', 'wait 60', 'mark animtoggle']
        res['anim'] = 'toggled'
    prog = prelude + ['mark monkey'] + random_program(seed, int(minutes * 60 * 60 * speed) + 600)
    ctl = os.path.join(d, 'pad.ctl')
    open(ctl, 'w').write('\n'.join(prog) + '\n')
    env = dict(os.environ)
    env.update({'FE9_CARD_DIR': card, 'FE9_USER_DIR': os.path.join(d, 'user'), 'FE9_GFX': 'offscreen',
                'FE9_LOG': 'stderr', 'FE9_PAD_CTL': ctl, 'FE9_AUDIO': 'null', 'FE9_MOVIES': '0',
                'FE9_DTV': '1', 'FE9_CARD_NO_BACKUP': '1', 'FE9_SPEED': str(speed)})
    logp = os.path.join(d, 'run.log')
    lf = open(logp, 'wb')
    p = subprocess.Popen([regress.BIN, regress.FILES], cwd=regress.ROOT, env=env, stdout=lf,
                         stderr=subprocess.STDOUT, start_new_session=True)
    t0 = time.time()
    deadline = None                 # set once the random part starts
    last_frame, last_change = -1, time.time()
    while p.poll() is None:
        time.sleep(5)
        log = open(logp, 'rb').read().decode('latin-1')
        if deadline is None:
            if 'mark monkey' in log:
                deadline = time.time() + minutes * 60
                res['prelude_secs'] = int(time.time() - t0)
            elif time.time() - t0 > 600:
                res['sig'] = 'prelude did not finish'
                break
        fr = frames_of(log)
        if fr and fr[-1] != last_frame:
            last_frame, last_change = fr[-1], time.time()
        elif time.time() - last_change > stall_secs:
            res['sig'] = 'STALL ' + sample_stack(p.pid, os.path.join(d, 'sample.txt'))
            res['detail'] = 'frame %d' % last_frame
            break
        if deadline and time.time() > deadline:
            break
    if p.poll() is None:
        os.killpg(p.pid, signal.SIGKILL)   # our own process group only
    p.wait()
    lf.close()
    log = open(logp, 'rb').read().decode('latin-1')
    if res['sig'] is None:
        cs = crash_signature(log)
        if cs:
            res['sig'], res['detail'] = (cs, '') if isinstance(cs, str) else cs
    res['secs'] = int(time.time() - t0)
    res['frames'] = (frames_of(log) or [0])[-1]
    res['reached'] = 'mark monkey' in log
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--runs', type=int, default=24)
    ap.add_argument('-j', type=int, default=8)
    ap.add_argument('--minutes', type=float, default=5)
    ap.add_argument('--starts', help='comma-separated start names (default: all)')
    ap.add_argument('--seed', type=int, default=None, help='first seed (default: time based)')
    ap.add_argument('--stall', type=int, default=60, help='seconds without a new frame = stall')
    ap.add_argument('--repro', nargs='+', metavar='SEED START', help='rerun runs: SEED START [SEED START ...]')
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--resummarize', action='store_true', help='rebuild summary.txt from build/monkey/run*/run.log')
    a = ap.parse_args()
    global OUT
    if a.repro:
        OUT = os.path.join(regress.ROOT, 'build', 'monkey_repro')   # keeps the campaign's runs
    if a.list:
        for k in STARTS:
            print(k)
        return 0
    os.makedirs(OUT, exist_ok=True)
    if a.resummarize:
        results = []
        for d in sorted(os.listdir(OUT)):
            m = re.match(r'run(\d+)_(\w+?)_(\d+)$', d)
            lp = os.path.join(OUT, d, 'run.log')
            if not m or not os.path.exists(lp):
                continue
            log = open(lp, 'rb').read().decode('latin-1')
            cs = crash_signature(log)
            sig, det = (cs, '') if isinstance(cs, str) or cs is None else cs
            results.append(dict(idx=int(m.group(1)), start=m.group(2), seed=int(m.group(3)), dir=os.path.join(OUT, d),
                                sig=sig, detail=det, secs=0, reached='mark monkey' in log))
        return summarize(results)
    if a.repro:
        jobs = [(i // 2, a.repro[i + 1], int(a.repro[i])) for i in range(0, len(a.repro) - 1, 2)]
    else:
        starts = a.starts.split(',') if a.starts else list(STARTS)
        base = a.seed if a.seed is not None else int(time.time()) % 100000
        jobs = [(i, starts[i % len(starts)], base + i) for i in range(a.runs)]
    with ThreadPoolExecutor(a.j) as ex:
        results = list(ex.map(lambda j: run_one(j[0], j[1], j[2], a.minutes, a.stall), jobs))
    with open(os.path.join(OUT, 'runs.jsonl'), 'a') as f:
        for r in results:
            f.write(json.dumps(r) + '\n')
    return summarize(results)


def summarize(results):
    sigs = {}
    for r in results:
        if r['sig']:
            sigs.setdefault(r['sig'], []).append(r)
    lines = ['%d runs, %d with a crash / stall, %d distinct signatures' % (
        len(results), sum(1 for r in results if r['sig']), len(sigs))]
    for s, rs in sorted(sigs.items(), key=lambda kv: -len(kv[1])):
        lines.append('%3d  %s' % (len(rs), s))
        for r in rs[:4]:
            lines.append('       %s%s seed %d %s(%s, %ds)  %s' % (r['start'], ' anim-toggled' if r.get('anim') else '', r['seed'], r.get('detail', ''),
                                                             'in monkey' if r.get('reached') else 'in prelude',
                                                             r['secs'], r['dir']))
    rep = '\n'.join(lines)
    print(rep)
    open(os.path.join(OUT, 'summary.txt'), 'w').write(rep + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
