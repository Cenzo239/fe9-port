#!/bin/zsh
# PoR HD pack: hand-picked sets first (re-set labels, pixel-art icons), then the DAT upscale per top folder.
# usage (from upscale/): scripts/make_pack.sh [extra build_pack args]   -> <user dir>/mods/hd-textures
cd "${0:A:h}/.."
M="${FE9_MODS_DIR:-$HOME/Library/Application Support/FE9Port/mods}"
R=../decomp-mods
SRC=(work/labels/out work/pixelart/icons)
for d in work/pt/*(/); do [[ $d == *(_tmp|_raw|_bak_*) ]] || SRC+=($d); done
python3 $R/tools/mods/build_pack.py --keys $R/build/mods/texkeys.tsv --out "$M" --id hd-textures \
  --name "HD Textures (upscale)" --labels $R/tools/mods/textgfx_labels.json "$@" $SRC
