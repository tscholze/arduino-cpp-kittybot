#!/bin/zsh
# Renders the build-guide pictures into tools/build/images.
# Usage: images/render.sh [design.sc] [picture …]   e.g. images/render.sh ../kittybot.sc 03_motor_mounts
set -e
HERE=${0:A:h}; IN=${1:-$HERE/../../kittybot.sc}; IN=${IN:A}; [[ $# -gt 0 ]] && shift
CLI=/Applications/SolidCraft.app/Contents/MacOS/solidcraft-cli
OUT=$HERE/../build/images; mkdir -p $OUT; cd $OUT
python3 $HERE/arrows.py . >/dev/null; python3 $HERE/cables.py . >/dev/null
echo '{"commands": []}' > none.json

# picture | script | width | height | camera (or a named view)
typeset -a PICS=(
  '02_motors|cab_02_motors|900|600|{"target":[-12,0,32],"yaw":-0.785,"pitch":0.55,"distance":200}'
  '03_motor_mounts|arr_03_motor_mounts|900|600|{"target":[-25,0,28],"yaw":-0.6,"pitch":-0.45,"distance":235}'
  '04_skid|arr_04_skid|900|600|{"target":[-25,0,2],"yaw":-0.6,"pitch":0.15,"distance":225}'
  '05_battery|cab_05_battery|900|650|{"target":[-55,0,45],"yaw":3.6,"pitch":0.3,"distance":300}'
  '06_deck|arr_06_deck|900|650|{"target":[-35,0,70],"yaw":-0.6,"pitch":0.18,"distance":330}'
  '07_head_inside|cab_07_head_inside|900|600|{"target":[15,0,105],"yaw":2.6,"pitch":0.3,"distance":300}'
  '08_head_front|arr_08_head_front|900|600|{"target":[55,0,105],"yaw":-0.7,"pitch":0.25,"distance":260}'
  '09_head_mount|cab_09_head_mount|900|750|{"target":[0,0,110],"yaw":2.5,"pitch":0.4,"distance":420}'
  '10_tail|arr_10_tail|900|700|{"target":[-70,0,150],"yaw":2.6,"pitch":0.35,"distance":300}'
  '11_body_shell|cab_11_body_shell|900|750|{"target":[-30,0,100],"yaw":-0.6,"pitch":0.05,"distance":430}'
  '11_wiring|cab_11_wiring|900|750|{"target":[-30,0,60],"yaw":3.75,"pitch":0.8,"distance":330}'
  '12_joining|cab_12_joining|900|850|{"target":[-25,0,100],"yaw":-0.6,"pitch":0.05,"distance":470}'
  '13_wheels|cab_13_wheels|900|650|iso'
  '14_finished|none|1200|860|iso'
  '15_finished_side|none|700|600|front'
)
for row in $PICS; do
  while (( ${#jobstates} >= 3 )); do sleep 0.3; done   # at most 3 renders at a time
  p=("${(@s:|:)row}")
  [[ $# -gt 0 && ${@[(Ie)$p[1]]} -eq 0 ]] && continue
  [[ $p[5] == \{* ]] && cam=(--camera "$p[5]") || cam=(--view $p[5])
  $CLI snapshot $p[2].json --in $IN --out $p[1].png --width $p[3] --height $p[4] $cam --no-grid --no-axes >/dev/null && echo "$p[1] ok" || echo "$p[1] FAILED" &
done
wait
