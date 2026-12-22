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

Progress for the app on stdout, one line each:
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

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'formats'))
import gcdisc  # noqa: E402

PY = sys.executable
STEPS = {
    'font': ('sharp-font', 'Sharp font', ['Fonts/', 'system.cmp']),
    'icons': ('button-icons', 'Controller button icons', ['window/']),
    'battle': ('battle-models', 'Battle models on the map', None),   # None: the whole disc
}
# mod.ini "version" of sharp-font: the mod menu offers an update for a lower one (kFontVersion in
# port/dol-extra/mods.cpp). 2: with the Ancient Language script
FONT_VERSION = 2
FONT_DEFAULTS = {
    'darwin': ('/System/Library/Fonts/Palatino.ttc', '/System/Library/Fonts/ヒラギノ角ゴシック W3.ttc'),
}


def say(*a):
    print(*a, flush=True)


def run(step, argv):
    """a builder script: its PROGRESS lines go to the app, the rest to stderr (the app's log)"""
    # its own process group, so that a cancelled build stops its worker processes too (Windows: the
    # app's job object does that)
    p = subprocess.Popen([PY, '-B', '-I', '-X', 'utf8'] + argv, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         encoding='utf-8', errors='replace', start_new_session=os.name != 'nt')
    last = ''
    try:
        for line in p.stdout:
            if line.startswith('PROGRESS '):
                say(line.rstrip())
                continue
            sys.stderr.write(line)
            last = line.strip() or last
        p.wait()
    except BaseException:
        if os.name != 'nt':
            os.killpg(p.pid, signal.SIGKILL)
        else:
            p.kill()
        p.wait()
        raise
    if p.returncode:
        raise RuntimeError('%s: %s' % (os.path.basename(argv[0]), (last or 'exit %d' % p.returncode)[:200]))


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
    for k, (f, extra) in enumerate(jobs):
        say('PROGRESS font %d %d' % (k, len(jobs) + 2))
        run('font', [fb, os.path.join(files, f), out, jp, '--latin', latin, '--scale', '4'] + extra)
    say('PROGRESS font %d %d' % (len(jobs), len(jobs) + 2))
    run('font', [os.path.join(HERE, 'font_trace.py'), os.path.join(files, 'Fonts', 'fe_font.gcf'), out])
    say('PROGRESS font %d %d' % (len(jobs) + 1, len(jobs) + 2))
    run('font', [os.path.join(HERE, 'pack_replace.py'), os.path.join(files, 'system.cmp'),
                 os.path.join(out, 'files', 'system.cmp')] +
        ['Fonts/%s=%s' % (f, os.path.join(out, 'files', 'Fonts', f)) for f in ('talk.gcf', 'alpha.gcf', 'bigkana.gcf')])
    with open(os.path.join(out, 'mod.ini'), 'w', encoding='utf-8') as f:
        f.write('[mod]\nname = Sharp Font\ndescription = Game fonts redrawn with %s, 4x\nversion = %d\n'
                % (os.path.splitext(os.path.basename(latin))[0], FONT_VERSION))


def build_icons(files, out, a, work):
    if not a.glyphs or not os.path.isdir(a.glyphs):
        raise RuntimeError('no button glyphs (--glyphs)')
    keys = os.path.join(work, 'texkeys.tsv')
    say('PROGRESS icons 0 3')
    run('icons', [os.path.join(HERE, 'texkeys.py'), '--files', files, keys, 'window/'])
    # the two sheets the builder reads, decoded
    say('PROGRESS icons 1 3')
    src = os.path.join(work, 'src')
    run('icons', [os.path.join(HERE, 'decode_tpls.py'), files, src, 'window/icon.tpl', 'window/ctrlinfo.tpl'])
    say('PROGRESS icons 2 3')
    run('icons', [os.path.join(HERE, 'button_icons', 'build_button_icons.py'), '--kenney', a.glyphs,
                  '--keys', keys, '--src', src, '--out', out] +
        (['--hd', a.hd] if a.hd and os.path.isdir(a.hd) else []))


def build_battle(files, out, a):
    # build_battle_models.py writes <mods>/battle-models: give it a parent whose battle-models is out
    parent = os.path.dirname(out)
    tmp = os.path.join(parent, 'battle-models')
    run('battle', [os.path.join(HERE, 'battle_models', 'build_battle_models.py'), files, parent])
    if os.path.abspath(tmp) != os.path.abspath(out):
        raise RuntimeError('unexpected output folder')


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
    work = a.work or tempfile.mkdtemp(prefix='fe9-modbuild-')
    ok = fail = 0
    try:
        # the disc files the steps need, once
        files = os.path.join(work, 'files')
        prefixes = []
        whole = any(STEPS[s][2] is None for s in steps)
        if not whole:
            for s in steps:
                prefixes += STEPS[s][2]
        say('STEP disc Reading your disc')
        gcdisc.extract(a.disc, files, [] if whole else prefixes,
                       lambda k, n: say('PROGRESS disc %d %d' % (k, n)))
        say('OK disc')
        for s in steps:
            mod, title, _ = STEPS[s]
            say('STEP %s %s' % (s, title))
            final = os.path.join(a.mods, mod)
            stage = os.path.join(a.mods, '.building')
            shutil.rmtree(stage, ignore_errors=True)
            out = os.path.join(stage, mod)
            os.makedirs(out)
            try:
                if s == 'font':
                    build_font(files, out, a)
                elif s == 'icons':
                    build_icons(files, out, a, work)
                else:
                    build_battle(files, out, a)
                old = final + '.old'
                shutil.rmtree(old, ignore_errors=True)
                if os.path.lexists(final):
                    os.replace(final, old) if not os.path.islink(final) else os.unlink(final)
                os.replace(out, final)
                shutil.rmtree(old, ignore_errors=True)
                say('OK %s' % s)
                ok += 1
            except Exception as e:  # noqa: BLE001
                say('FAIL %s %s' % (s, str(e).replace('\n', ' ')))
                fail += 1
            finally:
                shutil.rmtree(stage, ignore_errors=True)
    finally:
        if not a.work:
            shutil.rmtree(work, ignore_errors=True)
    say('DONE %d %d' % (ok, fail))
    return 1 if fail else 0


if __name__ == '__main__':
    sys.exit(main())
