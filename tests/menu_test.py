"""python tests/menu_test.py [off]: hidden, from the main menu into Options, Recomp, More Settings; steps every row once and looks into the settings file, then the defaults of both pages, then Safe Frame and back.
`off`: TMX_RECOMP_MENU=0, has to fail"""
import ctypes, os, re, saved, shutil, subprocess, sys, time
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); off = sys.argv[1:] == ['off']; name = 'menu_%d' % time.time(); D = 'build/runs/%s/' % name
one = [('resolution', 'resolution', '1920x1080', '1280x720'), ('frame_rate', 'fps', '90', '60'), ('vsync', 'vsync', '0', '1'), ('screen_mode', 'fullscreen', '0', '1'), ('overlay', 'overlay', 'basic', 'off')]
hdr = [('hdr', 'hdr', '1', '0'), ('hdr_scene', 'hdr_scene', '210', '200'), ('hdr_peak', 'hdr_peak', '1100', 'auto'), ('hdr_look', 'hdr_look', 'strong', 'middle'), ('hdr_black', 'hdr_black', '0.2', '0'), ('supersampling', 'scale', '1.25', '1'), ('window_size', 'window', '1600x900', '1280x720')]      # the display says 1000 nits (TMX_HDR_PRETEND)
two = [None, ('skip_intro', 'skip_intro', '0', '1'), ('sound', 'on', '0', '1'), ('night_mode', 'night_mode', '1', '0'), ('vibration', 'vibration', '0', '100'), ('deadzone', 'dead_zone', '5', '0')]; every = [r for r in one + hdr + two if r] + [('hdr_menus', 'hdr_menus', '210', '200')]
os.makedirs('build/runs', exist_ok=True); saved.copy('build/runs/%s_save' % name); file = 'build/runs/%s_save/settings.ini' % name; text, rest = open(file, encoding='utf8').read().split('[keys]', 1)      # whatever the player has chosen: the test begins with the defaults
for r in every: text = re.sub(r'(?m)^%s = [^\s;]+' % r[1], '%s = %s' % (r[1], r[3]), text)
open(file, 'w', encoding='utf8').write(text + '[keys]' + rest)
env = dict(os.environ, FIRST='3:start,6:start,9:start,12:start,15:start,18:start,21:cross,23:cross,25:cross', TMX_TRACE_MENU='1', TMX_HDR_PRETEND='1', TMX_SHOT_WINDOW='1', SAVE='build/runs/%s_save' % name, SHOTS='99', TMX_RECOMP_MENU='0' if off else '1'); p = subprocess.Popen([shutil.which('bash'), 'tools/live.sh', 'start', name, '120'], env=env, stdout=subprocess.DEVNULL)
def log(): return open(D + 'log.txt', errors='replace').read() if os.path.exists(D + 'log.txt') else ''
def ini(): return dict(re.findall(r'(?m)^(\w+) = ([^\s;]+)', open(D + 'user/settings.ini', encoding='utf8').read().split('[keys]')[0]))
bad = []; ctypes.windll.shcore.SetProcessDpiAwareness(2); lines = ctypes.windll.user32.GetSystemMetrics(1); suits = dict(resolution=os.environ.get('SUITS') or next((r for n, r in ((2160, '3840x2160'), (1440, '2560x1440'), (1080, '1920x1080')) if lines >= n), '1280x720'))      # the defaults are what suits the PC, by its display; a weak graphics card gets less: SUITS=1280x720
def press(b, want='', wait=4):
    n = len(log()); open(D + 'press.txt', 'a').write('0:%s/0.1\n' % b); t = time.time(); time.sleep(.55)
    while want and not re.search(want, log()[n:]) and time.time() - t < wait: time.sleep(.1)
    if want and not re.search(want, log()[n:]): bad.append('%s: no "%s"' % (b, want))
while p.poll() is None and not log(): time.sleep(.1)      # it waits for its turn at the graphics card
t = time.time()
while 'page 64B00008' not in log() and time.time() - t < 60: time.sleep(.2)
time.sleep(1)
if 'page 64B00100' in log(): press('circle', 'page 64B00008'); time.sleep(.5)
for i in range(3): press('down')
press('cross', 'page 64B00014')
if 'Recomp is in the Options' not in log(): print('menu: WRONG, no Recomp in the Options'); p.wait(); sys.exit(1)
time.sleep(.5); press('up'); press('cross')
before = ini()
def rows(l):
    for r in l:
        if r: press('right', r'menu: %s = %s\s' % (r[0], re.escape(r[2])))
        press('down')
def picture(n):
    open(D + 'ask.tmp', 'w').write('now'); os.replace(D + 'ask.tmp', D + 'ask.txt'); t = time.time()
    while not os.path.exists(D + 'now.png') and time.time() - t < 4: time.sleep(.1)
    time.sleep(.4); [os.replace(D + 'now.png' + e, D + n + '.png' + e) for e in ('', '.hdr') if os.path.exists(D + 'now.png' + e)]
rows(one); press('cross'); picture('display'); rows(hdr); picture('display_on'); press('circle'); press('down'); press('cross'); rows(two); now = ini(); bad += ['%s is %s in the file' % (r[1], now[r[1]]) for r in every if now[r[1]] != r[2]]
if 'graphics: HDR10' not in log() or 'keeps its light above white' not in log(): bad.append('HDR did not start at once')
if '90 pictures a second' not in log() or not re.search(r"timers go from steps of 16\.667 ms to 11\.111 ms", log()): bad.append('the frame rate did not change at once')
press('square', 'defaults of this page'); press('circle'); press('square', 'defaults of this page'); press('up'); press('cross'); press('square', 'defaults of this page'); time.sleep(.5); now = ini(); bad += ['%s is %s after the defaults' % (r[1], now[r[1]]) for r in every if now[r[1]] != (suits.get(r[1]) or r[3])]
if 'graphics: HDR off' not in log(): bad.append('HDR did not stop')
press('circle'); press('down')
other = [k for k in now if now[k] != (suits.get(k) or before.get(k))]; bad += ['%s was changed too' % other] if other else []
press('cross'); press('cross', 'page 64B00165'); time.sleep(.6); press('circle', 'page 64B00014 from 64B00165'); time.sleep(.4); press('circle'); press('circle'); press('circle', 'page 64B00008', 3); open(D + 'press.txt', 'a').write('0:start\n')
print('menu:', 'WRONG ' + '; '.join(bad) if bad else 'ok, %d settings changed, saved and put back' % len(every), '(%s)' % name); p.wait(); sys.exit(bool(bad))
