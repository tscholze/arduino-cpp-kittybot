#!/bin/zsh
# Renders the exploded views and drawings (English + German) into tools/build/art.
# Usage: art/render.sh [design.sc]
set -e
HERE=${0:A:h}; IN=${1:-$HERE/../../kittybot.sc}; IN=${IN:A}
CLI=/Applications/SolidCraft.app/Contents/MacOS/solidcraft-cli
EDGE="/Applications/Microsoft Edge.app/Contents/MacOS/Microsoft Edge"
OUT=$HERE/../build/art; mkdir -p $OUT; cd $OUT
export PYTHONPATH=$HERE PYTHONDONTWRITEBYTECODE=1
CAM='{"target":[60,0,235],"yaw":-0.7,"pitch":0.45,"distance":820}'
echo "$CAM" > cam.json
python3 $HERE/explode.py
snap() {  # at most 3 renders at a time
  while (( ${#jobstates} >= 3 )); do sleep 0.3; done
  $CLI snapshot $1 --in $IN --out $2 --width $3 --height $4 --camera "$5" --no-grid --no-axes ${@:6} >/dev/null || echo "$2 FAILED" &
}
snap asm_white.json v_side.png  1000 800 '{"target":[-15,0,90],"yaw":0,"pitch":0,"distance":320}'
snap asm_white.json v_front.png  800 800 '{"target":[-15,0,90],"yaw":-1.5707963,"pitch":0,"distance":320}'
snap asm_white.json v_top.png   1000 800 '{"target":[-15,0,90],"yaw":0,"pitch":1.5707,"distance":320}'
snap asm_white.json v_iso.png    800 800 '{"target":[-15,0,85],"yaw":-0.7,"pitch":0.5,"distance":380}'
snap exp_white.json exp_white.png 1500 1700 "$CAM"
snap exp_color.json exp_color.png 1500 1700 "$CAM"
snap asm_color.json hero_34.png  1200 1200 '{"target":[-10,0,92],"yaw":-1.0,"pitch":0.28,"distance":430}' --quality fine
wait
python3 $HERE/compose.py
for n in kittybot_blueprint kittybot_drawing; do
  python3 $HERE/translate.py ${n}_De.svg $n.svg
  for f in $n ${n}_De; do
    "$EDGE" --headless --disable-gpu --hide-scrollbars --force-device-scale-factor=1 --window-size=2600,1900 --screenshot=$PWD/$f.png "file://$PWD/$f.svg" 2>/dev/null
  done
done
