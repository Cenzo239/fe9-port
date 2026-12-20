#!/bin/zsh
# PoR full DAT 4x run over work/src/<top> -> work/pt/<top> (Face/ with face_ctx.py, raw copy in work/pt/Face_raw).
# Resumable: up_pt.py skips existing outputs, finished folders get .done. Live throttle: work/gpu_duty.txt.
# usage (from upscale/): nohup caffeinate -i scripts/full_run.sh [TOP ...] >> work/full_run.log 2>&1 &
set -e
cd "${0:A:h}/.."
export PYTHONDONTWRITEBYTECODE=1
PY=${PY:-"$HOME/Documents/Coding/RD decomp/upscale/venv/bin/python"}
MODEL=${MODEL:-"$HOME/Documents/Coding/RD decomp/upscale/models_pt/4xNomos8kDAT.safetensors"}
TOPS=(Face illust s window system_cmp title_cmp gmap ending etc xwp ymu zdbx_cmp yme zu zmap zbg); (( $# )) && TOPS=($@)
for top in $TOPS; do
  src=work/src/$top; out=work/pt/$top
  [ -f $out/.done ] && continue
  echo "$(date '+%H:%M') upscale $top ($(ls $src | wc -l) files)"
  if [ $top = Face ]; then
    nice -n 15 "$PY" scripts/face_ctx.py "$MODEL" $src $out
    rm -rf work/pt/Face_raw; cp -R $out work/pt/Face_raw
  else nice -n 15 "$PY" scripts/up_pt.py "$MODEL" $src $out; fi
  touch $out/.done
done
echo "$(date '+%H:%M') all done"
