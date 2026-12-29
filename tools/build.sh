#!/bin/bash
# Builds what changed in the runtime and links: bash tools/build.sh
cd "$(dirname "$0")/.." || exit 2
K=$(cat kit.txt); mkdir -p analysis; export PORT_GAME="$(cygpath -m "$PWD")"; python $K/tools/run_queue.py --build python $K/tools/build_runtime.py ${JOBS:-5} > analysis/build_rt.txt 2>&1; r=$?
grep -nE 'error|undefined' analysis/build_rt.txt | cut -c1-300 | head -20; # A name of its own: Intel's driver keeps one shader store per program name and reads all of it at every start. That of tmx.exe, which every port uses, was full (512 MB) and cost a minute
[ $r = 0 ] && { cp build/runtime/tmx.exe build/runtime/legends007.exe || r=1; }
echo "build rc $r"; exit $r
