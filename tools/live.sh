#!/bin/bash
# bash tools/live.sh start NAME [SECONDS]: hidden run that goes on from a copy of the player's save and takes presses while it runs. bash tools/live.sh do NAME "0:ly-/2,1:rx+/0.3" [WAIT]: presses, then a picture after WAIT seconds
cd "$(dirname "$0")/.."; N=$2; D=build/runs/$N
case $1 in
start) [ -e $D ] && { echo "$D is there already"; exit 2; }; mkdir -p $D/store; cp -r --preserve=timestamps ${SAVE:-user} $D/user; S="$(cygpath -u "$USERPROFILE")/Saved Games/007 Legends"; [ -z "$SAVE" ] && [ -d "$S/savedata" ] && { h=$D/user/dev_hdd0/home/00000001; rm -rf ./$h/savedata ./$h/trophy; mkdir -p $h; cp -r "$S/savedata" $h/; [ -d "$S/trophy" ] && cp -r "$S/trophy" $h/; }; for f in programs pipelines learned ready; do cp build/run/shaders/$f $D/store/; done
  echo "${FIRST:-3:start,6:start,9:start,12:start,15:start,18:start,21:cross,23:cross,25:cross,27:cross,29:cross,31:cross,33:cross,35:cross,37:cross}" > $D/press.txt
  TMX_SHOT="$(cygpath -m "$PWD")/$D" TMX_SHOT_AT=${SHOTS:-+2s} TMX_SHOT_ASK=1 TMX_CAPTURE=$D/report TMX_CAPTURE_KEY=1 TMX_PRESS=@$D/press.txt TMX_SHADER_STORE=$D/store bash tools/run.sh $N ${3:-225};;
do) rm -f $D/now.png; [ -n "$3" ] && echo "$3" >> $D/press.txt; sleep ${4:-2}; printf now > $D/ask.tmp; mv $D/ask.tmp $D/ask.txt; for i in $(seq 30); do sleep 0.1; [ -s $D/now.png ] && break; done; sleep 0.2
  python -c "
from PIL import Image; Image.open('$D/now.png').convert('RGB').resize((640,360)).save('$D/small.png')"; tail -1 $D/log.txt | cut -c1-60; grep 'white' $D/log.txt | tail -2;;
esac
