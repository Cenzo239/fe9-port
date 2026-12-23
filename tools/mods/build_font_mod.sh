#!/bin/sh
# Build the "sharp-font" mod for PoR (docs/port/MODS.md): the game fonts redrawn with Palatino
# (Enzo's choice for the FE10 port), Japanese glyphs with Hiragino Sans, 4x sheets.
#   tools/mods/build_font_mod.sh [OUTDIR]   (default build/mods/sharp-font)
# Fonts: talk.gcf, alpha.gcf, bigkana.gcf (loaded from system.cmp at boot, so the mod ships a
# rebuilt system.cmp with them) and Fonts/system.cms (loose). fe_font.gcf (the Ancient
# Language script) stays; its sheets are traced from the game's own glyphs (font_trace.py). SCALE=8 for 8x sheets (4K); JP / LATIN pick other vector fonts
# (Linux: no Palatino / Hiragino). Needs Pillow and numpy (the upscale venv): PY=... to override.
set -e
cd "$(dirname "$0")/../.."
OUT=${1:-build/mods/sharp-font}
PY=${PY:-"$HOME/Documents/Coding/RD decomp/upscale/venv/bin/python"}
FILES=${FE9_FILES:-../extracted/files}
JP=${JP:-"/System/Library/Fonts/ヒラギノ角ゴシック W3.ttc"}
LATIN=${LATIN:-/System/Library/Fonts/Palatino.ttc}
export PYTHONDONTWRITEBYTECODE=1
rm -rf "$OUT"
mkdir -p "$OUT"
# talk.gcf (dialogue) gets the vector font's own spacing; the UI fonts keep the original advances,
# their texts sit in fixed columns (status screen: "Mag 20", "Rng 1-2")
"$PY" tools/mods/font_build.py "$FILES/Fonts/talk.gcf" "$OUT" "$JP" --latin "$LATIN" --scale ${SCALE:-4}
for f in alpha.gcf bigkana.gcf system.cms; do
    "$PY" tools/mods/font_build.py "$FILES/Fonts/$f" "$OUT" "$JP" --latin "$LATIN" --keep-advance --scale ${SCALE:-4}
done
"$PY" tools/mods/font_trace.py "$FILES/Fonts/fe_font.gcf" "$OUT"
python3 tools/mods/pack_replace.py "$FILES/system.cmp" "$OUT/files/system.cmp" \
    Fonts/talk.gcf="$OUT/files/Fonts/talk.gcf" Fonts/alpha.gcf="$OUT/files/Fonts/alpha.gcf" \
    Fonts/bigkana.gcf="$OUT/files/Fonts/bigkana.gcf"
cat > "$OUT/mod.ini" <<INI
[mod]
name = Sharp Font
description = Game fonts redrawn (Palatino, Japanese in Hiragino Sans), ${SCALE:-4}x
version = $(awk -F'\t' '$2 == "sharp-font" {print $3}' tools/mods/mod_versions.tsv)
INI
echo "built $OUT"
