#!/bin/sh
# Build the "button-icons" mod (Xbox / PlayStation / Switch glyphs for the GameCube buttons,
# Kenney Input Prompts CC0). docs/port/MODS.md "Button icons".
#   tools/mods/button_icons/build.sh KENNEY_DIR [OUTDIR]   (default build/mods/button-icons)
# KENNEY_DIR = unpacked kenney_input-prompts_1.5 (https://kenney.nl/assets/input-prompts).
# Needs: texkeys.tsv (tools/mods/texkeys.py), the decoded textures (SRC), optionally the HD
# pack's textures folder (HD), Python with Pillow ($PY), swiftc (macOS) for the SVG renderer.
set -e
cd "$(dirname "$0")/../../.."
KENNEY=${1:?usage: build.sh KENNEY_DIR [OUTDIR]}
OUT=${2:-build/mods/button-icons}
PY=${PY:-python3}
KEYS=${KEYS:-build/mods/texkeys.tsv}
[ -f "$KEYS" ] || KEYS=../decomp-mods/build/mods/texkeys.tsv
SRC=${SRC:-../upscale/work/src}
HD=${HD:-$HOME/Library/Application Support/FE9Port/mods/hd-textures/textures}
mkdir -p "$OUT"
"$PY" tools/mods/button_icons/build_button_icons.py --kenney "$KENNEY" --keys "$KEYS" \
    --src "$SRC" --hd "$HD" --out "$OUT" ${PREVIEW:+--preview "$PREVIEW"}
echo "built $OUT"
