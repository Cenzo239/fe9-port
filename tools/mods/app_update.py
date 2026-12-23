#!/usr/bin/env python3
"""The game's updater ("Updates" in the mod menu, docs/port/UPDATE.md): asks GitHub for a newer
release, downloads this system's package, checks it and lays it out next to the installed one.
Run by the game (port/dol-extra/update.cpp) with the Python the package bundles; the game itself
swaps the files and restarts. Nothing here runs unless the player asked for it.

    app_update.py check --version 0.3.0 --platform linux
    app_update.py fetch --version 0.3.0 --platform linux --want 0.3.1 --dir DIR [--name NAME]

DIR      the folder that holds the installed game; the new files go to DIR/.fepor-update/new
NAME     what the game is called there (AppImage file / .app bundle; the player may have renamed it)

What must be true before the game may install a download:
  * the release is on github.com/Cenzo239/fe9-port, not a draft or a prerelease, and newer;
  * size and SHA-256 are the ones GitHub states for the file;
  * the new program starts on this computer and says it is that version (--fe9-version).

Lines for the game on stdout:
    FOUND <version> <bytes> | NONE | FAIL <text for the player>
    URL <release page>          NOTE <line of the release notes>
    PROGRESS <done> <total> | CHECKING | READY
The game cancels by closing its end of the pipe: the next line fails and the download is removed.

FE9_UPDATE_API=http://127.0.0.1:PORT (tests): another server; only this computer is accepted.
"""
import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
import unicodedata
import urllib.error
import urllib.parse
import urllib.request
import zipfile

REPO = 'Cenzo239/fe9-port'
ASSETS = {'linux': 'fepor-linux-x86_64.AppImage', 'macos': 'fepor-macOS-arm64.dmg', 'windows': 'fepor-windows-x64.zip'}
WORK = '.fepor-update'              # update.cpp kWork
DATA = 'Path of Radiance Data'      # the player's folder, never touched (update.cpp kData)
AGENT = 'fepor-updater'
CA_FILES = ('/etc/ssl/certs/ca-certificates.crt', '/etc/pki/tls/certs/ca-bundle.crt', '/etc/ssl/ca-bundle.pem',
            '/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem', '/etc/ssl/cert.pem')
MAX_NOTES = 150


class Problem(Exception):
    """what went wrong, for the player"""


def say(*a):
    print(*a, flush=True)


def log(*a):
    print(*a, file=sys.stderr, flush=True)


def test_server():
    u = os.environ.get('FE9_UPDATE_API', '')
    if not u:
        return ''
    if urllib.parse.urlsplit(u).hostname not in ('127.0.0.1', 'localhost', '::1'):
        raise Problem('FE9_UPDATE_API must be on this computer.')
    return u.rstrip('/')


def curl_program():
    """macOS and Windows: the system's curl knows the system's certificates, the bundled Python does not"""
    if sys.platform == 'darwin':
        return '/usr/bin/curl'
    if os.name == 'nt':
        return os.path.join(os.environ.get('SystemRoot', r'C:\Windows'), 'System32', 'curl.exe')
    return None


def no_window():
    return {'creationflags': 0x08000000} if os.name == 'nt' else {}   # CREATE_NO_WINDOW


def download(url, out, total=0, limit=0):
    """url into the file out; progress lines when total is known; stops above limit bytes"""
    offline = Problem('GitHub could not be reached. Check your internet connection and try again.')
    curl = curl_program()
    if curl:
        proto = '=https,http' if test_server() else '=https'
        p = subprocess.Popen([curl, '-fsSL', '--proto', proto, '--proto-redir', proto, '--connect-timeout', '20',
                              '--speed-limit', '1', '--speed-time', '60', '-A', AGENT, '-o', out, url],
                             stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, **no_window())
        try:
            while True:
                try:
                    p.wait(0.5)
                    break
                except subprocess.TimeoutExpired:
                    done = os.path.getsize(out) if os.path.exists(out) else 0
                    if limit and done > limit:
                        raise Problem('The download is larger than GitHub says. It was not used.')
                    if total:
                        say('PROGRESS %d %d' % (done, total))
        finally:
            if p.poll() is None:
                p.kill()
                p.wait()
        err = p.stderr.read().decode('utf-8', 'replace').strip()
        if p.returncode:
            log('curl %d: %s' % (p.returncode, err))
            if p.returncode == 22 and re.search(r'\b(403|429)\b', err):
                raise Problem('GitHub is not answering more questions right now. Try again in an hour.')
            raise offline
        return
    import ssl
    ctx = ssl.create_default_context()
    if not ctx.get_ca_certs():
        for f in CA_FILES:
            if os.path.isfile(f):
                ctx.load_verify_locations(cafile=f)
                break
    req = urllib.request.Request(url, headers={'User-Agent': AGENT})
    try:
        with urllib.request.urlopen(req, timeout=30, context=ctx) as r, open(out, 'wb') as f:
            done, last = 0, 0.0
            while True:
                b = r.read(1 << 16)
                if not b:
                    break
                f.write(b)
                done += len(b)
                if limit and done > limit:
                    raise Problem('The download is larger than GitHub says. It was not used.')
                if total and time.monotonic() - last > 0.2:
                    last = time.monotonic()
                    say('PROGRESS %d %d' % (done, total))
    except urllib.error.HTTPError as e:
        log('HTTP %d for %s' % (e.code, url))
        if e.code in (403, 429):
            raise Problem('GitHub is not answering more questions right now. Try again in an hour.')
        raise offline
    except (urllib.error.URLError, ssl.SSLError, TimeoutError, ConnectionError) as e:
        log('%s: %s' % (url, e))
        raise offline


def number(tag):
    """'v0.3.1' -> (0, 3, 1); None for anything else"""
    m = re.fullmatch(r'v?(\d{1,5}(?:\.\d{1,5}){1,3})', tag or '')
    if not m:
        return None
    n = [int(x) for x in m.group(1).split('.')]
    while len(n) > 2 and n[-1] == 0:   # 0.3.0 == 0.3
        n.pop()
    return tuple(n)


def newer_releases(current, platform, tmp):
    """the usable releases above current, newest first: (number, version text, asset, release)"""
    test = test_server()
    download((test or 'https://api.github.com') + '/repos/%s/releases?per_page=50' % REPO, tmp, limit=20 << 20)
    try:
        with open(tmp, encoding='utf-8') as f:
            rel = json.load(f)
        os.unlink(tmp)
        out = []
        for r in rel:
            n = number(r['tag_name'])
            if r['draft'] or r['prerelease'] or n is None or n <= number(current):
                continue
            for a in r['assets']:   # a release whose files are still being uploaded is not there yet
                if a['name'] == ASSETS[platform] and a['state'] == 'uploaded' and \
                        re.fullmatch(r'sha256:[0-9a-f]{64}', a.get('digest') or '') and int(a['size']) > 0:
                    out.append((n, r['tag_name'].lstrip('v'), a, r))
        return sorted(out, key=lambda t: t[0], reverse=True)
    except (ValueError, KeyError, TypeError) as e:
        log('unexpected answer: %r' % e)
        raise Problem('GitHub sent an answer the game does not understand. Open the download page instead.')


def plain(md):
    """release notes as lines for the game's menu font (ASCII). The part for people who download by
    hand (from "No game data included" or <!-- end of changes --> on) and tables are left out."""
    out = []
    for s in (md or '').splitlines():
        s = s.strip()
        if re.match(r'(\*\*)?No game data included|<!--\s*end of changes', s, re.I):
            break
        if s.startswith('|') or s.startswith('<!--') or re.fullmatch(r'[-*_]{3,}', s):
            continue
        s = re.sub(r'!\[[^\]]*\]\([^)]*\)', '', s)
        s = re.sub(r'\[([^\]]*)\]\([^)]*\)', r'\1', s)
        s = re.sub(r'^#+\s*', '', s)
        s = re.sub(r'^[*+-]\s+', '- ', s)
        s = re.sub(r'(\*\*|__|`)', '', s)
        s = re.sub(r'(?<!\w)[*_]([^*_]+)[*_](?!\w)', r'\1', s)
        for a, b in (('\u2013', '-'), ('\u2014', '-'), ('\u2018', "'"), ('\u2019', "'"), ('\u201c', '"'),
                     ('\u201d', '"'), ('\u2026', '...'), ('\u00df', 'ss')):
            s = s.replace(a, b)
        s = unicodedata.normalize('NFKD', s).encode('ascii', 'ignore').decode().strip()
        s = ''.join(c for c in s if c >= ' ')
        if s:
            out.append(s[:400])
    return out


def check(a, tmp):
    found = newer_releases(a.version, a.platform, tmp)
    if not found:
        say('NONE')
        return
    _, text, asset, rel = found[0]
    page = rel.get('html_url') or ''
    if page.startswith('https://github.com/%s/' % REPO):
        say('URL ' + page)
    lines = []
    for _, v, _, r in found:
        lines += ['Version ' + v] + plain(r.get('body'))
    for s in lines[:MAX_NOTES]:
        say('NOTE ' + s)
    say('FOUND %s %d' % (text, asset['size']))


def remove(p):
    if os.path.isdir(p) and not os.path.islink(p):
        shutil.rmtree(p, ignore_errors=True)
    elif os.path.lexists(p):
        os.unlink(p)


def unpack_windows(pack, work, new):
    tmp = os.path.join(work, 'unpack')
    with zipfile.ZipFile(pack) as z:
        for i in z.infolist():
            parts = i.filename.replace('\\', '/').split('/')
            if '..' in parts or ':' in i.filename or parts[0] == '':
                raise Problem('The download has an unexpected content. It was not used.')
        z.extractall(tmp)
    top = os.listdir(tmp)
    root = os.path.join(tmp, top[0]) if len(top) == 1 else ''
    if not os.path.isfile(os.path.join(root, 'fe9_host.exe')):
        raise Problem('The download has an unexpected content. It was not used.')
    os.makedirs(new)
    for n in os.listdir(root):
        if n != DATA:
            os.replace(os.path.join(root, n), os.path.join(new, n))
    remove(tmp)
    return os.path.join(new, 'fe9_host.exe')


def unpack_macos(pack, work, new, name):
    mnt = os.path.join(work, 'mnt')
    os.makedirs(mnt)
    os.makedirs(new)
    subprocess.run(['/usr/bin/hdiutil', 'attach', '-quiet', '-nobrowse', '-readonly', '-noautoopen', '-mountpoint', mnt, pack],
                   check=True, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL)
    try:
        apps = [n for n in os.listdir(mnt) if n.endswith('.app')]
        if len(apps) != 1:
            raise Problem('The download has an unexpected content. It was not used.')
        app = os.path.join(new, name)
        subprocess.run(['/usr/bin/ditto', os.path.join(mnt, apps[0]), app], check=True)
    finally:
        subprocess.run(['/usr/bin/hdiutil', 'detach', '-quiet', '-force', mnt], stdout=subprocess.DEVNULL)
    subprocess.run(['/usr/bin/codesign', '--verify', '--strict', app], check=True)
    return os.path.join(app, 'Contents', 'MacOS', 'fe9_host')


def starts(program, want):
    """does the new program start here (libraries, system version), and is it the version it should be?"""
    env = {k: v for k, v in os.environ.items()
           if k not in ('LD_LIBRARY_PATH', 'APPDIR', 'APPIMAGE', 'ARGV0', 'OWD') and not k.startswith('FE9_')}
    try:
        r = subprocess.run([program, '--fe9-version'], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.PIPE, timeout=120, env=env, cwd=os.path.dirname(program), **no_window())
    except (OSError, subprocess.TimeoutExpired) as e:
        log('trial start: %s' % e)
        return False
    got = r.stdout.decode('utf-8', 'replace').strip()
    log('trial start: exit %d, says %r, %s' % (r.returncode, got[:100], r.stderr.decode('utf-8', 'replace')[-500:]))
    return r.returncode == 0 and number(got) is not None and number(got) == number(want)


def fetch(a, tmp):
    work = os.path.join(a.dir, WORK)
    new = os.path.join(work, 'new')
    pack = os.path.join(work, ASSETS[a.platform])
    remove(work)
    os.makedirs(work)
    ok = False
    try:
        hit = [t for t in newer_releases(a.version, a.platform, tmp) if t[0] == number(a.want)]
        if not hit:
            raise Problem('This version is no longer on GitHub. Check for updates again.')
        _, text, asset, _ = hit[0]
        size, url = int(asset['size']), asset['browser_download_url']
        base = test_server() or 'https://github.com'
        if not url.startswith('%s/%s/releases/download/' % (base, REPO)):
            raise Problem('The download has an unexpected address. It was not used.')
        need = size if a.platform == 'linux' else size * 6
        if shutil.disk_usage(work).free < need + (100 << 20):
            raise Problem('There is not enough free disk space for the update (%d MB).' % ((need >> 20) + 100))
        download(url, pack, total=size, limit=size)
        say('CHECKING')
        h = hashlib.sha256()
        with open(pack, 'rb') as f:
            for b in iter(lambda: f.read(1 << 20), b''):
                h.update(b)
        if os.path.getsize(pack) != size or 'sha256:' + h.hexdigest() != asset['digest']:
            raise Problem('The download is damaged. It was not used. Try again.')
        if a.platform == 'windows':
            prog = unpack_windows(pack, work, new)
        elif a.platform == 'macos':
            prog = unpack_macos(pack, work, new, a.name)
        else:
            os.makedirs(new)
            prog = os.path.join(new, a.name)
            os.replace(pack, prog)
            os.chmod(prog, 0o755)
        remove(pack)
        if not starts(prog, text):
            raise Problem('Version %s does not start on this computer. Your version stays as it is.' % text)
        ok = True
        say('READY')
    finally:
        if not ok:
            remove(work)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('what', choices=('check', 'fetch'))
    ap.add_argument('--version', required=True, help='the installed version')
    ap.add_argument('--platform', required=True, choices=sorted(ASSETS))
    ap.add_argument('--tmp', required=True, help="folder for GitHub's answer (the game's user folder)")
    ap.add_argument('--want')
    ap.add_argument('--dir')
    ap.add_argument('--name')
    a = ap.parse_args()
    if number(a.version) is None or a.what == 'fetch' and not (a.dir and number(a.want)) or \
            a.what == 'fetch' and a.platform != 'windows' and (not a.name or os.path.basename(a.name) != a.name):
        ap.error('--version, and for fetch --want, --dir, --name')
    tmp = os.path.join(a.tmp, 'update-answer.json')
    try:
        (check if a.what == 'check' else fetch)(a, tmp)
        return 0
    except Problem as e:
        say('FAIL %s' % e)
    except (OSError, subprocess.SubprocessError, zipfile.BadZipFile) as e:
        log('%s: %r' % (a.what, e))
        try:
            say('FAIL The update could not be prepared (%s).' % type(e).__name__)
        except OSError:   # the game cancelled or has ended
            pass
    finally:
        remove(tmp)
    return 1


if __name__ == '__main__':
    sys.exit(main())
