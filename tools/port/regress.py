#!/usr/bin/env python3
"""regress.py: the port's standard scenarios, run in parallel with automatic pass / fail checks.

    tools/port/regress.sh [-j N] [--only REGEX] [--accept] [--list]

Each scenario starts its own fe9_host (Aurora build, offscreen; see BIN below) with a fresh
card folder and user folder under build/regress/<scenario>/, drives it with FE9_PAD_SCRIPT /
FE9_INPUT_SIM / FE9_PAD_CTL, and checks:
  * required log lines (file loads, FE9_PAD_CTL marks, game messages) and forbidden ones
    (fatal signals, stub aborts, `fe9: no host function`);
  * frames advancing (the `fe9-boot: t=..s .. VIFlush N` lines increase until the scenario's end);
  * screenshots against reference images in build/regress/ref/ (perceptual: 64x48 thumbnails,
    mean channel difference); references are written on the first run (or with --accept) and are
    never committed (game imagery);
  * scenario-specific checks (WAV peaks, save file changed, FE9_SAVE_SELFTEST result).
Timeouts kill only the process group this script started (never by name).

Environment:
  FE9_REGRESS_BIN     game binary (default build/port-gfx/fe9_host)
  FE9_REGRESS_GFX     FE9_GFX of the game (default offscreen; offscreen=WxH for large screenshots)
  FE9_REGRESS_ASPECT  graphics.aspect (default 4:3, the references; 'default': the port's own, not compared)
  FE9_REGRESS_FILES   extracted disc files (default ../extracted/files)
  FE9_REGRESS_SAVES   folder with Enzo's .gci saves (default ../saves); the save scenarios are
                      skipped when it is missing. Saves are copied into build/regress/, never into
                      the repository.
Reports: build/regress/report.txt (and stdout); logs in build/regress/<scenario>/run.log.
"""
import argparse
import hashlib
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import time
import zlib
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ASPECT = os.environ.get('FE9_REGRESS_ASPECT', '4:3')   # the references are 4:3; 'default': the port's own default, no comparison
OUT = os.path.join(ROOT, 'build', 'regress' if ASPECT == '4:3' else 'regress_' + ASPECT.replace(':', '_'))
try:
    from PIL import Image   # Linux: screenshot thumbnails (macOS uses sips)
except ImportError:
    Image = None
WRAP = os.environ.get('FE9_REGRESS_WRAP', '').split()   # debugging: e.g. a debugger command line ending in --
BIN = os.environ.get('FE9_REGRESS_BIN', os.path.join(ROOT, 'build', 'port-gfx', 'fe9_host' + ('.exe' if os.name == 'nt' else '')))
FILES = os.environ.get('FE9_REGRESS_FILES', os.path.join(ROOT, '..', 'extracted', 'files'))
SAVES = os.environ.get('FE9_REGRESS_SAVES', os.path.join(ROOT, '..', 'saves'))
NATURAL = os.environ.get('FE9_REGRESS_NATURAL', os.path.join(ROOT, '..', 'port-dev-scripts', 'late', 'chap-saves', 'natural'))
SAVE_BASE = 'fire-emblem-path-of-radiance.24595.gci'   # base save (file menu slot 1) and late save (slot 4)
FORBID = [r'fatal signal', r'signal (6|10|11) at', r'stub called', r'fe9: no host function',
          r'unimplemented', r'Assertion failed', r'fe9-ctl: read \d+ (settle|until|tap until) timeout', r'fe9-ctl: bad',
          r'fe9-ctl: read \d+ FAIL', r'fe9-ctl: unknown command']

# FE9_PAD_CTL programs -----------------------------------------------------------------------
# boot -> file menu, state-tied (see SAVE_TO_FILEMENU below): title (the start skips the logos,
# FE9_MOVIES=0 the opening movie) -> file menu, then A as the old fixed-wait prelude did
BOOT_TO_FILEMENU = ['tap s until title.cmp 60 3000',
                    'settle 120', 'wait 400', 'tap s until filemenu.cms 90 3000', 'settle 60', 'wait 60',
                    'a', 'settle 60', 'wait 200']
LATE_TO_BASE = BOOT_TO_FILEMENU + ['down*3', 'wait 30', 'a', 'settle 240 3000', 'wait 200', 'mark atbase',
                                   'shot base']


def rep(cmds, n):
    return [c for _ in range(n) for c in cmds]


LATE_ENEMY = LATE_TO_BASE + [
    'up', 'wait 20', 'a', 'wait 60', 'a', 'wait 300'] + rep(['a', 'wait 40'], 220) + \
    ['b', 'wait 60', 'down*8', 'wait 20', 'a', 'wait 300', 'a', 'mark atfight', 'wait 800',
     # not blind A presses: the last ones reached Ike's item menu and took Ragnell off or not by their number
     'mapidle 60 15000 b', 'mark onmap', 'shot playerphase'] + rep(['b', 'wait 30'], 3) + \
    ['b', 'wait 60', 'down*3', 'wait 30', 'a', 'wait 60', 'up', 'wait 20', 'a', 'wait 60', 'a',
     'mark endturn', 'wait 600', 'shot enemyphase', 'wait 300', 'mark ens',
     # the whole enemy phase; then the cell of unit 34, the tiger that attacks
     'phase 0 9000 b', 'peek 802b6902 2', 'mark enemyend', 'quit']
BASE_SAVE = LATE_TO_BASE + [
    'down*4', 'wait 30', 'shot savemenu', 'a', 'wait 150', 'shot slots', 'a', 'wait 100', 'shot confirm', 'left', 'wait 20',
    'a', 'wait 400',
    'mark saved', 'wait 600', 'mark after', 'quit']

# Enzo's save (slot 1) -> base, tied to the game's state: `until FILE` waits for a disc read the
# last press caused, `settle N` for N reads with the disc idle (pad_dol.cpp). Fixed waits only
# cover menu animations, which take a fixed number of frames once nothing is loading.
SAVE_TO_FILEMENU = ['tap s until title.cmp 60 3000',
                    'settle 120', 'wait 400', 'tap s until filemenu.cms 90 3000', 'settle 60',
                    'wait 60', 'down', 'wait 36', 'down', 'wait 36', 'down', 'wait 60', 'a', 'settle 60', 'wait 200']
BASE_READY = ['until c31.cmb 900', 'settle 240', 'wait 120', 'mark atbase']
# file menu slot -> confirm (down, A: base map bmap31) -> base -> A: preparation unit list (butai_en)
SAVE_TO_UNITLIST = SAVE_TO_FILEMENU + ['down', 'wait 60', 'a'] + BASE_READY + \
    ['a', 'until butai_en.cmp 900', 'settle 60', 'wait 150']

# chapters (save slot rewritten at run time, make_chapter_save): base -> End -> pre-chapter talk ->
# preparations -> Fight -> map opening -> player phase -> End -> enemy phase, as the late agent's
# chapctl.py, with state-tied loads
def chapter_ctl(prep, endtalk=False):
    c = BOOT_TO_FILEMENU + ['a', 'settle 240 3000', 'wait 200', 'mark atbase', 'shot base']
    if not prep:
        c += ['up', 'wait 20', 'a', 'wait 60', 'a', 'settle 120 3000', 'wait 300'] + rep(['a', 'wait 40'], 300)
    c += rep(['b', 'wait 30'], 4) + ['settle 120 3000', 'wait 60', 'mark atprep', 'shot prep',
          's', 'wait 100', 'a', 'settle 240 3000', 'wait 200'] + rep(['a', 'wait 50'], 80) + \
         rep(['b', 'wait 30'], 4) + ['settle 120 3000', 'wait 60', 'mark onmap', 'shot playerphase',
          'z', 'wait 80', 'up', 'wait 30', 'a', 'wait 60', 'a', 'mark endturn',
          # an end-of-turn event talk (C21: the floodgates) can come before the enemy phase: A taps
          # through it (the enemy phase banner is usually in the file cache already, no disc read to
          # wait for; A during the enemy phase does nothing)
          ] + (['tap a until eid_phaseenemy 60 9000', 'wait 600'] if endtalk else rep(['a', 'wait 60'], 40)) + \
         ['shot enemyphase', 'wait 1500', 'mark ens', 'quit']
    return c


def chapter(n, prep=False, xfail=None, battles=False, endtalk=False):
    """C<n>: base path (save slot 0xA000, map bmap<n-1>) or prep path (slot 0xE000, map bmap<n>)"""
    d = dict(desc='C%02d %s -> player phase -> enemy phase%s%s' % (
                 n, 'preparations' if prep else 'base -> talk -> preparations', ' (map battles)' if battles else '',
                 ('; XFAIL: ' + xfail) if xfail else ''),
             save=True, chapter=(n, 0xE000 if prep else 0xA000, 'bmap%02d' % (n if prep else n - 1)),
             ctl=chapter_ctl(prep, endtalk), nocompare=True, timeout=600, stall_after=r'mark ens',
             env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0'},
             need=[r'mark atbase', r'mark atprep', r'mark onmap', r'mark endturn', r'EID_PHASEENEMY', r'mark ens'])
    if xfail:
        d['xfail'] = True
    return d


# new game, state-tied: title -> A taps through the file menu / new game until the prologue script
# loads -> A taps through the talk until the player phase banner loads -> Ike right x5, up, move,
# Wait -> A taps until the enemy phase banner (as the old FE9_PAD_SCRIPT timeline did)
NEWGAME = ['tap s until title.cmp 60 3000',
           'settle 120', 'wait 400', 'tap a until c01.cmb 30 6000', 'settle 120 3000', 'wait 300',
           'shot talk', 'tap a until eid_phaseplayer 30 12000', 'settle 60', 'wait 200', 'mark playerphase',
           # the phase banner, three tutorial text boxes typing out, then "Use the tutorials?": B taps
           # through all of it (B answers No once the box is up; on the map it only cancels)
           'wait 600'] + rep(['b', 'wait 60'], 14) + ['settle 60', 'wait 120', 'shot tutorial',
           'a', 'wait 60'] + rep(['right', 'wait 40'], 5) + \
    ['up', 'wait 60', 'shot move', 'a', 'wait 140', 'shot menu', 'down', 'wait 60', 'a', 'wait 200',
     'tap a until eid_phaseenemy 150 9000', 'wait 900', 'mark ens', 'quit']

# the same start with a talk name plate (Ike's, bottom right) and the item menu (unit menu ->
# Items) with its weapon triangle (fn_80070F54: icons and arrows from lbl_8026BB08); the screen
# regions of both are compared too (crops), the 64x48 thumbnails do not see them
NEWGAME_UI = NEWGAME[:NEWGAME.index('shot talk') + 1] + ['a', 'wait 150', 'shot plate'] + \
    NEWGAME[NEWGAME.index('shot talk') + 1:NEWGAME.index('shot menu')] + \
    ['a', 'wait 120', 'mark items', 'shot items', 'wait 30', 'mark ens', 'quit']

# the talk log (Z) opened at the prologue's first text box: its heading line, the chapter title, is
# visible (fn_80121A98: the title overran its buffer and ended the game); then again some lines later
# and scrolled to the top, where the heading is visible again
NEWGAME_TALKLOG = NEWGAME[:NEWGAME.index('tap a until c01.cmb 30 6000') + 1] + [
    'wait 400', 'z', 'wait 90', 'shot first', 'wait 10', 'b', 'wait 90'] + rep(['a', 'wait 60'], 12) + [
    'z', 'wait 90'] + rep(['up', 'wait 12'], 20) + ['shot top', 'wait 10', 'b', 'wait 90', 'mark ens', 'quit']

# new game -> prologue won (port-late round 5): NEWGAME up to the tutorial answer, Options ->
# Animation Off (battles on the map) / message speed Max, Ike next to Boyd, attacks on turns 2 and 3
# (Boyd), vulnerary on turn 4, attack on turn 5 (Greil; the training battles always hit) -> exp,
# level-up screen -> chapter-end talk (B taps: No at the save prompt) -> Chapter 1 script. The
# phase banners are cached after the first load, so the enemy phases are B taps for a fixed time.
_ATTACK_HERE = ['a', 'wait 60', 'a', 'wait 100', 'a', 'wait 80', 'a', 'wait 80']   # select, stay, Attack, weapon
NEWGAME_LEVELUP = NEWGAME[:NEWGAME.index('shot tutorial') + 1] + [
    'z', 'wait 80', 'down', 'wait 20', 'down', 'wait 20', 'a', 'settle 60', 'wait 120',
    'right', 'wait 20'] + rep(['down', 'wait 20'], 3) + ['right', 'wait 20', 'right', 'wait 20',
    'shot options', 'b', 'settle 60', 'wait 80', 'b', 'wait 60',
    'a', 'wait 60'] + rep(['right', 'wait 40'], 5) + ['up', 'wait 60', 'a', 'wait 140', 'down', 'wait 60', 'a', 'wait 200'] + \
    rep(['b', 'wait 60'], 45) + ['settle 60', 'wait 300', 'mark turn2',
    'a', 'wait 60', 'right', 'wait 40', 'a', 'wait 100', 'a', 'wait 80', 'a', 'wait 80', 'shot forecast', 'a'] + \
    rep(['b', 'wait 60'], 45) + ['settle 60', 'wait 300', 'mark turn3'] + _ATTACK_HERE + ['a'] + \
    rep(['b', 'wait 60'], 70) + ['settle 60', 'wait 300', 'mark turn4',
    'a', 'wait 60'] + rep(['left', 'wait 40'], 3) + ['a', 'wait 140', 'a', 'wait 80', 'down', 'wait 30', 'a', 'wait 80', 'a'] + \
    rep(['b', 'wait 60'], 45) + ['settle 60', 'wait 300', 'mark turn5'] + _ATTACK_HERE + ['a',
    'tap b until eid_levelup 60 15000', 'wait 400', 'shot levelup', 'mark levelup',
    'tap b until c02.cmb 60 20000', 'mark chapter1', 'settle 120 3000', 'wait 300', 'shot chapter1', 'wait 30',
    'mark ens', 'quit']

# the same prologue with the default Animation On (battle scenes): the options change is left
# out and the waits after each attack are longer
_LV = NEWGAME_LEVELUP[len(NEWGAME[:NEWGAME.index('shot tutorial') + 1]):]
_LV = _LV[_LV.index('shot options') + 4:]
NEWGAME_ANIM = NEWGAME[:NEWGAME.index('shot tutorial') + 1] + list(_LV)
for _i, _x in enumerate(NEWGAME_ANIM):
    if _x == 'wait 300' and _i and NEWGAME_ANIM[_i - 1] == 'settle 60':
        NEWGAME_ANIM[_i] = 'wait 600'

# Chapter 1 from the new game with Animation On: the prologue as newgame_anim, then the Chapter 1
# talk (A taps until the player phase banner), then the player only ends turns: the bandits come
# and attack (battle scenes in the enemy phases); screenshots every turn
_C1_TURN = ['z', 'wait 80', 'up', 'wait 30', 'a', 'wait 60', 'a', 'wait 200'] + \
    rep(['b', 'wait 60'], 60) + rep(['a', 'wait 60'], 20)
NEWGAME_CHAP1 = NEWGAME_ANIM[:NEWGAME_ANIM.index('mark chapter1') + 1] + [
    'tap a until eid_phaseplayer 30 15000', 'settle 60', 'wait 600', 'mark c1player'] + \
    rep(['b', 'wait 60'], 20) + ['shot c1map'] + \
    sum([_C1_TURN + ['shot c1turn%d' % t, 'mark c1turn%d' % t] for t in range(1, 6)], []) + \
    ['wait 300', 'mark ens', 'quit']

# new game -> prologue -> Chapter 1 won, tied to the game's state (FE9_PAD_CTL map commands,
# pad_dol.cpp): `cursor` walks the map cursor to a cell or unit, `mapstate` / `mapidle` wait for a
# menu / the free map cursor, `expect-unit` fails the run at once when a unit is not where the
# plan put it. FE9_RNG_SEED fixes the random generators, so combat and the enemy moves are the
# same every run; the plan below is the game played with that seed (map x right, y down).
C1_SEED = '1'


def _unit_move(unit, x, y, act):
    """select UNIT, move it to (x, y), then act: 'atk' (Attack, first weapon, confirm the forecast),
    'wait' (up wraps to Wait, the last command), 'stay' (nothing: the caller goes on in the menu);
    '+canto': a mounted unit's Canto after the battle (stay, Wait); '+end': the move ends the player
    phase (the last unit), so the caller goes on with _NEXT_PHASE instead of waiting for the cursor"""
    c = ['mapidle 20', 'cursor ' + unit, 'a', 'mapstate 9', 'cursor %d %d' % (x, y), 'a', 'mapstate 15']
    a = act.split('+')
    if a[0] == 'atk':
        c += ['a', 'wait 30', 'a', 'mapstate 16', 'a']
    elif a[0] == 'wait':
        c += ['up', 'wait 20', 'a']
    if 'canto' in a:
        c += ['mapstate 12', 'a', 'mapstate 15', 'up', 'wait 20', 'a']
    if a[0] != 'stay' and 'end' not in a:
        c += ['mapidle 30', 'expect-unit %s %d %d' % (unit, x, y)]
    return c


def _moves(*ms):
    return sum([_unit_move(*m) for m in ms], [])


# the next player phase: B taps through the enemy phase and its talks
_NEXT_PHASE = ['phase 0 12000 b', 'mapidle 60 9000 b', 'units']
_END_TURN = ['mapidle 30', 'z', 'mapstate 15', 'up', 'wait 20', 'a'] + _NEXT_PHASE   # Map Menu -> End (up: wraps to the last entry; Mods is before End)
_CH11_IKE_ATTACKS = ['cursor IKE', 'a', 'mapstate 9', 'cursor 27 22', 'a', 'mapstate 15', 'wait 30', 'a', 'wait 60',
                     'a', 'wait 60', 'a', 'wait 100', 'mapidle 60 9000 b']   # move, Attack, weapon, target
_ATTACK_STAY = ['cursor IKE', 'a', 'mapstate 9', 'a', 'mapstate 15', 'a', 'wait 30', 'a', 'mapstate 16', 'a']
NEWGAME_CHAPTER1 = NEWGAME[:NEWGAME.index('mark playerphase') + 1] + [
    # tutorial boxes, "Use the tutorials?" (B: No) -> the free map cursor
    'mapidle 60 9000 b', 'mark turn1',
    # Map Menu -> Options: Animation Off, message speed Max
    'z', 'mapstate 15', 'down*2', 'wait 20', 'a', 'settle 60', 'wait 120', 'right', 'wait 20', 'down*3', 'wait 20',
    'right', 'wait 20', 'right', 'wait 20', 'shot options', 'b', 'settle 60', 'wait 80', 'b'] + \
    _moves(('IKE', 8, 8, 'wait+end')) + _NEXT_PHASE + ['mark turn2'] + \
    _moves(('IKE', 9, 8, 'atk+end')) + _NEXT_PHASE + ['mark turn3'] + _ATTACK_STAY + _NEXT_PHASE + ['mark turn4'] + \
    _unit_move('IKE', 6, 8, 'stay') + ['a', 'wait 60', 'down', 'wait 30', 'a', 'wait 60', 'a'] + \
    _NEXT_PHASE + ['mark turn5'] + _ATTACK_STAY + [
    'tap b until eid_levelup 60 15000', 'mark levelup', 'tap b until c02.cmb 60 20000', 'mark chapter1',
    'settle 120 3000', 'mapidle 60 15000 b', 'units', 'mark c1turn1', 'shot c1turn1'] + _END_TURN + ['mark c1turn2'] + \
    _moves(('TIAMAT', 11, 16, 'atk+canto'), ('BOLE', 10, 17, 'atk'), ('IKE', 9, 16, 'atk')) + _END_TURN + ['mark c1turn3'] + \
    _moves(('TIAMAT', 10, 11, 'wait'), ('OSCAR', 10, 13, 'wait'), ('IKE', 9, 14, 'wait'), ('BOLE', 10, 15, 'wait')) + \
    _END_TURN + ['mark c1turn4', 'shot c1turn4'] + \
    _moves(('TIAMAT', 5, 11, 'atk+canto'), ('OSCAR', 4, 12, 'atk+canto'), ('IKE', 6, 12, 'wait'),
           ('BOLE', 7, 13, 'wait+end')) + _NEXT_PHASE + ['mark c1turn5'] + \
    _moves(('TIAMAT', 4, 7, 'atk'), ('OSCAR', 6, 8, 'wait'), ('IKE', 6, 10, 'wait'),
           ('BOLE', 7, 10, 'wait+end')) + _NEXT_PHASE + ['mark c1turn6', 'shot c1turn6']
# turn 6: Titania kills Zawana (boss quotes, level-up: A taps until her Canto), Canto off the gate path
NEWGAME_CHAPTER1 += _unit_move('TIAMAT', 8, 6, 'stay') + ['a', 'wait 30', 'a', 'mapstate 16', 'a', 'mapstate 12 10 9000 a',
    'cursor 9 7', 'a', 'mapstate 15', 'up', 'wait 20', 'a', 'mapidle 30', 'expect-unit TIAMAT 9 7'] + \
    _moves(('OSCAR', 11, 6, 'atk+canto'), ('IKE', 7, 8, 'wait'), ('BOLE', 8, 9, 'wait+end')) + _NEXT_PHASE + \
    ['mark c1turn7']
# turn 7: Ike on the gate: Seize -> "Seize and clear map?" (default No) Yes -> chapter-end talk -> Save Data
# (slot 1, "Would you like to save?" default No) Yes -> Chapter 2
NEWGAME_CHAPTER1 += _unit_move('IKE', 8, 5, 'stay') + ['shot seize', 'a', 'wait 100', 'left', 'wait 20', 'a', 'mark seized',
    'tap a until chap_nodata 60 12000', 'settle 60', 'wait 200', 'shot savedata',
    'a', 'wait 120', 'left', 'wait 20', 'a', 'mark saving',
    'tap a until c03.cmb 60 12000', 'mark chapter2', 'settle 120 3000', 'wait 300',
    'shot chapter2', 'wait 30', 'mark ens', 'quit']
#C1END

# HD pack screenshot tour (docs/port/MODS.md): title, file menu, talk + name plate, map with the
# unit window, a battle scene (prologue, Animation On), level-up; run with FE9_REGRESS_GFX=offscreen=WxH
HD_TOUR = list(NEWGAME_ANIM)
_i = HD_TOUR.index('tap a until c01.cmb 30 6000')
HD_TOUR[_i:_i + 1] = ['shot title', 'tap s until filemenu.cms 90 3000', 'settle 60', 'wait 120', 'shot filemenu',
                      'tap a until c01.cmb 30 6000']
_i = HD_TOUR.index('shot talk')
HD_TOUR[_i + 1:_i + 1] = ['a', 'wait 150', 'shot plate']
_i = HD_TOUR.index('shot forecast')
HD_TOUR[_i + 2:_i + 2] = ['wait 240', 'shot battle', 'wait 120', 'shot battle2']
_i = HD_TOUR.index('mark levelup')
HD_TOUR[_i + 1:] = ['wait 30', 'mark ens', 'quit']   # the shot is written on the next frame: wait before quit

# scenarios ----------------------------------------------------------------------------------
SCEN = {
    'boot_movies': dict(
        desc='boot -> opening movie at once (no logos), Start -> title, idle -> opening movie (THP decoder)',
        env={'FE9_PAD_SCRIPT': '400:1000', 'FE9_AUDIO': 'null', 'FE9_QUIT_FRAME': '4300'},
        shots={'intro': 130, 'title': 1500, 'movie': 4000}, timeout=200,
        need=[r'DVD read title\.cmp', r'DVD read Movie/opening\.thp', r'FE9_QUIT_FRAME'],
        forbid=[r'window/logo_us', r'window/progressive']),
    'boot_nomovies': dict(
        desc='boot -> title with FE9_MOVIES=0 (movies skipped), WAV sanity',
        env={'FE9_MOVIES': '0', 'FE9_AUDIO': 'wav:{dir}/audio.wav', 'FE9_QUIT_FRAME': '3600'},
        shots={'title': 1500}, timeout=200, wav='audio.wav',
        need=[r'DVD read title\.cmp', r'FE9_QUIT_FRAME'], forbid=[r'Movie/opening\.thp']),
    'boot_logos': dict(
        desc='FE9_LOGOS=1: health warning, logos, progressive prompt as on the console -> title',
        env={'FE9_LOGOS': '1', 'FE9_PAD_SCRIPT': '300:1000,1000:0100', 'FE9_MOVIES': '0', 'FE9_AUDIO': 'null',
             'FE9_QUIT_FRAME': '1700'},
        shots={'warning': 200, 'prompt': 900, 'title': 1600}, timeout=200,
        need=[r'window/logo_us', r'window/progressive', r'DVD read title\.cmp', r'FE9_QUIT_FRAME']),
    'newgame_enemy': dict(
        desc='new game -> chapter 1 talk -> player phase -> Ike move / Wait -> enemy phase',
        ctl=NEWGAME, env={'FE9_MOVIES': '0', 'FE9_AUDIO': 'null'},
        timeout=300, stall_after=r'EID_PHASEENEMY',
        need=[r'Scripts/C01\.cmb', r'Face/MIST\.cms', r'EID_PHASEPLAYER', r'EID_PHASEENEMY', r'mark ens']),
    'newgame_ui': dict(
        desc='new game -> chapter 1 talk (name plate) -> player phase -> Ike move -> Items (weapon triangle)',
        ctl=NEWGAME_UI, env={'FE9_MOVIES': '0', 'FE9_AUDIO': 'null'},
        crops={'plate': [(420, 445, 200, 30)], 'items': [(525, 225, 60, 60)]},
        timeout=300, stall_after=r'mark ens',
        need=[r'Scripts/C01\.cmb', r'EID_PHASEPLAYER', r'mark items', r'mark ens']),
    'newgame_talklog': dict(
        desc='new game -> talk log (Z) at the first text box and again later, scrolled to its heading',
        ctl=NEWGAME_TALKLOG, env={'FE9_MOVIES': '0', 'FE9_AUDIO': 'null'}, nocompare=True,
        timeout=300, stall_after=r'mark ens', need=[r'Scripts/C01\.cmb', r'mark ens']),
    'newgame_levelup': dict(
        desc='new game -> prologue won on the map (Animation Off): Boyd, Greil, exp, level-up screen, chapter end -> Chapter 1',
        ctl=NEWGAME_LEVELUP, env={'FE9_MOVIES': '0', 'FE9_AUDIO': 'null'}, nocompare=True,
        timeout=900, stall_after=r'mark ens',
        need=[r'mark turn2', r'mark turn5', r'EID_LEVELUP', r'window/level\.tpl', r'Face/L_IKE\.cms', r'mark levelup',
              r'Scripts/C02\.cmb', r'mark ens'], forbid=[r'Face/DUMMY']),
    'newgame_anim': dict(
        desc='new game -> prologue with Animation On (battle scenes): Boyd, Greil, exp, level-up, chapter end -> Chapter 1',
        ctl=NEWGAME_ANIM, env={'FE9_MOVIES': '0', 'FE9_AUDIO': 'null'}, nocompare=True,
        timeout=1500, stall_after=r'mark ens',
        need=[r'mark turn2', r'mark turn5', r'zdbx\.cmp', r'EID_LEVELUP', r'mark levelup',
              r'Scripts/C02\.cmb', r'mark ens'], forbid=[r'Face/DUMMY']),
    'hd_tour': dict(
        desc='HD pack tour: title, file menu, talk, map, battle scene, level-up (screenshots only)',
        ctl=HD_TOUR, env={'FE9_MOVIES': '0', 'FE9_AUDIO': 'null'}, nocompare=True,
        timeout=1500, stall_after=r'mark ens', need=[r'mark levelup', r'mark ens']),
    'newgame_chap1': dict(
        desc='new game -> prologue (Animation On) -> Chapter 1: end turns, the bandits attack (battle scenes)',
        ctl=NEWGAME_CHAP1, env={'FE9_MOVIES': '0', 'FE9_AUDIO': 'null'}, nocompare=True,
        timeout=2700, stall_after=r'mark ens',
        need=[r'mark chapter1', r'mark c1player', r'mark c1turn1', r'mark ens'], forbid=[r'Face/DUMMY']),
    'newgame_chapter1': dict(
        desc='new game -> prologue -> Chapter 1 won (seize, Animation Off) -> save -> Chapter 2 script',
        ctl=NEWGAME_CHAPTER1, env={'FE9_MOVIES': '0', 'FE9_AUDIO': 'null', 'FE9_RNG_SEED': C1_SEED}, nocompare=True,
        timeout=1800, stall_after=r'mark ens',
        need=[r'mark c1turn6', r'mark c1turn7', r'mark seized', r'mark saving', r'Scripts/C03\.cmb', r'mark ens']),
    'natural_ch04': dict(
        desc='natural save (own new game) -> Restart Chapter -> Chapter 4 preparations -> Fight -> player phase -> End -> enemy phase',
        natural='ch04_prep', nocompare=True, timeout=600, stall_after=r'mark ens',
        ctl=BOOT_TO_FILEMENU[:-3] + ['a', 'settle 60', 'wait 200', 'shot slots', 'a', 'settle 240 3000',
             'wait 300', 'mark atprep', 'shot prep', 's', 'wait 100', 'a', 'settle 240 3000', 'wait 200'] +
            rep(['b', 'wait 50'], 60) + ['settle 120 3000', 'wait 60', 'mark onmap', 'shot playerphase',
            'z', 'wait 80', 'up', 'wait 30', 'a', 'wait 60', 'a', 'mark endturn', 'wait 600', 'shot enemyphase'] +
            rep(['b', 'wait 45'], 40) + ['mark ens', 'quit'],
        env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0'},
        need=[r'Scripts/C05\.cmb', r'mark atprep', r'mark onmap', r'mark endturn', r'EID_PHASEENEMY', r'mark ens']),
    'natural_ch12_restart': dict(
        desc='natural save (Ch.12 base) -> preparations -> Fight -> restart from the preparations -> Fight -> '
             'map menu Restart -> from the base (docs/port/MODS.md "Restart chapter")',
        natural='ch12_base', nocompare=True, timeout=600, stall_after=r'mark done',
        ctl=BOOT_TO_FILEMENU[:-3] + ['a', 'settle 60', 'wait 200', 'a', 'settle 240 3000', 'wait 300', 'shot base',
             'up', 'wait 20', 'a', 'wait 60', 'a', 'settle 120 3000', 'wait 300'] + rep(['a', 'wait 40'], 200) +
            rep(['b', 'wait 30'], 4) + ['settle 120 3000', 'wait 60', 's', 'wait 100', 'a', 'settle 240 3000',
             'wait 200', 'mapidle 60 15000 b', 'wait 60', 'restart prep', 'wait 120', 'settle 240 3000', 'wait 300',
             'shot prep2', 'mark reprep', 's', 'wait 100', 'a', 'settle 240 3000', 'wait 200', 'mapidle 60 15000 b',
             'wait 60', 'z', 'wait 80'] + rep(['up', 'wait 30'], 3) + ['shot mapmenu', 'a', 'wait 90', 'shot list', 'down',
             'wait 20', 'a', 'wait 120', 'settle 240 3000', 'wait 300', 'shot base2', 'mark done',
             'wait 30', 'quit'],
        env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0'},
        need=[r'again from prep', r'mark reprep', r'again from base', r'mark done']),
    'natural_ch12_checkpoint': dict(
        desc='natural suspend (Ch.12 turn 6) -> map menu Checkpoints -> save -> end the turn -> load -> '
             'turn 6 again -> end the turn (docs/port/MODS.md "Checkpoints")',
        natural='ch12_t6_suspend', nocompare=True, timeout=300, stall_after=r'mark done',
        ctl=BOOT_TO_FILEMENU[:-3] + ['a', 'settle 60', 'wait 200', 'a', 'settle 240 3000', 'wait 300',
             'mapidle 60 15000 b', 'mark onmap', 'set checkpoints.enabled=on', 'wait 60', 'z', 'wait 80'] +
            rep(['up', 'wait 25'], 4) + ['shot mapmenu', 'a', 'wait 90', 'a', 'wait 60', 'shot saved', 'b', 'wait 60',
             'mapidle 60'] + _END_TURN + ['mark turn7', 'checkpoint load 0', 'wait 60',
             'settle 240 3000', 'wait 200', 'mapidle 60 15000 b', 'mark loaded', 'shot loaded'] + _END_TURN +
            ['mark done', 'quit'],
        env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0',
             'FE9_TRACE_MODS': 'checkpoints,restart'},
        need=[r'fe9-checkpoint: saved', r'mark turn7', r'left for a checkpoint', r'fe9-checkpoint: on the map again',
              r'mark loaded', r'mark done']),
    'natural_ch11_rewind': dict(
        desc='natural suspend (Ch.11 turn 1) -> Ike defeats a Soldier -> rewind -> Ike again, Mist falls in the enemy '
             'phase -> rewind: both are on the map again and visible (docs/port/MODS.md "Rewind")',
        natural='ch11_t1_suspend', nocompare=True, timeout=300, stall_after=r'mark done',
        # HP pokes: Soldier unit 0x802B4BE4, Mist unit 0x802B87E4 (+0x1A8); +0x27 = opacity of the map model
        ctl=BOOT_TO_FILEMENU[:-3] + ['a', 'settle 60', 'wait 200', 'a', 'settle 240 3000', 'wait 300',
             'mapidle 60 15000 b', 'mark onmap', 'set rewind.enabled=on', 'poke 802B4D8C 01', 'wait 60'] +
            _CH11_IKE_ATTACKS + ['mark killed', 'rewind 1', 'wait 120', 'mapidle 60', 'expect-unit IKE 25 22',
             'peek 802b4c0b 1', 'shot soldier'] +
            _CH11_IKE_ATTACKS + ['poke 802B898C 01', 'wait 60'] + _END_TURN +
            ['mapidle 60 15000 b', 'peek 802b898c 1', 'mark turn2', 'rewind 1', 'wait 120', 'mapidle 60',
             'expect-unit MIST 24 21', 'peek 802b880b 1', 'shot mist', 'wait 30', 'mark done', 'quit'],
        env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0', 'FE9_RNG_SEED': '1',
             'FE9_TRACE_MODS': 'rewind'},
        need=[r'"Ike defeated Soldier"', r'back to turn 1 step 0', r'peek 802b4c0b ff', r'peek 802b898c 00', r'back to turn 1 step 2',
              r'peek 802b880b ff', r'mark done']),
    'natural_ch09_report': dict(
        desc='natural suspend (own playthrough, Ch.9 turn 9) -> Resume -> Ike seizes the gate -> no save -> '
             'base: the real chapter report (BasesReportProc, fn_801DE474)',
        natural='ch09_t9_suspend', nocompare=True, timeout=900, stall_after=r'mark ens',
        ctl=BOOT_TO_FILEMENU[:-3] + ['a', 'settle 60', 'wait 200', 'shot slots', 'a', 'settle 240 3000',
             'wait 300', 'mapidle 60 15000 b', 'mark onmap', 'cursor IKE', 'a', 'mapstate 9', 'cursor 6 23', 'a',
             'mapstate 15', 'wait 20', 'shot seizemenu', 'a', 'wait 120', 'left', 'wait 20', 'a', 'mark seized',
             'tap b until window/RectBases_en.bin 60 40000', 'until Face/L_SENERIO.cms 3000', 'settle 60',
             'wait 200', 'shot summary', 'a', 'wait 240', 'mark report', 'shot report'] +
            rep(['b', 'wait 60'], 20) + ['mark ens', 'quit'],
        env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0'},
        need=[r'mark onmap', r'mark seized', r'window/report\.tpl', r'Scripts/C11\.cmb', r'mark report',
              r'mark ens']),
    'save_status': dict(
        desc="Enzo's save -> base -> unit list -> Status pages 1-3", save=True,
        ctl=SAVE_TO_UNITLIST + ['y', 'until back.cms 600', 'settle 60', 'wait 150', 'shot status1',
                                'right', 'settle 30', 'wait 150', 'shot status2', 'right', 'settle 30',
                                'wait 150', 'shot status3', 'wait 30', 'mark done', 'quit'],
        env={'FE9_AUDIO': 'null', 'FE9_MOVIES': '0'}, timeout=300, need=[r'mark atbase', r'mark done']),
    'save_unitlist': dict(
        desc="Enzo's save -> base -> preparation unit list (page 1)", save=True,
        ctl=SAVE_TO_UNITLIST + ['shot unitlist', 'wait 30', 'mark done', 'quit'],
        env={'FE9_AUDIO': 'null', 'FE9_MOVIES': '0'}, timeout=300, need=[r'mark atbase', r'mark done']),
    'save_awardexp': dict(
        desc="Enzo's save -> base -> unit list page 2 (stats)", save=True,
        ctl=SAVE_TO_UNITLIST + ['right', 'settle 30', 'wait 150', 'shot awardexp', 'wait 30', 'mark done', 'quit'],
        env={'FE9_AUDIO': 'null', 'FE9_MOVIES': '0'}, timeout=300, need=[r'mark atbase', r'mark done']),
    'save_outfit': dict(
        desc="Enzo's save -> file menu -> confirm (A) -> base map view", save=True,
        ctl=SAVE_TO_FILEMENU + ['a'] + BASE_READY + ['shot outfit', 'wait 30', 'mark done', 'quit'],
        env={'FE9_AUDIO': 'null', 'FE9_MOVIES': '0'}, timeout=300, need=[r'mark atbase', r'mark done']),
    'late_enemy': dict(
        desc='late save (slot 4) -> base -> talk -> preparations -> map player phase -> End -> enemy phase',
        save=True, ctl=LATE_ENEMY, env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0'},
        timeout=600, stall_after=r'mark ens',
        # the picture falls into the camera's way to the attacked unit: a few frames move everything
        noref=('enemyphase',),
        need=[r'mark atbase', r'mark atfight', r'mark onmap', r'mark endturn', r'EID_PHASEENEMY', r'mark ens',
              r'peek 802b6902 1c2d', r'mark enemyend']),
    'base_save': dict(
        desc='late save -> base Save -> card file written; FE9_SAVE_SELFTEST on the written file',
        save=True, ctl=BASE_SAVE, env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0'},
        timeout=300, need=[r'mark atbase', r'mark saved'], saved_selftest=True),
}
# base functions (Linux port, docs/port/LINUX.md "Tests"): the late save's base, one command each,
# screenshots checked by eye against the macOS port / Dolphin (references written on the first run)
_BENV = {'FE9_AUDIO': 'null', 'FE9_MOVIES': '0', 'FE9_CARD_NO_BACKUP': '1'}
_OUTFIT_IKE = ['a', 'wait 150', 'a', 'wait 300']                       # Outfit -> Ike: item command menu
_SHOP = _OUTFIT_IKE + ['down*4', 'wait 20', 'a', 'wait 300']          # -> Shop: Armory / Shop / Sell / Forge
def _base(desc, steps, marks=()):
    return dict(desc=desc, save=True, ctl=LATE_TO_BASE + steps + ['wait 60', 'mark done', 'quit'], env=_BENV,
                timeout=420, need=[r'mark atbase', r'mark done'] + [r'mark ' + m for m in marks])
# Options -> Screen (vertical / horizontal position, brightness): open, change, cancel. Its number
# drawing never ended before the comparison with the original (docs/port/EXACT_COMPARE.md).
_OS = SCEN['natural_ch04']['ctl']
SCEN['options_screen'] = dict(
    desc='natural save -> Chapter 4 map -> Options -> Screen: change the position, cancel, back on the map',
    natural='ch04_prep', nocompare=True, timeout=300, stall_after=r'mark ens',
    ctl=_OS[:_OS.index('shot playerphase') + 1] + ['wait 60', 'z', 'mapstate 15', 'down*2', 'wait 20', 'a',
         'settle 60', 'wait 120'] + rep(['down', 'wait 20'], 12) + ['wait 30', 'shot row', 'a', 'wait 200',
         'mark screen', 'shot screen0', 'right*3', 'wait 30', 'down*4', 'wait 60', 'shot screen1', 'wait 20',
         'left*6', 'wait 30', 'shot screen2', 'wait 30', 'b', 'wait 150', 'shot back', 'wait 30', 'b',
         'settle 60', 'wait 80', 'b', 'mapidle 30', 'mark ens', 'quit'],
    env=dict(SCEN['natural_ch04']['env']), need=[r'mark screen', r'mark ens'])

# An enemy priest puts a unit to sleep: the staff table of the AI (host pointers, never matched on the
# Mac) and the sleep bits, which cross a byte border (docs/port/EXACT_COMPARE.md "Host differences").
# The pokes give the priest at (18, 35) full HP, a high magic stat and the Sleep staff.
SCEN['enemy_staff'] = dict(
    desc='natural save -> Chapter 29 -> end the turn: an enemy priest casts Sleep, unit 7 sleeps 4 turns',
    natural='ch29_suspend_t5', nocompare=True, timeout=300,
    ctl=BOOT_TO_FILEMENU[:-3] + ['a', 'settle 60', 'wait 200', 'a', 'settle 240 3000', 'wait 300',
         'mapidle 60 15000 b', 'mark onmap', 'poke 802b2a8c 3c', 'poke 802b2a8f 2828282828282828',
         'poke 802b2ab8 a8739380030000000000000000000000', 'mapidle 30', 'z', 'mapstate 15', 'up', 'wait 20', 'a',
         'phase 0 12000 b', 'mapidle 60 9000 b', 'units items', 'peek 802b2588 4', 'mark ens', 'quit'],
    env={'FE9_AUDIO': 'null', 'FE9_SPEED': '3', 'FE9_CARD_NO_BACKUP': '1', 'FE9_MOVIES': '0', 'FE9_RNG_SEED': '1'},
    need=[r'mark onmap', r'IID_SLEEP/02000000', r'peek 802b2588 02000000', r'mark ens'])

SCEN.update({
    'base_buy': _base('late save -> base -> Outfit -> Ike -> Shop -> Armory: buy a Steel Sword for Ike',
                      _SHOP + ['shot shopmenu', 'a', 'wait 300', 'shot armory', 'a', 'wait 300', 'a', 'wait 300', 'a', 'wait 300',
                               'shot confirm', 'a', 'wait 400', 'mark bought', 'shot bought', 'b', 'wait 300', 'shot after'],
                      ['bought']),
    'base_sell': _base('... -> Shop -> Sell Items: sell an item',
                       _SHOP + ['down*2', 'wait 20', 'a', 'wait 400', 'shot sell', 'a', 'wait 300', 'shot sellitem',
                                'a', 'wait 300', 'shot sellconfirm', 'a', 'wait 400', 'mark sold', 'shot sold'], ['sold']),
    'base_forge': _base('... -> Shop -> Forge: weapon list, a weapon, its stats',
                        _SHOP + ['down*3', 'wait 20', 'a', 'wait 500', 'shot forge', 'a', 'wait 400', 'shot forge2',
                                 'a', 'wait 400', 'shot forge3', 'a', 'wait 400', 'mark forged', 'shot forge4'], ['forged']),
    # the "Convoy" row of the last forge window before the convoy exists (chapter byte 8): it crashed
    'base_forge_convoy': _base('... -> Forge an Iron Sword as it is, chapter 8 -> give it to the convoy: "There is no supply convoy"',
                               _SHOP + ['poke 80330718 08', 'down*3', 'wait 20', 'a', 'wait 500', 'a', 'wait 400', 'a', 'wait 400',
                                        'a', 'wait 400', 'a', 'wait 200', 'start', 'wait 150', 'a', 'wait 200', 'a', 'wait 200',
                                        'a', 'wait 200', 'a', 'wait 300', 'down*3', 'wait 40', 'a', 'wait 250', 'a', 'wait 250',
                                        'up', 'wait 60', 'mark row', 'a', 'wait 30', 'shot noconvoy', 'wait 60', 'mark noconvoy'],
                               ['row', 'noconvoy']),
    'base_convoy': _base('... -> Outfit -> Ike -> Convoy: give / take screen',
                         _OUTFIT_IKE + ['down', 'wait 20', 'a', 'wait 400', 'shot convoy', 'right', 'wait 60',
                                        'shot convoy2', 'a', 'wait 300', 'mark convoy', 'shot convoy3'], ['convoy']),
    'base_trade': _base('... -> Outfit -> Ike -> Trade with Elincia',
                        _OUTFIT_IKE + ['a', 'wait 300', 'right', 'wait 30', 'a', 'wait 400', 'shot trade', 'a', 'wait 200',
                                       'mark trade', 'shot trade2'], ['trade']),
    'base_bexp': _base('late save -> base -> Manage -> Award Exp -> a unit, add points',
                       ['down', 'wait 60', 'a', 'wait 300', 'shot manage', 'a', 'wait 400', 'shot bexp', 'down', 'wait 30',
                        'a', 'wait 400', 'shot bexp2', 'right', 'wait 30', 'right', 'wait 30', 'shot bexp3', 'a', 'wait 300',
                        'mark bexp', 'shot bexp4'], ['bexp']),
    'base_skills': _base('late save -> base -> Manage -> Skills -> Ike',
                         ['down', 'wait 60', 'a', 'wait 300', 'down', 'wait 30', 'a', 'wait 400', 'shot skills', 'a',
                          'wait 400', 'mark skills', 'shot skills2', 'a', 'wait 300', 'shot skills3'], ['skills']),
    'base_support': _base('late save -> base -> Support -> Ike -> first partner (conversation)',
                          ['down*2', 'wait 60', 'a', 'wait 400', 'shot support', 'a', 'wait 300', 'shot support2', 'a',
                           'wait 600', 'mark support', 'shot support3'], ['support']),
    'base_info': _base('late save -> base -> Info: list and a conversation',
                       ['down*3', 'wait 60', 'a', 'wait 400', 'shot info', 'a', 'wait 600', 'mark info', 'shot info2'],
                       ['info']),
})
SCEN.update({
    'chap05_prep': chapter(5, prep=True),
    'chap12_base': chapter(12),
    'chap26_base': chapter(26, battles=True),
    # C19 / C21 were XFAIL (MusyX voice / particle pool crashes after the base); fixed on port by
    # c7c1ed25 / dabf62b2 / 35e84479 (Prim2D arena overrun, hw-wgpipe)
    'chap19_base': chapter(19),
    'chap21_base': chapter(21, endtalk=True),   # the floodgates talk after End; the banner is read after it
    'chap14_base': chapter(14, endtalk=True),   # Naesala's end-of-turn talk
    'chap28_base': chapter(28),   # was XFAIL (opcode table overwritten); passes since port 207664c9 / c7c1ed25
})


# helpers --------------------------------------------------------------------------------------
def make_chapter_save(src, dst, ch, slot, mapname):
    """Copy of the save with file slot 1 (card offset 0x2000) replaced by save slot `slot`
    (0xA000: the base slot, 0xE000: a preparations slot) set to chapter `ch` (BMST +0x10, slot
    +0xCC) and map `mapname` (slot +0x2B0), slot CRC recomputed and its save count made the
    newest (the late agent's port-dev-scripts/late/mkchap.py). Written under build/ only."""
    d = bytearray(open(src, 'rb').read())
    H = 64
    base = bytearray(d[H + slot:H + slot + 0x4000])
    if base[0x40:0x44] != b'FE8J' or base[0xb8:0xbc] != b'BMST':
        raise ValueError('save slot %#x is not a game slot' % slot)
    base[0xcc] = ch
    m = mapname.encode()[:0x17]
    base[0x2b0:0x2b0 + 0x18] = m + b'\0' * (0x18 - len(m))
    size = struct.unpack('>I', base[0x4c:0x50])[0]
    cnt = max(struct.unpack('>I', d[H + o + 0x48:H + o + 0x4c])[0]
              for o in (0x2000, 0x6000, 0xa000, 0xe000, 0x12000, 0x16000))
    base[0x48:0x4c] = struct.pack('>I', cnt + 1)
    base[0x50:0x54] = struct.pack('>I', zlib.crc32(bytes(base[0x70:size])) & 0xffffffff)
    d[H + 0x2000:H + 0x6000] = base
    open(dst, 'wb').write(d)



# Windows: no process groups; the game starts no children, so killing the one process is enough
_SESSION = {} if os.name == 'nt' else {'start_new_session': True}


def _kill(p):
    if os.name == 'nt':
        p.kill()
    else:
        os.killpg(p.pid, signal.SIGKILL)


def _have_sips():
    return shutil.which('sips') is not None


def _pil_pixels(img, w, h):
    img = img.convert('RGB').resize((w, h), Image.BOX)
    return list(img.getdata())


def thumb(png, out):
    """64x48 thumbnail -> list of (r, g, b): sips on macOS, Pillow elsewhere (Linux)"""
    if not _have_sips():
        try:
            return _pil_pixels(Image.open(png), 64, 48)
        except Exception:
            return []
    subprocess.run(['sips', '-s', 'format', 'bmp', '-z', '48', '64', png, '--out', out],
                   capture_output=True)
    d = open(out, 'rb').read()
    off, = struct.unpack('<I', d[10:14])
    w, h = struct.unpack('<ii', d[18:26])
    bpp, = struct.unpack('<H', d[28:30])
    step = bpp // 8
    row = (w * step + 3) & ~3
    px = []
    for y in range(abs(h)):
        for x in range(w):
            o = off + y * row + x * step
            px.append((d[o + 2], d[o + 1], d[o]))
    return px


def thumb_crop(png, out, box):
    """box (x, y, w, h) of a 640x480 shot cut out and scaled to a fifth -> list of (r, g, b)"""
    x, y, w, h = box
    if not _have_sips():
        try:
            return _pil_pixels(Image.open(png).crop((x, y, x + w, y + h)), max(1, w // 5), max(1, h // 5))
        except Exception:
            return []
    subprocess.run(['sips', '-s', 'format', 'bmp', '-c', str(h), str(w), '--cropOffset', str(y), str(x), png,
                    '--out', out], capture_output=True)
    subprocess.run(['sips', '-z', str(max(1, h // 5)), str(max(1, w // 5)), out], capture_output=True)
    return thumb(out, out)


def cropdiff(a, b, tmp, box):
    """mean channel difference of a screen region (small UI elements vanish in the 64x48 thumbnails)"""
    pa, pb = thumb_crop(a, tmp + '_ca.bmp', box), thumb_crop(b, tmp + '_cb.bmp', box)
    if len(pa) != len(pb) or not pa:
        return 255.0
    return sum(abs(x - y) for p, q in zip(pa, pb) for x, y in zip(p, q)) / (3.0 * len(pa))


def imgdiff(a, b, tmp):
    pa, pb = thumb(a, tmp + '_a.bmp'), thumb(b, tmp + '_b.bmp')
    if len(pa) != len(pb) or not pa:
        return 255.0
    return sum(abs(x - y) for p, q in zip(pa, pb) for x, y in zip(p, q)) / (3.0 * len(pa))


def wav_check(path, skip_s=15):
    """(ok, info): peaks after skip_s seconds must reach 2000 and the stream must have data"""
    if not os.path.exists(path):
        return False, 'no wav'
    d = open(path, 'rb').read()
    i = d.find(b'data')
    if i < 0:
        return False, 'bad wav'
    ch, rate = struct.unpack('<HI', d[22:28])
    pcm = d[i + 8:]
    n = len(pcm) // 2
    secs = n / max(1, ch * rate)
    a = struct.unpack('<%dh' % n, pcm[:n * 2])
    tail = a[int(skip_s * rate * ch):]
    peak = max((abs(x) for x in tail), default=0)
    return (peak >= 2000 and secs > skip_s), '%.0f s, peak %d after %d s' % (secs, peak, skip_s)


def frames(log):
    return [int(m.group(1)) for m in re.finditer(r'VIFlush (\d+)', log)]


def run_scenario(name, sc, accept, tag='', retry=False):
    d = os.path.join(OUT, name + tag)
    failed = None
    if retry:   # keep the log of the failed run as run.failed.log: a rare crash is hard to see twice
        try:
            failed = open(os.path.join(d, 'run.log'), 'rb').read()
        except OSError:
            pass
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(os.path.join(d, 'shots'))
    if failed is not None:
        open(os.path.join(d, 'run.failed.log'), 'wb').write(failed)
    card = os.path.join(d, 'card')
    os.makedirs(card)
    res = {'name': name + tag, 'fail': [], 'info': []}
    if sc.get('natural'):
        # a checkpoint card of our own playthrough from a new game (port-dev-scripts/late/chap-saves/natural)
        src = os.path.join(NATURAL, sc['natural'])
        gcis = [f for f in os.listdir(src) if f.endswith('.gci')] if os.path.isdir(src) else []
        if not gcis:
            res['skip'] = 'natural save %s not found (FE9_REGRESS_NATURAL)' % sc['natural']
            return res
        for f in gcis:
            shutil.copy(os.path.join(src, f), card)
    if sc.get('save'):
        src = os.path.join(SAVES, SAVE_BASE)
        if not os.path.exists(src):
            res['skip'] = 'saves not found (FE9_REGRESS_SAVES)'
            return res
        if sc.get('chapter'):
            ch, slot, mapname = sc['chapter']
            make_chapter_save(src, os.path.join(card, SAVE_BASE), ch, slot, mapname)
        else:
            shutil.copy(src, card)
    env = dict(os.environ)
    env.update({'FE9_DTV': '1',   # boot_logos sees the progressive prompt (os_dol.cpp VIGetDTVStatus)
                'FE9_CARD_DIR': card, 'FE9_USER_DIR': os.path.join(d, 'user'), 'FE9_GFX': os.environ.get('FE9_REGRESS_GFX', 'offscreen'),
                'FE9_LOG': 'stderr'})
    os.makedirs(env['FE9_USER_DIR'], exist_ok=True)
    if ASPECT != 'default':
        with open(os.path.join(env['FE9_USER_DIR'], 'settings.ini'), 'w') as f:
            f.write('graphics.aspect = %s\n' % ASPECT)
    for k, v in sc.get('env', {}).items():
        env[k] = v.replace('{dir}', d)
    shots = dict(sc.get('shots', {}))
    if shots:
        env['FE9_SHOT'] = ','.join(str(f) for f in sorted(set(shots.values())))
        env['FE9_SHOT_DIR'] = os.path.join(d, 'shots')
    if sc.get('ctl'):
        ctl = os.path.join(d, 'pad.ctl')
        lines = []
        for c in sc['ctl']:
            if c.startswith('shot '):
                lines.append('shot ' + os.path.join(d, 'shots', c[5:] + '.png'))
            else:
                lines.append(c)
        open(ctl, 'w').write('\n'.join(lines) + '\n')
        env['FE9_PAD_CTL'] = ctl
    before = None
    if sc.get('saved_selftest'):
        before = hashlib.sha1(open(os.path.join(card, SAVE_BASE), 'rb').read()).hexdigest()
    logp = os.path.join(d, 'run.log')
    t0 = time.time()
    with open(logp, 'wb') as lf:
        p = subprocess.Popen(WRAP + [BIN, FILES], cwd=ROOT, env=env, stdout=lf, stderr=subprocess.STDOUT,
                             **_SESSION)
        try:
            p.wait(timeout=sc.get('timeout', 300))
        except subprocess.TimeoutExpired:
            _kill(p)   # our own process (group) only
            p.wait()
            res['info'].append('timeout %ds' % sc.get('timeout', 300))
    res['secs'] = time.time() - t0
    log = open(logp, 'rb').read().decode('latin-1')
    for pat in sc.get('need', []):
        if not re.search(pat, log):
            res['fail'].append('missing: %s' % pat)
    for pat in FORBID + sc.get('forbid', []):
        m = re.search(pat, log)
        if m:
            res['fail'].append('found: %s' % log[max(0, m.start() - 0):m.end() + 60].split('\n')[0])
    fr = frames(log)
    if not fr or (fr[-1] <= fr[0] if len(fr) > 1 else fr[0] == 0):   # one progress line: a run under 20 s
        res['fail'].append('frames not advancing (%s)' % fr[-3:])
    else:
        # stall: the last 3 progress lines with the same frame count (unless after a known point)
        cut = len(log)
        if sc.get('stall_after'):
            m = re.search(sc['stall_after'], log)
            cut = m.start() if m else len(log)
        fr2 = frames(log[:cut])
        if len(fr2) >= 4 and fr2[-1] == fr2[-4]:
            res['fail'].append('stall at frame %d' % fr2[-1])
        res['info'].append('frames %d' % fr[-1])
    # screenshots
    refdir = os.path.join(OUT, 'ref', name)
    os.makedirs(refdir, exist_ok=True)
    allshots = dict(('%s' % k, os.path.join(d, 'shots', 'shot_%d.png' % v)) for k, v in shots.items())
    for c in sc.get('ctl', []):
        if c.startswith('shot '):
            allshots[c[5:]] = os.path.join(d, 'shots', c[5:] + '.png')
    for k, png in sorted(allshots.items()):
        ref = os.path.join(refdir, k + '.png')
        if not os.path.exists(png):
            res['fail'].append('no screenshot %s' % k)
            continue
        if sc.get('nocompare') or k in sc.get('noref', ()) or ASPECT != '4:3':
            continue
        if accept or not os.path.exists(ref):
            shutil.copy(png, ref)
            res['info'].append('ref %s written' % k)
            continue
        v = imgdiff(png, ref, os.path.join(d, 'cmp_' + k))
        if v > 14.0:
            res['fail'].append('screenshot %s differs (%.1f)' % (k, v))
        else:
            res['info'].append('%s %.1f' % (k, v))
        for ci, box in enumerate(sc.get('crops', {}).get(k, [])):
            v = cropdiff(png, ref, os.path.join(d, 'crop%d_%s' % (ci, k)), box)
            if v > 14.0:
                res['fail'].append('screenshot %s region %s differs (%.1f)' % (k, box, v))
            else:
                res['info'].append('%s@%d,%d %.1f' % (k, box[0], box[1], v))
    if sc.get('wav'):
        ok, info = wav_check(os.path.join(d, sc['wav']), 0)   # the title's music starts at once
        res['info'].append('wav ' + info)
        if not ok:
            res['fail'].append('wav: ' + info)
    if sc.get('saved_selftest'):
        gci = os.path.join(card, SAVE_BASE)
        after = hashlib.sha1(open(gci, 'rb').read()).hexdigest() if os.path.exists(gci) else None
        if after == before:
            res['fail'].append('save file unchanged')
        else:
            # second run: the game's own CRC check and the converter round trip on the written file
            st = os.path.join(d, 'selftest')
            os.makedirs(st, exist_ok=True)
            env2 = dict(env)
            for k in ('FE9_PAD_CTL', 'FE9_SHOT', 'FE9_SHOT_DIR'):
                env2.pop(k, None)
            env2.update({'FE9_SAVE_SELFTEST': gci, 'FE9_CARD_DIR': st, 'FE9_QUIT_FRAME': '900',
                         'FE9_USER_DIR': os.path.join(st, 'user')})
            with open(os.path.join(d, 'selftest.log'), 'wb') as lf:
                p = subprocess.Popen(WRAP + [BIN, FILES], cwd=ROOT, env=env2, stdout=lf, stderr=subprocess.STDOUT,
                                     **_SESSION)
                try:
                    p.wait(timeout=120)
                except subprocess.TimeoutExpired:
                    _kill(p)
                    p.wait()
            sl = open(os.path.join(d, 'selftest.log'), 'rb').read().decode('latin-1')
            m = re.search(r'fe9-save: selftest (OK|FAILED): .*', sl)
            if not m or m.group(1) != 'OK':
                res['fail'].append('selftest: %s' % (m.group(0) if m else 'no result'))
            else:
                res['info'].append(m.group(0).split(': ', 1)[1])
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-j', type=int, default=4)
    ap.add_argument('--only', help='regex over scenario names')
    ap.add_argument('--accept', action='store_true', help='(re)write the reference screenshots')
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--retry', type=int, default=1, help='rerun failed scenarios N times; a later pass is FLAKY')
    ap.add_argument('--repeat', type=int, default=1, help='run each scenario N times (stress: -j above the core count)')
    a = ap.parse_args()
    if Image is None and not _have_sips():
        sys.exit('regress: no screenshot comparison: install Pillow (python -m pip install pillow) or use sips')
    names = [n for n in SCEN if not a.only or re.search(a.only, n)]
    tags = [''] if a.repeat <= 1 else ['.%d' % k for k in range(a.repeat)]
    runs = [(n, t) for t in tags for n in names]
    if a.list:
        for n in names:
            print('%-15s %s' % (n, SCEN[n]['desc']))
        return 0
    if not os.path.exists(BIN):
        print('no binary %s (tools/port/host_build.sh --aurora DIR)' % BIN)
        return 2
    os.makedirs(OUT, exist_ok=True)
    with ThreadPoolExecutor(a.j) as ex:
        results = list(ex.map(lambda nt: run_scenario(nt[0], SCEN[nt[0]], a.accept and not nt[1], nt[1]), runs))
    for _ in range(a.retry):
        again = [i for i, r in enumerate(results) if r['fail'] and not r.get('skip')
                 and not SCEN[runs[i][0]].get('xfail')]
        if not again:
            break
        with ThreadPoolExecutor(a.j) as ex:
            redo = list(ex.map(lambda i: run_scenario(runs[i][0], SCEN[runs[i][0]], a.accept, runs[i][1], True), again))
        for i, r in zip(again, redo):
            if not r['fail']:
                r['flaky'] = '; '.join(results[i]['fail'])
            results[i] = r
    lines = []
    bad = 0
    for r in results:
        if r.get('skip'):
            st = 'SKIP'
        elif r['fail'] and SCEN[r['name'].split('.')[0]].get('xfail'):
            st = 'XFAIL'   # known failure (see the scenario's desc); not counted
        elif r['fail']:
            st = 'FAIL'; bad += 1
        elif SCEN[r['name'].split('.')[0]].get('xfail'):
            st = 'XPASS'   # a known failure passes now: update the scenario
        elif r.get('flaky'):
            st = 'FLAKY'
            r['info'].append('first run: ' + r['flaky'][:200])
        else:
            st = 'PASS'
        lines.append('%-5s %-15s %4.0fs  %s%s' % (st, r['name'], r.get('secs', 0), '; '.join(r['fail']),
                     ('' if not r['info'] else ('  [' + ', '.join(r['info']) + ']'))) + (r.get('skip') or ''))
    rep = '\n'.join(lines)
    print(rep)
    open(os.path.join(OUT, 'report.txt'), 'w').write(rep + '\n')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
