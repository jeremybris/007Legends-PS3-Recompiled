"""python tests/rate_test.py RATE [plain | menu]: hidden, goes on from a copy of the player's save with TMX_FPS=RATE. In the last 12 s nearly so many pictures a second have to come (above 90 this PC has little to spare), and as much time has to pass and to be moved in the
physics as on the clock. The controller has to be looked at more often than pictures come, or a tap gets lost now and then (TMX_PLAIN_INPUT=1: as the game does it; at 60 that has to fail). `plain`: the physics as the game has them; above 60 this has to fail (they run too fast). `menu`: starts with 60 and goes through all rates in between while the game runs, as the player does in the menu"""
import ctypes, os, re, shutil, subprocess, sys, time
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); rate = sys.argv[1]; plain = 'plain' in sys.argv; name = 'rate_%s_%d' % (rate, time.time())
class Mode(ctypes.Structure): _fields_ = [('a', ctypes.c_ubyte * 68), ('size', ctypes.c_ushort), ('b', ctypes.c_ubyte * 114), ('hz', ctypes.c_uint), ('c', ctypes.c_ubyte * 32)]
mode = Mode(size=220); ctypes.windll.user32.EnumDisplaySettingsW(None, -1, ctypes.byref(mode)); want = mode.hz if rate == 'display' else int(rate)      # display: the rate of this PC's main display
env = dict(os.environ, TMX_FPS=rate, TMX_PLAIN_PHYSICS='1' if plain else '0', EVERY='15', LAST='3'); menu = 'menu' in sys.argv; steps = [r for r in (90, 120, 144) if r <= want]
if menu: env['TMX_FPS'] = '60'; env['TMX_PICTURE_TOUR'] = ','.join('%g:fps=%d' % (40 + .4 * i, r) for i, r in enumerate(steps))
env.update({k: os.environ[k] for k in ('TMX_RESOLUTION',) if k in os.environ})
subprocess.run([shutil.which('bash'), 'tools/resume.sh', name, '58'], env=env, stdout=subprocess.DEVNULL); t = open('build/runs/%s/log.txt' % name, errors='replace').read()
f = [(float(a), int(b)) for a, b in re.findall(r'(?m)^\s*([\d.]+) graphics\s+flip (\d+),', t) if float(a) > 44]
if len(f) < 2: sys.exit('%s: hardly a picture came, the PC is too busy: WRONG   (%s)' % (rate, name))
fps = (f[-1][1] - f[0][1]) / (f[-1][0] - f[0][0])
p = [x for x in re.findall(r'(?m)^\s*([\d.]+) .*physics: in ([\d.]+) s of the clock ([\d.]+) s passed, ([\d.]+) s moved, world (\w+)', t) if float(x[0]) > 47]
worlds = sorted({x[4] for x in p}); each = {w: [sum(float(x[i]) for x in p if x[4] == w) for i in (1, 2, 3)] for w in worlds}; clock, passed, moved = max(each.values(), key=lambda x: abs(x[2] / x[0] - 1)); print(len(worlds), 'worlds', {w: '%.3f %.3f' % (x[1] / x[0], x[2] / x[0]) for w, x in each.items()})      # the worst counts
timers = {}
for when, x, ms in re.findall(r'(?m)^\s*([\d.]+) .*timer (\w+): steps of ([\d.]+) ms', t):
    if float(when) > 47: timers[x] = float(ms)
true = 1000 / want; right = len(timers) > 1 and all(abs(x - true) < .001 for x in timers.values()); print('timers', timers, 'right' if right else 'WRONG')      # this holds on a busy PC too
late = len(re.findall(r'(?m)^\s*(?:4[5-9]|5\d|6\d)[\d.]* graphics\s+picture \d+ came after', t)); looks = [float(x) for a, x in re.findall(r'(?m)^\s*([\d.]+) .*controller: ([\d.]+) looks a second', t) if float(a) > 47]; heard = bool(looks) and min(looks) > 1.3 * fps; print('controller looked at %s times a second' % looks, 'right' if heard else 'WRONG: a tap may get lost')
ok = right and heard and .85 < fps / want < 1.03 and abs(passed / clock - 1) < .03 and abs(moved / clock - 1) < .03
print('%s%s: %.1f pictures a second, time passed %.3f and moved %.3f of the clock, %d late pictures: %s   (%s)' % (rate, ' plain' if plain else ' by the menu' if menu else '', fps, passed / clock, moved / clock, late, 'ok' if ok else 'WRONG', name)); sys.exit(not ok)
