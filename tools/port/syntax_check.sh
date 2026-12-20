#!/bin/bash
# clang -fsyntax-only over source files with the host game flags (P0 smoke test).
#   tools/port/syntax_check.sh FILE...      (fepor flags for src/fepor, game flags otherwise)
cd "$(dirname "$0")/../.."
MAINBUILD="${POR_MAIN_BUILD:-../decomp/build}"
COMMON=(-fsyntax-only -fms-extensions -fms-compatibility -Iport/include -include mwcc_compat.h
  -DVERSION_GFEE01 -Wno-unknown-pragmas -Wno-deprecated-non-prototype -Wno-microsoft-cast
  -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-implicit-function-declaration
  -Wno-return-type -Wno-pointer-sign -Wno-#warnings -Wno-incompatible-library-redeclaration)
ok=0; bad=0
for f in "$@"; do
  case "$f" in
    *.cpp|*.cp) LANG=(-x c++ -std=gnu++17 -fno-rtti) ;;
    *) LANG=(-x c -std=gnu99) ;;
  esac
  case "$f" in
    src/fepor/*) INC=(-Iinclude/fepor -I"$MAINBUILD/GFEE01/include" -DBUILD_VERSION=0 -DNDEBUG=1) ;;
    *) INC=(-Iinclude -Iinclude/libc -Isrc/game) ;;
  esac
  SRC="$f"; ERR=$(mktemp "${TMPDIR:-/tmp}/sc_err.XXXXXX")
  if grep -q '#pragma cplusplus' "$f"; then
    # language switches inside the file: one C++ TU, C regions in extern "C" (cxx_wrap.py)
    SRC=$(mktemp "${TMPDIR:-/tmp}/sc_wrap.XXXXXX").cpp
    python3 -I tools/port/cxx_wrap.py "$f" "$SRC"
    LANG=(-x c++ -std=gnu++17 -fno-rtti -I"$(dirname "$f")")
  fi
  if clang "${COMMON[@]}" "${LANG[@]}" "${INC[@]}" "$SRC" 2>"$ERR"; then
    ok=$((ok+1))
  else
    bad=$((bad+1)); echo "== $f"; grep 'error:' "$ERR" | head -${SC_ERRS:-3}
  fi
  rm -f "$ERR"; [ "$SRC" != "$f" ] && rm -f "$SRC"
done
echo "ok=$ok bad=$bad"
