#!/bin/bash
# One hidden test run: bash tools/run.sh NAME [SECONDS]     log and saves in build/runs/NAME. More TMX_ variables may stand in front, PICTURES=5 for a picture every 5 s (they cost time), and EXE=NAME.exe for another program in build/runtime.
cd "$(dirname "$0")/.." || exit 2
name=${1:?name}; seconds=${2:-40}; o=build/runs/$name
case "$name" in *[!A-Za-z0-9_-]*) echo "bad name"; exit 2;; esac
mkdir -p "$o"; : > "$o/log.txt"
[ -z "${TMX_SHOT+x}" ] && [ -n "$PICTURES" ] && { mkdir -p "$o/shots"; export TMX_SHOT="$(cygpath -m "$PWD")/$o/shots" TMX_SHOT_AT="+${PICTURES}s"; }
export TMX_HIDDEN_WINDOW=${TMX_HIDDEN_WINDOW-1} TMX_SECONDS=$seconds TMX_LOG=$o/log.txt TMX_USER=$o/user TMX_NO_BOX=1
python $(cat kit.txt)/tools/run_queue.py --minutes $((${seconds%.*} / 60 + 4)) python tools/timed.py "$(cygpath -m "$PWD")/build/runtime/${EXE:-legends007.exe}" > "$o/out.txt" 2>&1; echo "exit $?"
