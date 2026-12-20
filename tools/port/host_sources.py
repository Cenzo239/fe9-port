#!/usr/bin/env python3
"""List the game sources that the native whole-game build (fe9_host, P2) compiles.

Candidates: every C/C++ file under src/game (region units, console.cpp, gamemain.cpp,
wip/ drafts) and src/fepor (auto/ units, merged units with second copies). Each is checked
with `clang -fsyntax-only` and the host flags of its group (port/CMakeLists.txt); files that
clang rejects are left out (their functions come from another file or become stubs).

Per file:
  group     game (-Iinclude -Iinclude/libc -Isrc/game), fepor (-Iinclude/fepor), fepor_new
            (-Iinclude/fepor_new), taken from build.ninja (this checkout, else ../decomp),
            else from the path; the fepor groups also get build/GFEE01/include
  language  .cpp -> C++; a .c file with `#pragma cplusplus` -> one C++ TU made by
            tools/port/cxx_wrap.py (C regions in extern "C"), written to
            <out dir>/cxxwrap/<path>.cpp and compiled with -I<the file's directory>;
            other .c -> C (gnu99)
  main      a file that defines the game's main() (gamemain.cpp and the merged fepor units
            that copy it) gets -Dmain=fe9_game_main; host_link.py maps it back
Results are cached per file (content + headers + cxx_wrap.py + flags) in <out dir>/srccheck/.

Output: a CMake list file (FE9_HOST_SOURCES, FE9_HOST_FILE_OPTS) and a TSV report.

  tools/port/host_sources.py [--out build/port-host/sources.cmake] [-j N] [--clang clang]
"""
import argparse, concurrent.futures as cf, glob, hashlib, os, re, subprocess, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
MAIN = os.path.join(os.path.dirname(ROOT), 'decomp')
HERE = os.path.dirname(os.path.abspath(__file__))
# Windows: forward slashes everywhere (group lookup by path, #line strings)
if os.sep == '\\':
    ROOT = ROOT.replace('\\', '/')
    _fe9_relpath = os.path.relpath
    os.path.relpath = lambda *a, **k: _fe9_relpath(*a, **k).replace('\\', '/')
    _fe9_join = os.path.join
    os.path.join = lambda *a: _fe9_join(*a).replace('\\', '/')

# keep in sync with FE9_GAME_FLAGS in port/CMakeLists.txt (warnings do not matter here)
# (the warning options too: some clang warnings are errors by default, -Waddress-of-temporary)
GAME_FLAGS = ['-funsigned-char', '-DNO_ANSI_KEYWORDS', '-fms-extensions', '-fms-compatibility', '-include', 'mwcc_compat.h',
              '-fno-strict-aliasing', '-fwrapv', '-fno-exceptions', '-DVERSION_GFEE01',
              '-Wno-unknown-pragmas', '-Wno-deprecated-non-prototype', '-Wno-microsoft-cast',
              '-Wno-int-conversion', '-Wno-incompatible-pointer-types', '-Wno-implicit-function-declaration',
              '-Wno-return-type', '-Wno-main-return-type', '-Wno-pointer-sign', '-Wno-register',
              '-Wno-incompatible-library-redeclaration', '-Wno-comment', '-fno-zero-initialized-in-bss',
              '-Wno-#warnings']
if sys.platform.startswith('linux'):
    # libstdc++'s <type_traits> names char16_t, which -fms-compatibility makes a keyword only from
    # MSVC 19 on (libc++ on macOS does not need it); no _MSC_VER on a Linux target. And as in CMake
    # (FE9_LINUX): -fno-strict-return / -fno-delete-null-pointer-checks
    GAME_FLAGS += ['-fno-stack-protector', '-mavx', '-mfma', '-ffp-contract=on', '-fms-compatibility-version=19', '-fno-strict-return', '-fno-delete-null-pointer-checks',
                   '-Wno-ignored-attributes']
elif sys.platform == 'win32':
    # LLVM-MinGW (FE9_WIN in CMake): __GNUC__ for the MinGW headers instead of an MSVC version
    GAME_FLAGS += ['-fno-stack-protector', '-mavx', '-mfma', '-ffp-contract=on', '-fgnuc-version=4.2.1', '-fno-strict-return', '-fno-delete-null-pointer-checks',
                   '-Wno-ignored-attributes']
C_FLAGS = ['-x', 'c', '-std=gnu99']
CXX_FLAGS = ['-x', 'c++', '-std=gnu++17', '-fno-rtti']
PRAGMA_CXX = re.compile(r'^\s*#\s*pragma\s+cplusplus\b', re.M)
MAIN_DEF = re.compile(r'^[A-Za-z_][\w \t\*]*\bmain\s*\([^;{]*\)\s*\{', re.M)


def gen_include():
    for base in (ROOT, MAIN):
        d = os.path.join(base, 'build', 'GFEE01', 'include')
        if os.path.isdir(d):
            return d
    return os.path.join(ROOT, 'build', 'GFEE01', 'include')


def group_flags(group):
    """include path / defines of a flag group (MWCC flags of configure.py, host form)"""
    if group == 'game':
        inc = ['include', 'include/libc', 'src/game']
        return ['-I' + os.path.join(ROOT, i) for i in inc]
    inc = 'include/fepor_new' if group == 'fepor_new' else 'include/fepor'
    # host_tu.py header copies (GameCube-layout structs) first
    hdr = [] if os.environ.get('HTU_NO_HDR') else ['-I' + os.path.join(ROOT, 'build', 'port-host', 'tu', 'hdr', inc)]
    return hdr + ['-I' + os.path.join(ROOT, inc), '-I' + gen_include(), '-DBUILD_VERSION=0', '-DNDEBUG=1']


def ninja_groups():
    """source path -> flag group, from build.ninja (MWCC build)"""
    p = next((q for q in (os.path.join(ROOT, 'build.ninja'), os.path.join(MAIN, 'build.ninja')) if os.path.exists(q)), None)
    out = {}
    if not p:
        return out
    txt = open(p, errors='replace').read().replace('$\n', '')
    for blk in txt.split('\nbuild ')[1:]:
        head = blk.split('\n', 1)[0]
        m = re.search(r':\s*mwcc\w*\s+(src/\S+)', head)
        if not m:
            continue
        if 'include/fepor_new' in blk:
            g = 'fepor_new'
        elif 'include/fepor' in blk:
            g = 'fepor'
        else:
            g = 'game'
        out[m.group(1)] = g
    return out


def kind(rel):
    if '/wip/' in rel:
        return 'wip'
    if rel.startswith('src/fepor/'):
        return 'fepor'
    return 'game'


def headers_hash():
    h = hashlib.sha1()
    pats = ('include/**/*.h', 'src/game/**/*.h', 'src/fepor/**/*.h', 'port/include/**/*.h')
    for pat in pats:
        for p in sorted(glob.glob(os.path.join(ROOT, pat), recursive=True)):
            st = os.stat(p)
            h.update(('%s %d %d\n' % (p, st.st_size, st.st_mtime_ns)).encode())
    for p in sorted(glob.glob(os.path.join(gen_include(), '**', '*'), recursive=True)):
        if os.path.isfile(p):
            h.update(open(p, 'rb').read())
    for f in (os.path.abspath(__file__), os.path.join(HERE, 'cxx_wrap.py')):
        h.update(open(f, 'rb').read())
    return h.hexdigest()


def skip_files(outdir):
    """files the host build leaves out: tools/port/host_skip.txt (one path per line, `#`
    comments) and <out dir>/compile_failed.txt (files that passed the syntax check but failed to
    compile, written by host_build.sh)"""
    out = {}
    for p, why in ((os.path.join(HERE, 'host_skip.txt'), 'host_skip.txt'),
                   (os.path.join(outdir, 'compile_failed.txt'), 'compile failed')):
        if os.path.exists(p):
            for l in open(p):
                l = l.split('#', 1)[0].strip()
                if l:
                    out[l] = why
    return out


TU_EXTRA = ['-Wno-register', '-Wno-c++11-narrowing', '-Wno-writable-strings',
            '-Wno-dangling', '-Wno-error=return-type']   # host_tu.py HOST_EXTRA


def load_tu_status():
    """files host_tu.py made compile: rel -> (language, generated TU path)"""
    st = os.path.join(ROOT, 'build/port-host/tu/status.tsv')
    out = {}
    if not os.path.exists(st):
        return out
    for l in open(st):
        f = l.rstrip('\n').split('\t')
        if len(f) < 3 or f[0] == 'file' or f[2] != 'ok':
            continue
        rel, lang = f[0], f[1]
        gen = os.path.join(ROOT, 'build/port-host/tu/gen', rel + ('.cpp' if lang == 'c++' and not rel.endswith('.cpp') else ''))
        if os.path.exists(gen):
            out[rel] = (lang, gen)
    return out


class Ctx:
    tu_ok = {}
    wrap_dir = None
    cache = None
    hh = None
    clang = 'clang'
    groups = {}
    wrap_key = None


def wrapped(rel, text):
    """C++ TU of a file with `#pragma cplusplus` (tools/port/cxx_wrap.py), regenerated when the
    source or cxx_wrap.py changes"""
    w = os.path.join(Ctx.wrap_dir, rel + '.cpp')
    key = hashlib.sha1(Ctx.wrap_key.encode() + text).hexdigest()
    kp = w + '.key'
    if os.path.exists(w) and os.path.exists(kp) and open(kp).read() == key:
        return w
    os.makedirs(os.path.dirname(w), exist_ok=True)
    r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'cxx_wrap.py'), os.path.join(ROOT, rel), w],
                       capture_output=True, text=True)
    if r.returncode != 0 or not os.path.exists(w):
        raise RuntimeError('cxx_wrap.py failed: ' + (r.stderr.strip().splitlines() or ['?'])[-1])
    with open(kp, 'w') as f:
        f.write(key)
    return w


def plan(rel):
    """-> (source path to compile, language flags, file options, info dict)"""
    text = open(os.path.join(ROOT, rel), 'rb').read()
    s = text.decode('latin-1')
    group = Ctx.groups.get(rel) or ('fepor' if rel.startswith('src/fepor/') else 'game')
    opts = group_flags(group)
    src = os.path.join(ROOT, rel)
    lang = 'cxx' if rel.endswith(('.cpp', '.cp')) else 'c'
    tu = Ctx.tu_ok.get(rel)
    if tu:
        # host TU from tools/port/host_tu.py (language choice + host-only rewrites)
        tlang, gen = tu
        src = gen
        lang = 'cxx-tu' if tlang == 'c++' else 'c-tu'
        opts = opts + TU_EXTRA + ['-I' + os.path.dirname(os.path.join(ROOT, rel))]
        # every TU (host_tu.py checks them so): a C++ TU cannot even declare `void main()`
        opts = opts + ['-Dmain=fe9_game_main']
        return src, (C_FLAGS if tlang == 'c' else CXX_FLAGS), opts, {'group': group, 'lang': lang}, text
    if lang == 'c' and PRAGMA_CXX.search(s):
        lang = 'cxx-wrap'
        src = wrapped(rel, text)
        opts = opts + ['-I' + os.path.dirname(os.path.join(ROOT, rel))]
    if MAIN_DEF.search(s):
        opts = opts + ['-Dmain=fe9_game_main']
    return src, (C_FLAGS if lang == 'c' else CXX_FLAGS), opts, {'group': group, 'lang': lang}, text


def check(rel):
    try:
        src, lang, opts, info, text = plan(rel)
    except Exception as e:   # cxx_wrap failure
        return rel, None, None, {'group': '?', 'lang': 'cxx-wrap'}, 'error\tcxx_wrap: %s' % e
    cmd = ([] if sys.platform == 'win32' else ['nice', '-n', '10']) + [Ctx.clang, '-fsyntax-only'] + lang + GAME_FLAGS + opts + \
          ['-I', os.path.join(ROOT, 'port', 'include'), src]
    body = text if src == os.path.join(ROOT, rel) else text + open(src, 'rb').read()
    key = hashlib.sha1((Ctx.hh + ' '.join(cmd[4:])).encode() + body).hexdigest()
    cp = os.path.join(Ctx.cache, key)
    if os.path.exists(cp):
        return rel, src, opts, info, open(cp).read()
    r = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
    if r.returncode == 0:
        res = 'ok'
    else:
        errs = [l for l in r.stderr.splitlines() if 'error:' in l]
        first = errs[0] if errs else 'error'
        n = len(errs)
        res = 'error\t%s%s' % (first.split('error:', 1)[-1].strip(), '' if n < 2 else ' (+%d more)' % (n - 1))
    with open(cp, 'w') as f:
        f.write(res)
    return rel, src, opts, info, res


def cm(s):
    """CMake-quoted string"""
    return '"%s"' % s.replace('\\', '/').replace('"', '\\"')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=os.path.join(ROOT, 'build/port-host/sources.cmake'))
    ap.add_argument('-j', type=int, default=max(1, (os.cpu_count() or 4) - 2))
    ap.add_argument('--clang', default='clang')
    ap.add_argument('--only', help='regex: limit the candidates (testing)')
    a = ap.parse_args()
    files = []
    for top in ('src/game', 'src/fepor'):
        for p in glob.glob(os.path.join(ROOT, top, '**', '*'), recursive=True):
            if p.endswith(('.c', '.cpp', '.cp')) and os.path.isfile(p):
                files.append(os.path.relpath(p, ROOT))
    outdir = os.path.dirname(os.path.abspath(a.out))
    skip = skip_files(outdir)
    files = sorted(files)
    if a.only:
        files = [f for f in files if re.search(a.only, f)]
    Ctx.wrap_dir = os.path.join(outdir, 'cxxwrap')
    Ctx.cache = os.path.join(outdir, 'srccheck')
    Ctx.clang = a.clang
    Ctx.groups = ninja_groups()
    Ctx.tu_ok = load_tu_status()
    Ctx.wrap_key = hashlib.sha1(open(os.path.join(HERE, 'cxx_wrap.py'), 'rb').read()).hexdigest()
    os.makedirs(Ctx.cache, exist_ok=True)
    Ctx.hh = headers_hash()
    res = {}
    with cf.ThreadPoolExecutor(a.j) as ex:
        for rel, src, opts, info, r in ex.map(check, files):
            if rel in skip and r == 'ok':
                r = 'error\tskipped (%s)' % skip[rel]
            res[rel] = (src, opts, info, r)
    ok = [f for f in files if res[f][3] == 'ok']
    # Windows x64: copies of the files whose declarations need Win64 calling-convention macros
    # (tools/port/win64_abi.py, docs/port/WIN64_ABI.md); nothing changes for macOS / Linux
    w64map, w64opts, w64inc = {}, {}, None
    if sys.platform == 'win32' or os.environ.get('FE9_TARGET_OS') == 'windows':
        sys.path.insert(0, HERE)
        import win64_abi
        w64map, w64opts, hdr_inc, st = win64_abi.apply_win64_abi(ROOT, [(rel, res[rel][0], res[rel][1]) for rel in ok], outdir)
        w64inc = [os.path.join(outdir, 'win64_abi')] + hdr_inc
        print(win64_abi.summary(st))
    with open(a.out, 'w') as f:
        f.write('# GENERATED by tools/port/host_sources.py\n')
        if w64inc is not None:
            # the helper header and the header copies (each file's options name the ones it needs)
            f.write('set(FE9_WIN64_ABI_INC %s)\n' % ' '.join(cm(d) for d in w64inc))
        f.write('set(FE9_HOST_SOURCES\n')
        for rel in ok:
            f.write('  %s\n' % cm(w64map.get(res[rel][0], res[rel][0])))
        f.write(')\n# per source: "path|option|option|..." (group include paths, defines)\nset(FE9_HOST_FILE_OPTS\n')
        for rel in ok:
            src, opts, info, _r = res[rel]
            f.write('  %s\n' % cm('|'.join([w64map.get(src, src)] + w64opts.get(src, opts))))
        f.write(')\n')
    rep = os.path.splitext(a.out)[0] + '.tsv'
    stats, errs = {}, {}
    with open(rep, 'w') as f:
        f.write('# file\tkind\tgroup\tlanguage\tstatus\tfirst error\n')
        for rel in files:
            _s, _o, info, r = res[rel]
            st = r.split('\t')
            f.write('%s\t%s\t%s\t%s\t%s\n' % (rel, kind(rel), info['group'], info['lang'], '\t'.join(st)))
            k = (kind(rel), st[0])
            stats[k] = stats.get(k, 0) + 1
            if st[0] != 'ok':
                e = re.sub(r"'[^']*'", "'X'", st[1].split(' (+')[0])[:70]
                errs[e] = errs.get(e, 0) + 1
    print('host_sources: %d files, %d compile; %s' % (len(files), len(ok),
          ', '.join('%s %s %d' % (k[0], k[1], v) for k, v in sorted(stats.items()))))
    if errs:
        print('host_sources: first errors of the rejected files (top 10):')
        for e, n in sorted(errs.items(), key=lambda x: -x[1])[:10]:
            print('  %5d  %s' % (n, e))


if __name__ == '__main__':
    main()
