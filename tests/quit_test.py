"""python tests/quit_test.py main | pause [off]: hidden; presses square for Quit Game in the main menu or in the pause menu of the resumed game, answers no with circle and with cross on NO, then yes, and looks whether the game ends by itself and cleanly.
In the main menu it also goes up from the first row to the sixth, "Quit Game", and down again, looks at its bar in the picture (plain and chosen) and lets it ask by cross; the yes at the end is given there.
Pictures: build/runs/NAME/list.png and question.png. `off`: TMX_RECOMP_MENU=0, has to fail"""
import os, re, saved, shutil, subprocess, sys, time
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); pause = 'pause' in sys.argv; off = 'off' in sys.argv; name = 'quit_%s_%d' % ('pause' if pause else 'main', time.time()); D = 'build/runs/%s/' % name; bad = []
saved.copy('build/runs/%s_save' % name); first = '3:start,6:start,9:start,12:start,15:start,18:start,21:cross,23:cross,25:cross' + (',27:cross,29:cross,31:cross,33:cross,35:cross,37:cross' if pause else '')
env = dict(os.environ, FIRST=first, TMX_TRACE_MENU='1', SAVE='build/runs/%s_save' % name, SHOTS=os.environ.get('SHOTS', '99'), TMX_RECOMP_MENU='0' if off else '1'); p = subprocess.Popen([shutil.which('bash'), 'tools/live.sh', 'start', name, '80'], env=env, stdout=subprocess.DEVNULL)
def log(): return open(D + 'log.txt', errors='replace').read() if os.path.exists(D + 'log.txt') else ''
def until(want, wait, n=0):
    t = time.time()
    while not re.search(want, log()[n:]):
        if time.time() - t > wait: return False
        time.sleep(.1)
    return True
def press(b, want='', wait=4):
    n = len(log()); open(D + 'press.txt', 'a').write('0:%s/0.1\n' % b); time.sleep(.6)
    if want and not until(want, wait, n): bad.append('%s: no "%s"' % (b, want))
def picture(n):
    if os.path.exists(D + 'now.png'): os.remove(D + 'now.png')
    open(D + 'ask.tmp', 'w').write('now'); os.replace(D + 'ask.tmp', D + 'ask.txt'); t = time.time()
    while not os.path.exists(D + 'now.png') and time.time() - t < 4: time.sleep(.1)
    time.sleep(.4); os.path.exists(D + 'now.png') and os.replace(D + 'now.png', D + n + '.png')
while p.poll() is None and not log(): time.sleep(.1)      # it waits for its turn at the graphics card
def give_up(why): print('quit %s: WRONG, %s (%s)' % ('pause' if pause else 'main', why, name)); p.wait(); sys.exit(1)
if pause:
    if not until(r'\n +4[2-9]\.', 70): give_up('the game did not come so far')
    time.sleep(4); press('start', 'page 64B0012A', 8); time.sleep(3)
else:
    if not until('page 64B00008', 60): give_up('no main menu')
    time.sleep(1)
    if 'page 64B00100' in log(): press('circle', 'page 64B00008')
    time.sleep(1)
if 'Quit Game stands beside Back' not in log(): give_up('no Quit Game beside Back')
picture('list')
press('square', r'DIALOG \d+: Quit the game'); time.sleep(.4); picture('question'); press('circle', 'the player stays'); time.sleep(.6)
press('square', r'DIALOG \d+: Quit the game'); press('cross', 'the player stays'); time.sleep(.6); picture('after')
if p.poll() is not None: bad.append('the game ended after a no')
last = 'square'
if not pause:                                                     # the sixth row: up from the first goes there, up again to the fifth, down to it again, and down once more to the first
    from PIL import Image
    def at(slot, n):                                              # the bars' colours between the end of a label and the button, how much redder than blue: orange is the chosen row, blue a plain one
        picture(n); i = Image.open(D + n + '.png').convert('RGB'); w, h = i.size; c = []
        for s in range(6): x, y = .6573 * w, (.41296 + s * .03495) * h; p = i.crop((int(x - .001 * w), int(y - .005 * h), int(x + .001 * w) + 1, int(y + .005 * h))).resize((1, 1), Image.BOX).getpixel((0, 0)); c.append(p[0] - p[2])
        if [k + 1 for k in range(6) if c[k] > 60] != [slot] or [k + 1 for k in range(6) if c[k] < -20] != [k for k in range(1, 7) if k != slot]: bad.append('%s: row %d should be the chosen one, the bars are %s' % (n, slot, c))
    at(1, 'first'); press('up'); time.sleep(.5); at(6, 'up'); press('up'); time.sleep(.5); at(5, 'up_up'); press('down'); time.sleep(.5); at(6, 'down'); press('down'); time.sleep(.5); at(1, 'down_down'); press('up'); time.sleep(.5)
    press('cross', r'DIALOG \d+: Quit the game'); press('circle', 'the player stays'); time.sleep(.6); last = 'cross'
press(last, r'DIALOG \d+: Quit the game'); press('left'); press('cross', 'the player quits'); t = time.time()
try: p.wait(15)
except subprocess.TimeoutExpired: bad.append('the game did not end'); p.wait()
took = time.time() - t; out = open(D + 'out.txt', errors='replace').read(); l = log()
if 'STOPPED' in l or 'failed while it was ending' in l: bad.append('it did not end cleanly: ' + (re.findall(r'STOPPED.*|== .*', l) or ['?'])[0][:160])
if not bad and took > 8: bad.append('it took %.1f s to end' % took)
print('quit %s:' % ('pause' if pause else 'main'), 'WRONG ' + '; '.join(bad) if bad else 'ok, ended %.1f s after the yes' % took, '(%s)' % name); sys.exit(bool(bad))
