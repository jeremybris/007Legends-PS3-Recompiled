"""python tests/hdr_test.py [FRAME.tmxf] [old]: a recorded frame of the mission (F9 or TMX_CAPTURE; default build/hdr/frames/frame02100.tmxf, the fire at the airfield) drawn without the game, with HDR off and on.
Checks what goes to the window as light. `old`: without the scene's light above white, has to fail"""
import os, subprocess, sys
import numpy as np
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); sys.path.insert(0, 'tools'); from hdrlook import nits
a = [x for x in sys.argv[1:] if x != 'old']; old = 'old' in sys.argv; frame = a[0] if a else 'build/hdr/frames/frame02100.tmxf'; name = os.path.basename(frame).split('.')[0]; bad = 0
def play(out, *more, **env):
    o = 'build/hdr/test_' + out; p = subprocess.run([sys.executable, 'tools/replay.py', frame, o, '--loop', '3', *more], env=dict(os.environ, **env), capture_output=True, text=True, errors='replace')
    if not os.path.exists(o + '/%s.png' % name) or ': draws' not in p.stdout: sys.exit(out + ' was not drawn:\n' + p.stdout[-1500:] + p.stderr[-500:])
    return np.asarray(Image.open(o + '/%s.png' % name).convert('RGB')).astype(int), nits(o + '/%s.hdr' % name) if '--hdr' in more else None
def say(ok, text): global bad; bad += not ok; print('  right ' if ok else '  WRONG ', text)
h = ('--hdr', '0x0' if old else '1024x608'); sdr, _ = play('sdr')
s, n = play('hdr', *h, TMX_HDR_PEAK='1000'); _, low = play('peak', *h, TMX_HDR_PEAK='400'); _, half = play('paper', *h, TMX_HDR_PEAK='1000', TMX_HDR_SCENE='100', TMX_HDR_MENUS='100')
full = (sdr / 255) ** 2.2 * 200; top = sdr.max(-1)
d = np.abs(s - sdr).max(-1); say(np.percentile(d, 99) <= 4 and (d > 16).mean() < .001 and abs(s.mean() / sdr.mean() - 1) < .01, 'the game\'s own picture stays: 99 %% within %d of 255, %.3f %% over 16, as a whole %+.2f %%' % (np.percentile(d, 99), 100 * (d > 16).mean(), 100 * (s.mean() / sdr.mean() - 1)))      # not equal: floats do not round at every layer of rain and smoke, and fire that is brighter than white shines through smoke
dark = top < 200; e = np.abs(n - full).max(-1)[dark] / (full.max(-1)[dark] + 1); say(np.percentile(e, 99) < .1 and np.median(e) < .03, 'what is dark is as bright as without HDR: 99 %% within %.1f %%' % (100 * np.percentile(e, 99)))
m = n.max(-1); say((m > 210).mean() > .001 and m.max() > 500, 'lights go above white: %.2f %% of the picture, up to %d nits' % (100 * (m > 210).mean(), m.max())); say((m[top < 128] > 205).mean() < .001, 'and only where the picture is bright')
say(m.max() < 1040 and low.max() < 416 and low.max() > 250, 'Peak Brightness is kept: %d with 1000, %d with 400' % (m.max(), low.max()))
r = np.median(half.max(-1)[dark & (top > 60)] / m[dark & (top > 60)]); say(abs(r - .5) < .03, 'half the Paper White, half as bright: %.2f' % r); print('hdr:', 'WRONG' if bad else 'ok'); sys.exit(bool(bad))
