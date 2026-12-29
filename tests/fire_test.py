"""python tests/fire_test.py RATE [plain]: resumes a copy of a save (SAVE, default user) in a hidden game at RATE pictures/s, taps the button that fires 14 times (which one: by the control layout in the save) and counts the shots by the number of rounds on the screen changing.
The save has to go on with a gun of at least 15 rounds in the hand and nobody near. `plain`: the controller is read as the game has it, has to fail above 60. 52 s"""
import glob, os, re, saved, shutil, subprocess, sys, time
import numpy as np
from PIL import Image
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); rate = int(sys.argv[1]); plain = 'plain' in sys.argv; name = 'fire_%d%s_%d' % (rate, '_plain' if plain else '', time.time()); save = 'build/runs/save_' + name; TAPS = 14
saved.copy(save); p = save + '/settings.ini'; s = re.sub(r'(?m)^fps = \S+', 'fps = %d' % rate, open(p, encoding='utf8').read()); open(p, 'w', encoding='utf8').write(re.sub(r'(?m)^(resolution = )\S+', r'\g<1>1920x1080', s))
own = glob.glob(save + '/dev_hdd0/home/*/savedata/BLUS30983AUTOSAVE*/66600001.DAT')
if not own: sys.exit('no saved game: SAVE=FOLDER')
button = ('r2', 'r2', 'l2', 'l2', 'r2', 'r1', 'r1')[open(own[0], 'rb').read()[26]]      # Vesper, Aki, Vida, Zora, Elektra, Havelock (the standard), Frost
at = [42.5 + .45 * i for i in range(TAPS)]; env = dict(os.environ, SAVE=save, SHOTS=','.join('%.2fs' % t for t in [42.3] + [t + .36 for t in at]), LAST='15'); env.update({'TMX_PLAIN_INPUT': '1'} if plain else {})
r = subprocess.run([shutil.which('bash'), 'tools/resume.sh', name, '50', ','.join('%.2f:%s/0.12' % (t, button) for t in at)], env=env, capture_output=True, text=True, errors='replace'); d = 'build/runs/' + name
f = sorted(glob.glob(d + '/shot*'), key=lambda x: float(x.split('shot_')[1].split('s')[0]))[-TAPS - 1:]
if len(f) != TAPS + 1: sys.exit('only %d pictures (%s)\n%s' % (len(f), name, r.stdout[-400:]))
def rounds(x):                                                         # the digits left of the stroke, white or, near the end, orange
    i = Image.open(x).convert('RGB'); w, h = i.size; return np.asarray(i.crop((int(w * .69), int(h * .85), int(w * .738), int(h * .90)))).max(-1) > 200
m = [rounds(x) for x in f]; there = min(x.sum() for x in m); shots = sum((a ^ b).sum() > .12 * max(a.sum(), b.sum()) for a, b in zip(m, m[1:]))
log = open(d + '/log.txt', errors='replace').read(); seen = [float(x) for x in re.findall(r'(\d+(?:\.\d+)?) pictures a second', log)]
ok = there > 40 and shots == TAPS; print('%d%s: %d of %d taps fired%s: %s   (%s)' % (rate, ' plain' if plain else '', shots, TAPS, '' if there > 40 else ', the number is not on the screen', 'ok' if ok else 'WRONG', name)); sys.exit(not ok)
