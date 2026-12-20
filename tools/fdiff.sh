#!/bin/zsh
# Compare functions of a built unit with the original assembly: tools/fdiff.sh game/gamemain fn_a [fn_b ...]
cd "$(dirname "$0")/.."
u=$1; shift
build/tools/dtk elf disasm build/GFEE01/src/$u.o /tmp/fdiff_$$.s >/dev/null 2>&1
for f in "$@"; do python3 tools/fncmp.py /tmp/fdiff_$$.s build/GFEE01/asm/$u.s $f; done
rm -f /tmp/fdiff_$$.s
