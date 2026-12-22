#!/bin/zsh
# Renders the README banners and the GitHub social preview into tools/build/banner.
# Run art/render.sh first: the banners use its pictures.
set -e
HERE=${0:A:h}; ART=$HERE/../build/art; ART=${ART:A}
EDGE="/Applications/Microsoft Edge.app/Contents/MacOS/Microsoft Edge"
OUT=$HERE/../build/banner; mkdir -p $OUT; cd $OUT
shot() { "$EDGE" --headless --disable-gpu --hide-scrollbars --force-device-scale-factor=$1 --default-background-color=00000000 --window-size=$2 --screenshot=$PWD/$4 "file://$PWD/$3" 2>/dev/null }
python3 $HERE/make_banner.py en $ART; shot 2 1600,560 banner_en.html kittybot_banner.png
python3 $HERE/make_banner.py de $ART; shot 2 1600,560 banner_de.html kittybot_banner_De.png
python3 $HERE/make_social.py $ART;    shot 1 1280,640 social.html social_preview.png
