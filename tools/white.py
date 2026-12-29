"""python tools/white.py RUN...: brightness of every picture of a run; names those that are nearly all white (or all of one colour) although the game is being played"""
import glob, sys
from PIL import Image
for r in sys.argv[1:]:
    n = 0
    for f in sorted(glob.glob('build/runs/%s/shot_*' % r), key=lambda x: float(x.split('shot_')[1].split('s')[0])):
        h = Image.open(f).convert('L').resize((320, 180)).histogram(); w = 100 * sum(h[240:]) // 57600; n += 1
        if w >= 35: print(r, f.split('shot_')[1].split('_')[0], 'white %d%%' % w)
    print(r, n, 'pictures looked at')
