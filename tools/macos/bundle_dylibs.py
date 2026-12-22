#!/usr/bin/env python3
"""Copy every non-system dylib an executable needs into <app>/Contents/Frameworks.

    bundle_dylibs.py APP_CONTENTS EXECUTABLE

Walks the load commands (otool -L) of EXECUTABLE and of each copied library,
recursively. Libraries under /usr/lib and /System are part of macOS and stay as they are;
all others (Homebrew: SDL3, libpng, zstd, freetype, abseil, ...) are copied to
Contents/Frameworks and every reference is rewritten to @executable_path/../Frameworks/<name>,
so the app runs on a Mac without Homebrew. Prints one line per copied library.
Signing is left to make_app.sh (install_name_tool invalidates signatures).
"""
import os
import shutil
import subprocess
import sys


def deps(path):
    out = subprocess.run(["otool", "-L", path], check=True, capture_output=True, text=True).stdout
    res = []
    for line in out.splitlines()[1:]:
        line = line.strip()
        if not line:
            continue
        res.append(line.split(" (compatibility")[0].strip())
    return res


def system(dep):
    return dep.startswith("/usr/lib/") or dep.startswith("/System/")


def resolve(dep, loader, rpaths):
    if dep.startswith("@rpath/"):
        for r in rpaths:
            r = r.replace("@loader_path", os.path.dirname(loader))
            p = os.path.join(r, dep[len("@rpath/"):])
            if os.path.exists(p):
                return os.path.realpath(p)
        raise SystemExit(f"cannot resolve {dep} (from {loader})")
    if dep.startswith("@loader_path/"):
        return os.path.realpath(os.path.join(os.path.dirname(loader), dep[len("@loader_path/"):]))
    if dep.startswith("@executable_path/"):
        return None   # already bundled
    return os.path.realpath(dep)


def rpaths_of(path):
    out = subprocess.run(["otool", "-l", path], check=True, capture_output=True, text=True).stdout.splitlines()
    res = []
    for i, line in enumerate(out):
        if "cmd LC_RPATH" in line:
            for l2 in out[i + 1:i + 4]:
                l2 = l2.strip()
                if l2.startswith("path "):
                    res.append(l2.split(" ", 1)[1].split(" (offset")[0])
    return res


def main():
    contents, exe = sys.argv[1], sys.argv[2]
    fw = os.path.join(contents, "Frameworks")
    os.makedirs(fw, exist_ok=True)
    done = {}            # real source path -> bundled name
    todo = [(exe, exe)]  # (file to patch, original path for @loader_path)
    while todo:
        target, orig = todo.pop()
        rp = rpaths_of(orig) + ["/opt/homebrew/lib", "/usr/local/lib"]
        for dep in deps(target):
            if system(dep):
                continue
            src = resolve(dep, orig, rp)
            if src is None:
                continue
            name = os.path.basename(dep) if not dep.startswith("@") else os.path.basename(src)
            if src not in done:
                dst = os.path.join(fw, name)
                shutil.copy2(src, dst)
                os.chmod(dst, 0o755)
                subprocess.run(["install_name_tool", "-id", f"@executable_path/../Frameworks/{name}", dst],
                               check=True, capture_output=True)
                done[src] = name
                print(f"bundled {name}  <- {src}")
                todo.append((dst, src))
            subprocess.run(["install_name_tool", "-change", dep, f"@executable_path/../Frameworks/{done[src]}", target],
                           check=True, capture_output=True)
    # every reference is an @executable_path now: drop the rpaths, folders of the build machine
    # (port/nod.cmake's library), which a release must not hold (check_paths.py)
    for r in dict.fromkeys(rpaths_of(exe)):
        subprocess.run(["install_name_tool", "-delete_rpath", r, exe], check=True, capture_output=True)
    # nothing outside the bundle and macOS may remain
    for f in [exe] + [os.path.join(fw, n) for n in done.values()]:
        for dep in deps(f):
            if not system(dep) and not dep.startswith("@executable_path/../Frameworks/"):
                if os.path.basename(f) in dep:   # the library's own id line
                    continue
                raise SystemExit(f"{f}: still references {dep}")


if __name__ == "__main__":
    main()
