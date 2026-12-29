#!/bin/bash
# bash tools/resume.sh NAME [SECONDS] [MORE PRESSES]: hidden run that resumes a copy of the player's own save, then does MORE (TMX_PRESS); every slow picture and what it waited for, pictures every 3 s
cd "$(dirname "$0")/.."; N=$1; [ -e build/runs/$N ] && { echo "build/runs/$N is there already: take another name"; exit 2; }; mkdir -p build/runs/$N/store; cp -r ${SAVE:-user} build/runs/$N/user; S="$(cygpath -u "$USERPROFILE")/Saved Games/007 Legends"; [ -z "$SAVE" ] && [ -d "$S/savedata" ] && { h=build/runs/$N/user/dev_hdd0/home/00000001; rm -rf ./$h/savedata ./$h/trophy; mkdir -p $h; cp -r "$S/savedata" $h/; [ -d "$S/trophy" ] && cp -r "$S/trophy" $h/; }; for f in programs pipelines learned ready; do cp build/run/shaders/$f build/runs/$N/store/; done
P="3:start,6:start,9:start,12:start,15:start,18:start,21:cross,23:cross,25:cross,27:cross,29:cross,31:cross,33:cross,35:cross,37:cross"; [ -n "$3" ] && P="$P,$3"
TMX_SHOT="$(cygpath -m "$PWD")/build/runs/$N" TMX_SHOT_AT=${SHOTS:-+${EVERY:-3}s} TMX_LATE_PIPES=1 TMX_STATS=1 TMX_PRESS="$P" TMX_SHADER_STORE=build/runs/$N/store TMX_PIPE_TRACE=build/runs/$N/trace.txt bash tools/run.sh $N ${2:-70}
grep 'came after' build/runs/$N/log.txt | cut -c1-260 | head -40
python - build/runs/$N <<'P'
import glob, sys
from PIL import Image
f=sorted(glob.glob(sys.argv[1]+'/shot*'),key=lambda x:float(x.split('shot_')[1].split('s')[0]))[-int(__import__("os").environ.get("LAST","20")):]; s=Image.new('RGB',(5*384,(len(f)+4)//5*216))
for i,x in enumerate(f): s.paste(Image.open(x).convert('RGB').resize((384,216)),(i%5*384,i//5*216))
s.save(sys.argv[1]+'/joined.png')
P
