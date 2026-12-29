#!/bin/bash
# bash tools/load.sh NAME : scripted run into the first mission (124 s); cores in use, processor speed, pictures/s
cd "$(dirname "$0")/.."; N=$1; [ -e build/runs/$N ] && { echo "build/runs/$N is there already: take another name"; exit 2; }; mkdir -p build/runs/$N
P="3:start,6:start,9:start,12:start,15:start,18:start,21:start"; for s in 26 31 36 41 46 51 56 61 66 71; do P="$P,$s:cross"; done; P="$P,80:start,84:start,88:start,92:start"
powershell -NoProfile -Command '$l=$null;$t=Get-Date;for($i=0;$i -lt 26;$i++){Start-Sleep 5;$p=Get-Process legends007 -EA SilentlyContinue|Select -First 1;$n=Get-Date;if($p){$c=$p.TotalProcessorTime.TotalSeconds;if($l -ne $null -and $p.Id -eq $id){"{0:n0} s cores {1:n2}" -f ($n-$p.StartTime).TotalSeconds,(($c-$l)/($n-$t).TotalSeconds)};$l=$c;$id=$p.Id}else{$l=$null};$t=$n}' > build/runs/$N.cores.txt &
powershell -NoProfile -ExecutionPolicy Bypass -File tools/speed.ps1 124 > build/runs/$N.speed.txt 2>&1 &
TMX_SKIP_INTRO=0 TMX_STATS=1 TMX_PRESS="$P" bash tools/run.sh $N 124 > build/runs/$N.out.txt 2>&1; echo "end $?"; wait
cat build/runs/$N.cores.txt; tail -24 build/runs/$N.speed.txt; grep 'a flip takes' build/runs/$N/log.txt | cut -c1-170
