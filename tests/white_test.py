"""python tests/white_test.py [old]: goes on from the player's save to the burning aircraft of the first mission, looks around, and no picture may go white. The strength of a lamp's glow is its counted pixels;
answered with another lamp's older count (`old`: that way again, has to fail) the picture was 97 % white. Hidden, a minute; needs the save"""
import glob, os, shutil, subprocess, sys, time
from PIL import Image
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); old = sys.argv[1:] == ['old']; name = 'white_%s_%d' % ('old' if old else 'now', time.time())
env = dict(os.environ, SHOTS=','.join('%.1fs' % (43 + i / 10) for i in range(150)), LAST='12'); env.pop('TMX_EXACT_REPORTS', None)
if old: env['TMX_EXACT_REPORTS'] = '0'
turns = ''.join(',%s:rx%s/0.15' % (t, d) for d, ts in (('-', (44.5, 45.5, 46.5, 47.5)), ('+', (48.5, 49.5, 50.5, 51.5, 52.5, 53.5, 55, 56))) for t in ts)
subprocess.run([shutil.which('bash'), 'tools/resume.sh', name, '58.5', '39:ly-/3.5,43.2:rx-/0.2,43.6:ly-/0.6' + turns], env=env, stdout=subprocess.DEVNULL)
r = []
for f in glob.glob('build/runs/%s/shot_*' % name): h = Image.open(f).convert('L').resize((320, 180)).histogram(); r.append((sum(h[240:]) / 576, f.split('shot_')[1][:6]))
worst = max(r, default=(100, 'none')); print('%d pictures, the whitest %.0f %% at %s (%s)' % (len(r), *worst, name)); ok = len(r) >= 140 and worst[0] < 65; print('white:', 'ok' if ok else 'WRONG'); sys.exit(not ok)
