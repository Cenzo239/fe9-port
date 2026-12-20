#!/bin/zsh
# PoR portrait post-processing after face_ctx (order of RD README / guide section 6), then seam_audit.
# usage (from upscale/): scripts/face_post.sh   (waits for work/pt/Face/.done)
set -e
cd "${0:A:h}/.."
export PYTHONDONTWRITEBYTECODE=1
PY=${PY:-"$HOME/Documents/Coding/RD decomp/upscale/venv/bin/python"}
until [ -f work/pt/Face/.done ]; do sleep 60; done
S=work/src/Face; O=work/pt/Face
for st in fix_face_parts open_face_holes refeather_face_parts fix_hole_rims smooth_part_silhouette match_part_borders; do
  echo "$(date '+%H:%M') $st"; nice -n 15 "$PY" scripts/$st.py $S $O work/pt/Face_bak_$st | tail -3
done
echo "$(date '+%H:%M') seam_audit"; nice -n 15 "$PY" scripts/seam_audit.py $S $O work/pt/seam.tsv "" work/pt/seam_sheet | tail -8
echo "$(date '+%H:%M') face_post done"
