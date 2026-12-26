#!/usr/bin/env python3
"""The in-app mod builder ("Build Mods from Disc", docs/port/RELEASE.md): makes the mods that
come from the player's own disc, into the player's mods folder. Run by the app with the Python
it bundles; also usable by hand.

    build_all.py --disc DISC --mods MODSDIR [--only font,icons,battle] [--latin FONT] [--jp FONT]
                 [--glyphs DIR] [--work DIR]

DISC     the disc image (.iso, or a compressed one) or extracted disc the app uses
MODSDIR  <user dir>/mods; each mod is written to a temporary folder next to its final one and
         moved in place when it is complete, so a cancelled build leaves the old mod as it was
font     sharp-font: the game fonts redrawn with --latin / --jp (macOS default: Palatino and
         Hiragino Sans, Enzo's choice; elsewhere fonts the package ships); the Ancient Language
         script is traced from the game's own glyphs (font_trace.py)
icons    button-icons: Xbox / PlayStation / Switch glyphs (Kenney Input Prompts, CC0; --glyphs
         is the unpacked Kenney folder or the pre-rendered PNG glyphs the package ships)
battle   battle-models: battle models on the map
--work   scratch folder for the disc files (default: a temp folder, removed at the end)

The steps run at the same time: battle keeps all cores busy for some ten seconds, the other two
need few. Each builds in its own folder below MODSDIR/.building.

Progress for the app on stdout, one line each (the steps' lines mixed):
    STEP <id> <title>            a step starts
    PROGRESS <id> <done> <total>
    OK <id> | FAIL <id> <message> | SKIP <id> <reason>
    DONE <ok count> <fail count>
"""
import argparse
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
from concurrent.futures import ThreadPoolExecutor, as_completed

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'formats'))
import gcdisc  # noqa: E402
import lz10  # noqa: E402
import texkeys  # noqa: E402

PY = sys.executable
# step: (mod folder, title, the disc files it reads)
STEPS = {
    'font': ('sharp-font', 'Sharp font', ['Fonts/', 'system.cmp']),
    'icons': ('button-icons', 'Controller button icons', ['window/icon.tpl', 'window/ctrlinfo.tpl']),
    'battle': ('battle-models', 'Battle models on the map',
               ['zu/', 'ymu/', 'zdbx.cmp', 'FE8Data.bin', 'FE8Anim.bin']),
}
FONT_DEFAULTS = {
    'darwin': ('/System/Library/Fonts/Palatino.ttc', '/System/Library/Fonts/ヒラギノ角ゴシック W3.ttc'),
}


def versions():
    """mod folder -> version of what this builder makes (mod_versions.tsv)"""
    with open(os.path.join(HERE, 'mod_versions.tsv'), encoding='utf-8') as f:
        rows = [s.rstrip('\n').split('\t') for s in f if s.strip() and s[0] != '#']
    return {r[1]: int(r[2]) for r in rows}


def stamp(out, version):
    """the version into the finished mod's mod.ini: the game offers to rebuild a mod with a lower one"""
    p = os.path.join(out, 'mod.ini')
    with open(p, encoding='utf-8') as f:
        lines = [s for s in f.read().splitlines() if s.split('=')[0].strip() != 'version']
    with open(p, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines + ['version = %d' % version]) + '\n')


LOCK = threading.Lock()   # RUNNING, STOP, whole output lines, moving a finished mod in place
RUNNING = set()           # the builder scripts at work
STOP = False              # cancelled: start and install nothing more


class Stopped(Exception):
    """the build was cancelled while this step ran"""


def say(*a):
    with LOCK:
        print(*a, flush=True)


def kill(p):
    if os.name != 'nt':
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except (ProcessLookupError, PermissionError):   # it has just ended
            pass
    else:
        p.kill()


def stop_all():
    """a cancelled build: end the builder scripts of every step"""
    global STOP
    with LOCK:
        STOP = True
        for p in RUNNING:
            kill(p)


def run(step, argv):
    """a builder script: its PROGRESS lines go to the app, the rest to stderr (the app's log)"""
    with LOCK:
        if STOP:
            raise Stopped
        # its own process group, so that a cancelled build stops its worker processes too (Windows:
        # the app's job object does that)
        p = subprocess.Popen([PY, '-I', '-X', 'utf8', '-X', 'pycache_prefix=' + os.environ['FE9_PYC']] + argv, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                             encoding='utf-8', errors='replace', start_new_session=os.name != 'nt')
        RUNNING.add(p)
    last = ''
    try:
        for line in p.stdout:
            if line.startswith('PROGRESS '):
                say(line.rstrip())
                continue
            with LOCK:
                sys.stderr.write(line)
            last = line.strip() or last
    except BaseException:
        kill(p)
        raise
    finally:
        p.stdout.close()
        p.wait()
        with LOCK:
            RUNNING.discard(p)
    if STOP:
        raise Stopped
    if p.returncode:
        raise RuntimeError('%s: %s' % (os.path.basename(argv[0]), (last or 'exit %d' % p.returncode)[:200]))


WARM = """
import sys
sys.path[:0] = sys.argv[1:]
for m in ('numpy', 'PIL.Image', 'PIL.ImageDraw', 'PIL.ImageFont', 'PIL.PngImagePlugin', 'font_trace', 'font_build', 'texkeys',
          'decode_tpls', 'pack_replace', 'build_button_icons', 'build_battle_models', 'retarget_map', 'multiprocessing.spawn'):
    try:
        __import__(m)
    except Exception as e:
        print('%s: %s' % (m, e))
"""


def warm():
    """load every module once while the disc is read: Python keeps them compiled in the work folder
    (the packages ship them as source), which saves each of the thirty processes to come the work"""
    try:
        run('', ['-c', WARM, HERE, os.path.join(ROOT, 'tools', 'formats'), os.path.join(HERE, 'button_icons'),
                 os.path.join(HERE, 'battle_models')])
    except Exception as e:  # noqa: BLE001
        sys.stderr.write('modules not compiled ahead: %s\n' % e)


def side_by_side(step, scripts, done=None):
    """several builder scripts at the same time, each writes its own files; done(how many are ready)"""
    with ThreadPoolExecutor(len(scripts)) as ex:
        for k, r in enumerate(as_completed([ex.submit(run, step, x) for x in scripts])):
            r.result()
            if done:
                done(k + 1)


def stopped(*_):
    """the app's Cancel or its end (SIGTERM): leave through the finally blocks, which clean up"""
    signal.signal(signal.SIGTERM, signal.SIG_IGN)
    sys.exit(143)


def build_font(files, out, a):
    latin, jp = a.latin, a.jp
    if not (latin and jp):
        d = FONT_DEFAULTS.get(sys.platform)
        latin, jp = latin or (d and d[0]), jp or (d and d[1])
    if not latin or not os.path.exists(latin) or not jp or not os.path.exists(jp):
        raise RuntimeError('no vector fonts for the sharp font (--latin / --jp)')
    fb = os.path.join(HERE, 'font_build.py')
    jobs = [('Fonts/talk.gcf', [])] + [('Fonts/' + f, ['--keep-advance']) for f in ('alpha.gcf', 'bigkana.gcf', 'system.cms')]
    scripts = [[fb, os.path.join(files, f), out, jp, '--latin', latin, '--scale', '4'] + extra for f, extra in jobs]
    scripts.append([os.path.join(HERE, 'font_trace.py'), os.path.join(files, 'Fonts', 'fe_font.gcf'), out])
    # the fonts at the same time, each writes its own files; then the pack that holds some of them
    say('PROGRESS font 0 %d' % (len(scripts) + 1))
    side_by_side('font', scripts, lambda k: say('PROGRESS font %d %d' % (k, len(scripts) + 1)))
    run('font', [os.path.join(HERE, 'pack_replace.py'), os.path.join(files, 'system.cmp'),
                 os.path.join(out, 'files', 'system.cmp')] +
        ['Fonts/%s=%s' % (f, os.path.join(out, 'files', 'Fonts', f)) for f in ('talk.gcf', 'alpha.gcf', 'bigkana.gcf')])
    with open(os.path.join(out, 'mod.ini'), 'w', encoding='utf-8') as f:
        f.write('[mod]\nname = Sharp Font\ndescription = Game fonts redrawn with %s, 4x\n'
                % os.path.splitext(os.path.basename(latin))[0])


def build_icons(files, out, a, work):
    if not a.glyphs or not os.path.isdir(a.glyphs):
        raise RuntimeError('no button glyphs (--glyphs)')
    keys = os.path.join(work, 'texkeys.tsv')
    src = os.path.join(work, 'src')
    say('PROGRESS icons 0 4')
    # the names of the two sheets the builder reads, and the sheets decoded; then the three styles side by side.
    # texkeys.py opens every file it is given (on Windows a fresh file is scanned for viruses then): only those two
    alone = os.path.join(work, 'icons')
    for f in STEPS['icons'][2]:
        os.makedirs(os.path.dirname(os.path.join(alone, f)), exist_ok=True)
        shutil.copyfile(os.path.join(files, f), os.path.join(alone, f))
    side_by_side('icons', [[os.path.join(HERE, 'texkeys.py'), '--files', alone, keys] + STEPS['icons'][2],
                           [os.path.join(HERE, 'decode_tpls.py'), files, src] + STEPS['icons'][2]])
    say('PROGRESS icons 1 4')
    side_by_side('icons', [[os.path.join(HERE, 'button_icons', 'build_button_icons.py'), '--kenney', a.glyphs,
                            '--keys', keys, '--src', src, '--out', out, '--style', s] +
                           (['--hd', a.hd] if a.hd and os.path.isdir(a.hd) else []) for s in ('Xbox', 'PlayStation', 'Switch')],
                 lambda k: say('PROGRESS icons %d 4' % (1 + k)))


def build_battle(files, out, a):
    # build_battle_models.py writes <mods>/battle-models: give it a parent whose battle-models is out
    parent = os.path.dirname(out)
    tmp = os.path.join(parent, 'battle-models')
    run('battle', [os.path.join(HERE, 'battle_models', 'build_battle_models.py'), files, parent])
    if os.path.abspath(tmp) != os.path.abspath(out):
        raise RuntimeError('unexpected output folder')


def build_step(s, files, stage, a, work):
    """one mod, built below stage and moved in place when it is complete; True = built"""
    mod, title, _ = STEPS[s]
    say('STEP %s %s' % (s, title))
    final = os.path.join(a.mods, mod)
    out = os.path.join(stage, mod)
    try:
        os.makedirs(out)
        if s == 'font':
            build_font(files, out, a)
        elif s == 'icons':
            build_icons(files, out, a, work)
        else:
            build_battle(files, out, a)
        stamp(out, versions()[mod])
        old = final + '.old'
        with LOCK:
            if STOP:
                raise Stopped
            shutil.rmtree(old, ignore_errors=True)
            if os.path.lexists(final):
                os.replace(final, old) if not os.path.islink(final) else os.unlink(final)
            os.replace(out, final)
        shutil.rmtree(old, ignore_errors=True)
        say('OK %s' % s)
        return True
    except Stopped:
        return False
    except Exception as e:  # noqa: BLE001
        say('FAIL %s %s' % (s, str(e).replace('\n', ' ')))
        return False


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--disc', required=True)
    ap.add_argument('--mods', required=True)
    ap.add_argument('--nod', help='nod library that reads compressed disc images (gcdisc.py)')
    ap.add_argument('--only', default='font,icons,battle')
    ap.add_argument('--latin')
    ap.add_argument('--jp')
    ap.add_argument('--glyphs')
    ap.add_argument('--hd', help='textures folder of an HD pack (button cells pasted into its icon sheet)')
    ap.add_argument('--work')
    a = ap.parse_args()
    os.environ['FE9_MODBUILD'] = '1'   # builder scripts: a missing part fails the step (no silent fallback)
    signal.signal(signal.SIGTERM, stopped)
    if a.nod:
        gcdisc.NOD = a.nod
    steps = [s for s in a.only.split(',') if s in STEPS]
    os.makedirs(a.mods, exist_ok=True)
    stage = os.path.join(a.mods, '.building')
    work = a.work or tempfile.mkdtemp(prefix='fe9-modbuild-')
    ok = fail = 0
    os.makedirs(work, exist_ok=True)
    os.environ['FE9_PYC'] = os.path.join(work, 'pyc')
    os.environ.update(TMPDIR=work, TEMP=work, TMP=work)   # the scripts' temporary files go with it
    try:
        lz10._fast_lib()
        ahead = threading.Thread(target=warm)
        ahead.start()
        # the disc files the steps need, once
        files = os.path.join(work, 'files')
        say('STEP disc Reading your disc')
        try:
            gcdisc.extract(a.disc, files, [p for s in steps for p in STEPS[s][2]],
                           lambda k, n: say('PROGRESS disc %d %d' % (k, n)))
            ahead.join()
        except BaseException:
            stop_all()
            ahead.join()
            raise
        say('OK disc')
        # the C helpers once before the steps share them (a checkout compiles them on first use)
        lz10._fast_lib()
        texkeys.xxh64(b'')
        shutil.rmtree(stage, ignore_errors=True)
        results = {}
        threads = [threading.Thread(target=lambda s=s: results.update({s: build_step(s, files, stage, a, work)}))
                   for s in steps]
        try:
            for t in threads:
                t.start()
            for t in threads:
                t.join()
        except BaseException:   # Cancel (stopped) arrives here, in the main thread
            stop_all()
            for t in threads:
                if t.ident:
                    t.join()
            raise
        finally:
            shutil.rmtree(stage, ignore_errors=True)
        ok = sum(1 for s in steps if results.get(s))
        fail = len(steps) - ok
    finally:
        if not a.work:
            shutil.rmtree(work, ignore_errors=True)
    say('DONE %d %d' % (ok, fail))
    return 1 if fail else 0


if __name__ == '__main__':
    sys.exit(main())
