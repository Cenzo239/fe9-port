#!/usr/bin/env python3
"""dolphin_ref.py: the original game in Dolphin as the port's visual reference (docs/port/P4_DOLPHIN.md).

    tools/port/dolphin_ref.py dtm  (--script S [--repeat P] [--repeat-until U] | --ctl FILE)
                                   --frames N -o OUT.dtm [--ppf K] [--lead L]
    tools/port/dolphin_ref.py run  --dtm OUT.dtm --out DIR --frames N [--keep A-B,C,..]
                                   [--save GCI] [--iso ISO] [--fast-disc]
    tools/port/dolphin_ref.py port --out DIR --shots A,B,.. (--script S .. | --ctl FILE) [--save GCI]
    tools/port/dolphin_ref.py pair --port P.png --dolphin DIR --near F [--win W] -o OUT.png
    tools/port/dolphin_ref.py scen NAME [--only-dolphin|--only-port|--only-pair]

dtm   converts the port's scripted input (pad_dol.cpp: FE9_PAD_SCRIPT "F:MASK[:N],..",
      FE9_PAD_REPEAT / FE9_PAD_REPEAT_UNTIL, or an FE9_PAD_CTL program file) into a Dolphin input
      movie (DTM, Source/Core/Core/Movie.h DTMHeader + 8-byte ControllerState per controller poll).
      The script is expanded in game frames (FE9_PAD_CLOCK=frames) and laid out per VI field
      with --frame-map (the port.log of a run with the same input, see frame_map); --ppf is
      the number of SI polls per field (19 for PoR) and --lead shifts the movie by L polls.
run   starts Dolphin (/Applications/Dolphin.app, or $DOLPHIN) in batch mode with its own user
      folder DIR/user (never the normal ~/Library/Application Support/Dolphin): 1x internal
      resolution, frame dump as PNG at the raw XFB size, unlimited speed, no audio output, GCI
      folder card in slot A holding a copy of --save (or empty), controller 1 from the DTM.
      Dumped frames outside --keep are deleted as they appear; the process it started is
      killed after frame N (only that PID). Frames: DIR/frames/framedump_<n>.png.
port  runs the port (build/port-gfx/fe9_host, FE9_GFX=offscreen, FE9_PAD_CLOCK=frames) with the
      same input and screenshots at the given frames: DIR/shot_<n>.png.
pair  picks the Dolphin frame nearest in content to the port shot within +-W frames of F
      (the two runs drift by loading times) and writes a side-by-side + |diff| composite, with
      the metrics (PSNR/SSIM via ffmpeg) on stdout.
scen  the comparison scenarios of P4_DOLPHIN.md (see SCEN): port run with FE9_TRACE_FRAMES=1,
      its frame map -> DTM, Dolphin run keeping +-WIN frames around each shot, pairs in
      build/dolphin-ref/<scen>/pairs/, report.txt. --only port|dolphin|pair redoes one step.

Images stay in build/dolphin-ref (game imagery: never committed). Saves are copied, never
modified in place.
"""
import argparse
import glob
import os
import re
import shlex
import shutil
import signal
import struct
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUTROOT = os.path.join(ROOT, 'build', 'dolphin-ref')
DOLPHIN = os.environ.get('DOLPHIN', '/Applications/Dolphin.app/Contents/MacOS/Dolphin')
ISO = os.environ.get('FE9_DISC', os.path.join(ROOT, '..', 'Fire Emblem - Path of Radiance (USA).nkit.iso'))
FILES = os.environ.get('FE9_REGRESS_FILES', os.path.join(ROOT, '..', 'extracted', 'files'))
SAVES = os.environ.get('FE9_REGRESS_SAVES', os.path.join(ROOT, '..', 'saves'))
BIN = os.environ.get('FE9_REGRESS_BIN', os.path.join(ROOT, 'build', 'port-gfx', 'fe9_host'))
SAVE_BASE = 'fire-emblem-path-of-radiance.24595.gci'

# ---- port input formats (pad_dol.cpp) -> per-frame button masks ----------------------------

CTL_KEYS = {'a': 0x100, 'b': 0x200, 'x': 0x400, 'y': 0x800, 'z': 0x10, 'r': 0x20, 'l': 0x40,
            's': 0x1000, 'start': 0x1000, 'up': 8, 'down': 4, 'left': 1, 'right': 2}


SIM_KEYS = {'X': 0x100, 'Space': 0x100, 'Z': 0x200, 'Backspace': 0x200, 'C': 0x400, 'S': 0x800,
            'D': 0x10, 'Q': 0x40, 'W': 0x20, 'Return': 0x1000, 'T': 8, 'G': 4, 'F': 1, 'H': 2}


def sim_to_script(sim):
    """FE9_INPUT_SIM "F:KEY[:N];.." with input.cpp's default keyboard bindings -> FE9_PAD_SCRIPT"""
    out = []
    for item in filter(None, (sim or '').split(';')):
        f = item.split(':')
        if f[1] not in SIM_KEYS:
            raise SystemExit('dolphin_ref: FE9_INPUT_SIM key %r has no default binding here' % f[1])
        out.append('%s:%04x%s' % (f[0], SIM_KEYS[f[1]], (':' + f[2]) if len(f) > 2 else ''))
    return ','.join(out)


def expand_script(script, repeat, repeat_until, nframes):
    """FE9_PAD_SCRIPT + FE9_PAD_REPEAT(_UNTIL), as scriptedButtons() in pad_dol.cpp"""
    presses, end = [], 0
    for item in filter(None, (script or '').split(',')):
        f = item.split(':')
        p = (int(f[0]), int(f[1], 16), int(f[2]) if len(f) > 2 else 6)
        presses.append(p)
        end = max(end, p[0] + p[2])
    if repeat and repeat < 20:
        repeat = 20
    out = [0] * nframes
    for n in range(nframes):
        b = 0
        for fr, m, c in presses:
            if fr <= n < fr + c:
                b |= m
        if repeat_until:
            if repeat and n < repeat_until and n % repeat >= repeat - 6:
                b |= 0x100
        elif repeat and n >= end and (n - end) % repeat >= repeat - 6:
            b |= 0x100
        out[n] = b
    return out


def expand_padlog(path, nframes):
    """FE9_PAD_LOG of a port run ("N MASK" at every change, N in game frames with
    FE9_PAD_CLOCK=frames) -> per-frame masks: replays a state-tied FE9_PAD_CTL run"""
    out, cur, last = [0] * nframes, 0, 0
    for line in open(path):
        f = line.split()
        if len(f) != 2:
            continue
        n, m = int(f[0]), int(f[1], 16)
        for i in range(last, min(n, nframes)):
            out[i] = cur
        cur, last = m, min(n, nframes)
    for i in range(last, nframes):
        out[i] = cur
    return out


def ctl_mask(w):
    m = 0
    for t in w.split('+'):
        if t in CTL_KEYS:
            m |= CTL_KEYS[t]
        elif t.startswith('0x') and len(t) > 2:
            m |= int(t, 16)
        else:
            return 0
    return m


def expand_ctl(lines, nframes):
    """FE9_PAD_CTL program (padCtl() in pad_dol.cpp: one queue step per PADRead; PoR reads the
    pad once per frame). Returns (masks, {shot name: frame}, {mark: frame})."""
    steps = []
    for line in lines:
        line = line.strip()
        if not line or line.startswith('#'):
            continue
        w, _, rest = line.partition(' ')
        rest = rest.strip()
        if w == 'wait':
            steps.append(['w', int(rest), 0, 0, ''])
        elif w in ('shot', 'mark'):
            steps.append([w[0], 0, 0, 0, rest])
        elif w == 'quit':
            steps.append(['q', 0, 0, 0, ''])
        else:
            times = 1
            if '*' in w:
                w, t = w.split('*')
                times = int(t)
            m = ctl_mask(w)
            if not m:
                raise SystemExit('dolphin_ref: unknown ctl command %r' % line)
            hold = int(rest) if rest else 4
            steps += [['p', hold, 4, m, ''] for _ in range(times)]
    out, shots, marks = [0] * nframes, {}, {}
    i = 0
    for n in range(nframes):
        b = 0
        while i < len(steps):
            s = steps[i]
            if s[0] == 's':
                shots[s[4]] = n
            elif s[0] == 'm':
                marks[s[4]] = n
            elif s[0] == 'q':
                marks['quit'] = n
                return out, shots, marks
            elif s[1]:          # hold (press) or wait (no buttons)
                s[1] -= 1
                b = s[3]
                break
            elif s[2]:
                s[2] -= 1
                break
            i += 1
        out[n] = b
    return out, shots, marks


# ---- DTM ------------------------------------------------------------------------------------

def controller_state(mask):
    b0 = ((mask & 0x1000 and 1) | (mask & 0x100 and 2) | (mask & 0x200 and 4) | (mask & 0x400 and 8)
          | (mask & 0x800 and 16) | (mask & 0x10 and 32) | (mask & 8 and 64) | (mask & 4 and 128))
    b1 = ((mask & 1 and 1) | (mask & 2 and 2) | (mask & 0x40 and 4) | (mask & 0x20 and 8)
          | 0x40)                                       # is_connected
    tl = 0xFF if mask & 0x40 else 0
    tr = 0xFF if mask & 0x20 else 0
    return bytes([b0, b1, tl, tr, 128, 128, 128, 128])


def dtm_header(nframes, ninputs, fast_disc):
    h = b'DTM\x1a' + b'GFEE01' + struct.pack('<?B?QQQQI', False, 1, False, nframes, ninputs, 0, 0, 0)
    h += b'fe9-dolphin-ref'.ljust(32, b'\0') + b'Metal'.ljust(16, b'\0') + b'HLE'.ljust(16, b'\0')
    h += b'\0' * 16                                     # md5: zero = not checked
    h += struct.pack('<Q', 1767225600)                  # RTC start 2026-01-01 00:00 UTC
    h += bytes([1,                                      # bSaveConfig: the settings below apply
                1, 0, 1, 1, 1 if fast_disc else 0,      # SkipIdle, DualCore, Progressive (as the port:
                                                        # VIGetDTVStatus 1), DSPHLE, FastDisc
                4,                                      # CPUCore JITARM64
                1, 1, 1, 0, 0, 0, 1,                    # EFBAccess, EFBCopy, SkipEFBCopyToRam, EFBCopyCache,
                                                        # EmulateFormatChanges, ImmediateXFB, SkipXFBCopyToRam
                1, 0, 0,                                # memcards (slot A), bClearSave, bongos
                0, 0, 0, 0, 0,                          # SyncGPU, NetPlay, PAL60, language (English), reserved3
                1, 1, 0, 0, 0, 0])                      # FollowBranch, UseFMA, GBA, Widescreen, country, clear byte
    h += b'\0' * 4 + b'\0' * 40 + b'\0' * 20 + struct.pack('<IIQ', 0, 0, (1 << 62))
    h += b'\0' * 11
    assert len(h) == 256, len(h)
    return h


def frame_map(port_log):
    """VI fields <-> game frames from a port run with FE9_TRACE_FRAMES=1: os_dol.cpp prints
    "VIWaitForRetrace xW, retrace R, VIFlush F" every 300 VIWaitForRetrace calls. PoR has three
    threads waiting for each retrace, so W / 3 counts fields the way the console spends them
    (the port's retrace R is wall time and also counts host stalls such as a slow load frame).
    Fields are Dolphin's clock: the pad is polled 19 times a field (SISetSamplingRate(1)) and,
    with SkipDuplicateXFBs off, every field is one dumped frame. Frames are the port's pad
    clock (FE9_PAD_CLOCK=frames, VIFlush). Movies run at 30 fps (two fields per frame), the
    progressive-mode switch waits ~90 fields without a frame."""
    pts = [(0, 0)]
    for m in re.finditer(r'VIWaitForRetrace x(\d+), retrace \d+, VIFlush (\d+)', open(port_log, errors='replace').read()):
        k, f = int(m.group(1)) // 3, int(m.group(2))
        if f >= pts[-1][1] and k > pts[-1][0]:
            pts.append((k, f))
    return pts


def frame_to_field(pts, f):
    for (k0, f0), (k1, f1) in zip(pts, pts[1:]):
        if f0 <= f < f1:
            return k0 + (k1 - k0) * (f - f0) // (f1 - f0)
    k0, f0 = pts[-1]
    return k0 + (f - f0)


def fields_to_masks(masks, pts):
    """per VI field: the mask of the game frame shown in it"""
    out = []
    for (r0, f0), (r1, f1) in zip(pts, pts[1:]):
        for k in range(r0, r1):
            f = f0 + (f1 - f0) * (k - r0) // (r1 - r0)
            out.append(masks[f] if f < len(masks) else 0)
    r0, f0 = pts[-1]
    out += masks[f0:]                       # after the trace: one field per frame
    return out


def write_dtm(path, masks, ppf=1, lead=0, pts=None):
    if pts:
        masks = fields_to_masks(masks, pts)
    polls = [0] * max(0, lead) + [m for m in masks for _ in range(ppf)]
    polls = polls[max(0, -lead):]
    polls += [0] * 36000                                 # idle tail: the movie never runs out first
    with open(path, 'wb') as f:
        f.write(dtm_header(len(masks), len(polls), True))
        f.write(b''.join(controller_state(m) for m in polls))


# ---- Dolphin run ----------------------------------------------------------------------------

DOLPHIN_INI = """[General]
ISOPaths = 0
[Analytics]
Enabled = False
PermissionAsked = True
[AutoUpdate]
UpdateTrack =
[Interface]
SkipNKitWarning = True
ConfirmStop = False
UsePanicHandlers = False
OnScreenDisplayMessages = False
ShowActiveTitle = False
[Display]
RenderToMain = False
Fullscreen = False
[Core]
SlotA = 8
SlotB = 255
SerialPort1 = 255
SIDevice0 = 6
SIDevice1 = 0
SIDevice2 = 0
SIDevice3 = 0
EmulationSpeed = 0.00000000
CPUThread = False
SkipIdle = True
DSPHLE = True
FastDiscSpeed = {fast}
SelectedLanguage = 0
EnableCheats = False
[DSP]
Backend = No Audio Output
Volume = 0
DSPThread = False
[Movie]
DumpFrames = True
DumpFramesSilent = True
PauseMovie = False
ShowInputDisplay = False
ShowRTC = False
ShowMovieWindow = False
"""
GFX_INI = """[Settings]
InternalResolution = 1
MSAA = 1
SSAA = False
DumpFramesAsImages = True
FrameDumpsResolutionType = 2
PNGCompressionLevel = 1
ShowFPS = False
ShowFrameCount = False
LogRenderTimeToFile = False
[Enhancements]
ForceTextureFiltering = 0
DisableCopyFilter = False
ArbitraryMipmapDetection = False
[Hacks]
VISkip = False
SkipDuplicateXFBs = False
"""


def parse_keep(spec):
    r = []
    for part in filter(None, (spec or '').split(',')):
        a, _, b = part.partition('-')
        r.append((int(a), int(b or a)))
    return r


def dolphin_run(dtm, out, nframes, keep, save, iso, fast_disc=True, timeout=2400, dedup=False, gdb=None,
                debug=False):
    user = os.path.join(out, 'user')
    if os.path.exists(user):
        shutil.rmtree(user)
    os.makedirs(os.path.join(user, 'Config'))
    with open(os.path.join(user, 'Config', 'Dolphin.ini'), 'w') as f:
        ini = DOLPHIN_INI.format(fast='True' if fast_disc else 'False')
        if gdb:   # Dolphin waits for the debugger before the first instruction (oracle/dolphin_gdb.py)
            ini = ini.replace('[General]\n', '[General]\nGDBPort = %d\n' % gdb[0], 1)
        f.write(ini)
    with open(os.path.join(user, 'Config', 'GFX.ini'), 'w') as f:
        f.write(GFX_INI if not dedup else GFX_INI.replace('SkipDuplicateXFBs = False', 'SkipDuplicateXFBs = True'))
    card = os.path.join(user, 'GC', 'USA', 'Card A')
    os.makedirs(card)
    if save:
        shutil.copy(save, os.path.join(card, os.path.basename(save)))
    frames = os.path.join(user, 'Dump', 'Frames')
    final = os.path.join(out, 'frames')
    if os.path.exists(final):
        shutil.rmtree(final)
    os.makedirs(final)
    log = open(os.path.join(out, 'dolphin.log'), 'w')
    cmd = [DOLPHIN, '-b', '-u', user, '-v', 'Metal', '-m', os.path.abspath(dtm), '-e', iso]
    if debug:
        cmd.insert(1, '-d')   # debugger mode: the JIT checks breakpoints (trace / hook / watch)
    p = subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
    gp = None
    if gdb:
        # the command file's {frames} is Dolphin's frame dump folder (for waitframe), {out} DIR
        gcmd = os.path.join(out, 'gdb.cmd')
        text = open(gdb[1]).read().replace('{frames}', shlex.quote(os.path.abspath(frames))).replace(
            '{out}', shlex.quote(os.path.abspath(out)))
        open(gcmd, 'w').write(text)
        gp = subprocess.Popen([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'oracle', 'dolphin_gdb.py'),
                               str(gdb[0]), gcmd], stdout=open(os.path.join(out, 'gdb.log'), 'w'),
                              stderr=subprocess.STDOUT, start_new_session=True)
    ranges = parse_keep(keep)
    t0, last, seen = time.time(), 0, 0
    try:
        while p.poll() is None and time.time() - t0 < timeout:
            time.sleep(0.5)
            names = os.listdir(frames) if os.path.isdir(frames) else []
            nums = sorted(int(m.group(1)) for m in (re.match(r'framedump_(\d+)\.png$', n) for n in names) if m)
            if not nums:
                continue
            top = nums[-1]
            for n in nums:
                if n >= top - 2:                           # possibly still being written
                    break
                src = os.path.join(frames, 'framedump_%d.png' % n)
                if any(a <= n <= b for a, b in ranges):
                    shutil.move(src, os.path.join(final, 'framedump_%d.png' % n))
                else:
                    os.remove(src)
            seen = top
            if time.time() - last > 20:
                print('dolphin_ref: frame %d (%.0f s)' % (top, time.time() - t0), flush=True)
                last = time.time()
            if top >= nframes + 3:
                break
    finally:
        if gp is not None and gp.poll() is None:
            gp.kill()
            gp.wait()
        if p.poll() is None:
            p.send_signal(signal.SIGTERM)
            try:
                p.wait(10)
            except subprocess.TimeoutExpired:
                p.kill()
                p.wait()
        log.close()
    for n in os.listdir(frames) if os.path.isdir(frames) else []:
        m = re.match(r'framedump_(\d+)\.png$', n)
        if m and any(a <= int(m.group(1)) <= b for a, b in ranges):
            shutil.move(os.path.join(frames, n), os.path.join(final, n))
    print('dolphin_ref: %d frames dumped, kept %d in %s' % (seen, len(os.listdir(final)), final))
    return seen


# ---- port run -------------------------------------------------------------------------------

def port_run(out, shots, env_in, save, quit_frame, timeout=3600):
    os.makedirs(out, exist_ok=True)
    card = os.path.join(out, 'card')
    if os.path.exists(card):
        shutil.rmtree(card)
    os.makedirs(card)
    if save:
        shutil.copy(save, os.path.join(card, os.path.basename(save)))
    env = dict(os.environ)
    env.update({'FE9_DTV': '1',   # keep the progressive prompt: the DTM timelines answer it
                'FE9_GFX': 'offscreen', 'FE9_AUDIO': 'null', 'FE9_PAD_CLOCK': 'frames',
                'FE9_CARD_DIR': card, 'FE9_CARD_NO_BACKUP': '1', 'FE9_USER_DIR': os.path.join(out, 'user'),
                'FE9_MOVIES': '1', 'FE9_TRACE_FRAMES': '1',
                'FE9_SHOT': ','.join(str(s) for s in shots), 'FE9_SHOT_DIR': out,
                'FE9_QUIT_FRAME': str(quit_frame), 'FE9_LOG': 'stderr'})
    env.update(env_in)
    # Dolphin shows 4:3; the port's default is 16:9
    os.makedirs(env['FE9_USER_DIR'], exist_ok=True)
    with open(os.path.join(env['FE9_USER_DIR'], 'settings.ini'), 'w') as f:
        f.write('graphics.aspect = 4:3\n')
    with open(os.path.join(out, 'port.log'), 'w') as log:
        p = subprocess.Popen([BIN, FILES], stdout=log, stderr=subprocess.STDOUT, env=env,
                             start_new_session=True)
        try:
            p.wait(timeout)
        except subprocess.TimeoutExpired:
            os.killpg(p.pid, signal.SIGKILL)
            p.wait()
    return p.returncode


# ---- comparison -----------------------------------------------------------------------------

def ffmpeg(*args):
    return subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-y'] + list(args),
                          capture_output=True, text=True)


def metrics(a, b, w=640, h=480):
    """PSNR / SSIM of a vs b, both scaled to w x h"""
    r = subprocess.run(['ffmpeg', '-hide_banner', '-i', a, '-i', b, '-lavfi',
                        '[0:v]scale=%d:%d:flags=bilinear,format=rgb24[a];[1:v]scale=%d:%d:flags=bilinear,format=rgb24[b];'
                        '[a][b]ssim;[0:v]scale=%d:%d,format=rgb24[c];[1:v]scale=%d:%d,format=rgb24[d];[c][d]psnr'
                        % (w, h, w, h, w, h, w, h), '-f', 'null', '-'], capture_output=True, text=True)
    s = re.search(r'SSIM .*All:([\d.]+)', r.stderr)
    p = re.search(r'PSNR .*average:([\d.inf]+)', r.stderr)
    return (float(s.group(1)) if s else 0.0), (float(p.group(1)) if p and p.group(1) != 'inf' else 99.0)


def best_frame(port_png, frames_dir, near, win):
    best = None
    cands = []
    for n in range(max(1, near - win), near + win + 1):
        f = os.path.join(frames_dir, 'framedump_%d.png' % n)
        if os.path.exists(f):
            cands.append((n, f))
    step = max(1, len(cands) // 40)
    coarse = [(metrics(port_png, f, 160, 120)[0], n, f) for n, f in cands[::step]]
    if not coarse:
        return None
    _, n0, _ = max(coarse)
    for n, f in cands:
        if abs(n - n0) <= step:
            s = metrics(port_png, f, 160, 120)[0]
            if best is None or s > best[0]:
                best = (s, n, f)
    return best


def composite(port_png, dol_png, out_png):
    """port | dolphin | 4x |diff|, all at 640x480"""
    r = ffmpeg('-i', port_png, '-i', dol_png, '-filter_complex',
               '[0:v]scale=640:480:flags=neighbor,format=rgb24,split[a][a2];'
               '[1:v]scale=640:480:flags=neighbor,format=rgb24,split[b][b2];'
               '[a2][b2]blend=all_mode=difference,lutrgb=r=min(val*4\\,255):g=min(val*4\\,255):b=min(val*4\\,255)[d];'
               '[a][b][d]hstack=inputs=3', '-frames:v', '1', out_png)
    if r.returncode:
        sys.stderr.write(r.stderr)


# ---- scenarios ------------------------------------------------------------------------------
# Each: input (ctl program, frame based on both sides), shots {name: frame}; the Dolphin side
# keeps +-WIN frames around each shot and pair() picks the closest. Waits are generous so loads
# finish within them on both (Dolphin: fast disc speed).

WIN = 90
DUMP_OFFSET = -80   # Dolphin dump index - VI field (the first ~80 fields have no XFB; base_save pairs)
NEWGAME_PAD = ('700:1000,8430:0200,8470:0200,8510:0200,8550:0200,9000:0100,9060:0002,9100:0002,'
               '9140:0002,9180:0002,9220:0002,9260:0008,9320:0100,9460:0004,9520:0100,' +
               ','.join('%d:0100' % r for r in range(9700, 15000, 150)))
# Ike's turn after the tutorial: status (Y, B), select (A), stay (A), Items (A) -> item menu, back (B), Wait
# (down, A) -> enemy phase; Boyd's talk, then A every 60 frames through the enemy phase
NEWGAME_TAIL = ','.join([x for x in NEWGAME_PAD.split(',') if int(x.split(':')[0]) < 14400] +
                        ['14420:0800', '14600:0200', '14700:0100', '14850:0100', '14950:0100', '15100:0200', '15150:0004',
                         '15200:0100'] + ['%d:0100' % f for f in range(15600, 19100, 60)])
LOAD = '700:Return;2550:Return;3150:Space;3300:G;3340:G;3380:G;3450:Space'
BOOT_TO_FILEMENU = ['wait 700', 's', 'wait 900', 's', 'wait 500', 's', 'wait 200', 'a', 'wait 200']

# The port asks "Enable Progressive Mode?" at every boot (VIGetDTVStatus 1, OSGetProgressiveMode 1
# in os_dol.cpp); Dolphin asks only when B is held at boot (fn_800DFAE0: DTV and (progressive
# flag or B)). Dolphin holds B for the first 600 frames (DOLPHIN_BOOT), both answer Yes with A at
# 650, so both timelines match from the start.
DOLPHIN_BOOT = '0:0200:600'
BOOT = '150:1000,650:0100'
# -> title (skip the opening movie) -> Start -> file menu: Restart Chapter -> slot 4 (Enzo's
# save at the base) -> base menu at ~1950
TO_BASE = BOOT + ',1100:1000,1400:1000,1600:0100,1750:0004,1790:0004,1830:0004,1900:0100'

# name: input (script / sim / ctl, the port's formats; port_script / dolphin_script only on one
# side), save (Enzo's base save copied to the card), frames (run length), shots {name: port
# frame or (port frame, Dolphin frame)}
SCEN = {
    'boot': dict(script=BOOT, frames=4100, shots={'progressive': 620, 'title': 4000, 'movie': 2000}),
    'newgame': dict(script=NEWGAME_TAIL, repeat=30, repeat_until=8400, frames=19100, dedup=True,
                    shots={'filemenu': 1100, 'newgame': 1200, 'talk_prologue': 5300, 'talk_boyd': 6500,
                           'tutorial': 8700, 'moverange_tut': 9900, 'ike_cursor': 14300,
                           'ike_status': 14520, 'moverange': 14780, 'unitmenu': 14920, 'itemmenu': 15050,
                           'wait_menu': 15180, 'enemyphase': 15270, 'enemy_talk': 15500,
                           'enemy_1': 15800, 'enemy_2': 16200, 'enemy_3': 16600, 'enemy_4': 17000,
                           'demo_1': 17400, 'demo_2': 17800, 'demo_3': 18200, 'demo_4': 18600, 'demo_5': 19000}),
    'base_status': dict(script=TO_BASE + ',2350:0004,2450:0100,2750:0100,3050:0800,3450:0002,3850:0002',
                        save=True, frames=4200,
                        shots={'base': 2200, 'manage': 2600, 'awardexp': 2950, 'status1': 3300,
                               'status2': 3700, 'status3': 4100}),
    'base_unitlist': dict(script=TO_BASE + ',2350:0004,2450:0100,2750:0100,3050:0400', save=True,
                          frames=3450, shots={'unitlist': 3350}),
    'base_outfit': dict(script=TO_BASE + ',2350:0100,2650:0100', save=True, frames=3000,
                        shots={'outfit_menu': 2550, 'outfit': 2900}),
    'base_support': dict(script=TO_BASE + ',2350:0004,2390:0004,2450:0100,2850:0100', save=True,
                         frames=3100, shots={'support': 2750, 'support2': 3050}),
    'base_save': dict(script=TO_BASE + ',2350:0004,2390:0004,2430:0004,2470:0004,2550:0100,2750:0100',
                      save=True, frames=3000, shots={'savemenu': 2520, 'slots': 2700, 'confirm': 2900}),
}


def scen_masks(sc, nframes):
    if sc.get('ctl'):
        return expand_ctl(sc['ctl'], nframes)[0]
    script = ','.join(filter(None, [sc.get('script'), sim_to_script(sc.get('sim')),
                                    sc.get('dolphin_script', DOLPHIN_BOOT)]))
    return expand_script(script, sc.get('repeat', 0), sc.get('repeat_until', 0), nframes)


def scen_run(name, only, ppf=19, lead=171):
    sc = SCEN[name]
    out = os.path.join(OUTROOT, name)
    pdir, ddir, cdir = (os.path.join(out, d) for d in ('port', 'dolphin', 'pairs'))
    save = os.path.join(SAVES, SAVE_BASE) if sc.get('save') else None
    if only in (None, 'port'):
        env = {}
        script = ','.join(filter(None, [sc.get('script'), sim_to_script(sc.get('sim')), sc.get('port_script')]))
        if script:
            env['FE9_PAD_SCRIPT'] = script
        if sc.get('repeat'):
            env['FE9_PAD_REPEAT'] = str(sc['repeat'])
        if sc.get('repeat_until'):
            env['FE9_PAD_REPEAT_UNTIL'] = str(sc['repeat_until'])
        if sc.get('ctl'):
            os.makedirs(pdir, exist_ok=True)
            ctl = os.path.join(pdir, 'pad.ctl')
            open(ctl, 'w').write('\n'.join(sc['ctl']) + '\n')
            env['FE9_PAD_CTL'] = ctl
        print('dolphin_ref: %s: port run' % name, flush=True)
        port_run(pdir, sorted(v[0] if isinstance(v, tuple) else v for v in sc['shots'].values()),
                 env, save, sc['frames'])
    # Dolphin dumps one frame per field: a port frame's Dolphin frame is its field
    pts = frame_map(os.path.join(pdir, 'port.log'))
    # dedup: Dolphin dumps only new XFBs (one per game frame, like the port's VIFlush count);
    # better for long A-mashed runs through movies (newgame)
    dedup = sc.get('dedup', False)
    shots = {k: (v if isinstance(v, tuple) else (v, v if dedup else frame_to_field(pts, v) + DUMP_OFFSET))
             for k, v in sc['shots'].items()}
    if only in (None, 'dolphin'):
        os.makedirs(out, exist_ok=True)
        dtm = os.path.join(out, 'input.dtm')
        write_dtm(dtm, scen_masks(sc, sc['frames'] + 600), ppf, lead, pts)
        keep = ','.join('%d-%d' % (max(1, d - WIN), d + WIN) for _, d in shots.values())
        print('dolphin_ref: %s: Dolphin run' % name, flush=True)
        dolphin_run(dtm, ddir, max(d for _, d in shots.values()) + WIN, keep, save, ISO, dedup=dedup)
    os.makedirs(cdir, exist_ok=True)
    lines = []
    for shot, (f, df) in sorted(shots.items(), key=lambda x: x[1]):
        png = os.path.join(pdir, 'shot_%d.png' % f)
        if not os.path.exists(png):
            lines.append('%-16s port frame %5d: no port shot' % (shot, f))
            continue
        b = best_frame(png, os.path.join(ddir, 'frames'), df, WIN)
        if not b:
            lines.append('%-16s port frame %5d: no Dolphin frames' % (shot, f))
            continue
        ssim, psnr = metrics(png, b[2])
        comp = os.path.join(cdir, '%s.png' % shot)
        composite(png, b[2], comp)
        lines.append('%-16s port %5d  dolphin %5d (%+4d)  SSIM %.3f  PSNR %5.2f  %s'
                     % (shot, f, b[1], b[1] - f, ssim, psnr, os.path.relpath(comp, ROOT)))
    rep = '\n'.join(lines) + '\n'
    open(os.path.join(out, 'report.txt'), 'w').write(rep)
    print(rep, end='')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    d = sub.add_parser('dtm')
    d.add_argument('--script')
    d.add_argument('--repeat', type=int, default=0)
    d.add_argument('--repeat-until', type=int, default=0)
    d.add_argument('--ctl')
    d.add_argument('--sim')
    d.add_argument('--frames', type=int, required=True)
    d.add_argument('--ppf', type=int, default=19)
    d.add_argument('--lead', type=int, default=171)
    d.add_argument('--frame-map', help='port.log of a FE9_TRACE_FRAMES=1 run with the same input')
    d.add_argument('--padlog', help='FE9_PAD_LOG of that run: replay its input')
    d.add_argument('-o', required=True)
    r = sub.add_parser('run')
    r.add_argument('--dtm', required=True)
    r.add_argument('--out', required=True)
    r.add_argument('--frames', type=int, required=True)
    r.add_argument('--keep', default='')
    r.add_argument('--save')
    r.add_argument('--iso', default=ISO)
    r.add_argument('--slow-disc', action='store_true')
    r.add_argument('--dedup', action='store_true', help='dump new XFBs only (Dolphin frame = game frame)')
    r.add_argument('--gdb', type=int, help='GDB stub port: run oracle/dolphin_gdb.py with --gdb-cmds')
    r.add_argument('--gdb-cmds', help='dolphin_gdb.py command file ({frames}, {out} substituted)')
    r.add_argument('--debug', action='store_true', help='Dolphin -d (needed for breakpoints)')
    p = sub.add_parser('port')
    p.add_argument('--out', required=True)
    p.add_argument('--shots', required=True)
    p.add_argument('--script')
    p.add_argument('--repeat', type=int, default=0)
    p.add_argument('--repeat-until', type=int, default=0)
    p.add_argument('--ctl')
    p.add_argument('--sim')
    p.add_argument('--env', action='append', default=[])
    p.add_argument('--save')
    p.add_argument('--quit', type=int, default=0)
    c = sub.add_parser('pair')
    c.add_argument('--port', required=True)
    c.add_argument('--dolphin', required=True)
    c.add_argument('--near', type=int, required=True)
    c.add_argument('--win', type=int, default=WIN)
    c.add_argument('-o', required=True)
    sc = sub.add_parser('scen')
    sc.add_argument('names', nargs='*')
    sc.add_argument('--only', choices=['port', 'dolphin', 'pair'])
    a = ap.parse_args()

    if a.cmd == 'scen':
        for n in a.names or sorted(SCEN):
            scen_run(n, a.only)
        return

    if a.cmd == 'dtm':
        if a.padlog:
            masks = expand_padlog(a.padlog, a.frames)
        elif a.ctl:
            masks, shots, marks = expand_ctl(open(a.ctl).read().splitlines(), a.frames)
            for k, v in sorted(shots.items(), key=lambda x: x[1]):
                print('shot %s %d' % (k, v))
            for k, v in sorted(marks.items(), key=lambda x: x[1]):
                print('mark %s %d' % (k, v))
        else:
            script = ','.join(filter(None, [a.script, sim_to_script(a.sim)]))
            masks = expand_script(script, a.repeat, a.repeat_until, a.frames)
        pts = frame_map(a.frame_map) if a.frame_map else None
        write_dtm(a.o, masks, a.ppf, a.lead, pts)
        print('dolphin_ref: %s, %d frames%s' % (a.o, a.frames, ', %d map points (last: field %d = frame %d)'
                                               % ((len(pts),) + pts[-1]) if pts else ''))
    elif a.cmd == 'run':
        dolphin_run(a.dtm, a.out, a.frames, a.keep, a.save, a.iso, not a.slow_disc, dedup=a.dedup,
                    gdb=(a.gdb, a.gdb_cmds) if a.gdb else None, debug=a.debug)
    elif a.cmd == 'port':
        shots = [int(x) for x in a.shots.split(',')]
        env = {}
        if a.ctl:
            env['FE9_PAD_CTL'] = os.path.abspath(a.ctl)
        script = ','.join(filter(None, [a.script, sim_to_script(a.sim)]))
        if script:
            env['FE9_PAD_SCRIPT'] = script
        for kv in a.env:
            k, _, v = kv.partition('=')
            env[k] = v
        if a.repeat:
            env['FE9_PAD_REPEAT'] = str(a.repeat)
        if a.repeat_until:
            env['FE9_PAD_REPEAT_UNTIL'] = str(a.repeat_until)
        rc = port_run(a.out, shots, env, a.save, a.quit or max(shots) + 30)
        print('dolphin_ref: port exit %s' % rc)
    elif a.cmd == 'pair':
        b = best_frame(a.port, a.dolphin, a.near, a.win)
        if not b:
            raise SystemExit('no Dolphin frames near %d' % a.near)
        ssim, psnr = metrics(a.port, b[2])
        composite(a.port, b[2], a.o)
        print('pair %s: dolphin frame %d (offset %+d) SSIM %.4f PSNR %.2f -> %s'
              % (os.path.basename(a.port), b[1], b[1] - a.near, ssim, psnr, a.o))


if __name__ == '__main__':
    main()
