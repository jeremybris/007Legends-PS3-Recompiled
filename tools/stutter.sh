#!/bin/bash
# bash tools/stutter.sh NAME [SECONDS] : a scripted run into the first mission as a player sees it the first time: no shaders kept, none known to the driver. More TMX_ variables may stand in front.
cd "$(dirname "$0")/.."; N=$1; T=${2:-140}; [ -e build/runs/$N ] && { echo "build/runs/$N is there already: take another name"; exit 2; }; mkdir -p build/runs/$N/store; SALT=$(( $(date +%s) % 1000000000 ))
# FROM=RUN: a later start, with what that run kept, but without its list of what was drawn: as if a level came that nobody has seen
if [ -n "$FROM" ]; then for f in programs pipelines pipelines_late ready; do [ -e build/runs/$FROM/store/$f ] && cp build/runs/$FROM/store/$f build/runs/$N/store/; done; SALT=$(cat build/runs/$FROM/salt); fi; [ -n "$STORE" ] && SALT=0      # STORE=build/run/shaders: as the player starts it
echo $SALT > build/runs/$N/salt
P="3:start,6:start,9:start,12:start,15:start,18:start,21:start"; for s in 26 31 36 41 46 51 56 61 66 71; do P="$P,$s:cross"; done; P="$P,80:start,84:start,88:start,92:start"      # as tools/load.sh: into the house of the first mission
TMX_SHOT="$(cygpath -m "$PWD")/build/runs/$N" TMX_SHOT_AT=+${SHOT:-132}s TMX_LATE_PIPES=1 TMX_SKIP_INTRO=0 TMX_STATS=1 TMX_PRESS="$P" TMX_SHADER_SALT=$SALT TMX_SHADER_STORE=${STORE:-build/runs/$N/store} TMX_PIPE_TRACE=build/runs/$N/trace.txt bash tools/run.sh $N $T
python tools/stutter.py build/runs/$N/trace.txt; grep -E 'graphics +shaders: ' build/runs/$N/log.txt | cut -c1-420
