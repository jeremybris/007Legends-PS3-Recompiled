"""python tests/window_test.py [window]: a new player's hidden start. The settings made then have to say fullscreen = 1 and skip_intro = 1, the window has to be borderless and as large as the screen, and the pointer
must not appear when the mouse is moved. `window`: TMX_FULLSCREEN=0 has to give a window with a frame. The window is told that it is in front; it is never shown. The rule for the pointer in all cases: `dialogs` in the kit's system tests"""
import ctypes, ctypes.wintypes as W, os, re, shutil, subprocess, sys, time
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); small = sys.argv[1:] == ['window']; name = 'win_%s_%d' % ('small' if small else 'full', time.time()); U = ctypes.WinDLL('user32'); U.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
env = dict(os.environ, TMX_PRESS='90:start'); env.pop('TMX_FULLSCREEN', None); env.pop('TMX_SKIP_INTRO', None)
if small: env['TMX_FULLSCREEN'] = '0'
p = subprocess.Popen([shutil.which('bash'), 'tools/run.sh', name, '18'], env=env, stdout=subprocess.DEVNULL); time.sleep(1); log = 'build/runs/%s/log.txt' % name; h = 0
while p.poll() is None and not (os.path.exists(log) and os.path.getsize(log)): time.sleep(.1)      # it waits for its turn at the graphics card
t = time.time()
def look(w, _):
    global h; c = ctypes.create_unicode_buffer(40); U.GetClassNameW(w, c, 40); t = ctypes.create_unicode_buffer(80); U.GetWindowTextW(w, t, 80)
    if c.value == 'tmx' and t.value: h = w
    return 1
look = ctypes.WINFUNCTYPE(ctypes.c_int, W.HWND, W.LPARAM)(look)
for f in (U.GetWindowRect, U.GetWindowLongW, U.IsWindowVisible, U.PostMessageW, U.GetClassNameW, U.GetWindowTextW): f.argtypes = [W.HWND] + {'GetWindowRect': [ctypes.c_void_p], 'GetWindowLongW': [ctypes.c_int], 'IsWindowVisible': [], 'PostMessageW': [W.UINT, W.WPARAM, W.LPARAM]}.get(f.__name__, [ctypes.c_wchar_p, ctypes.c_int])
while not h and time.time() - t < 12: U.EnumWindows(look, 0); time.sleep(0.2)
time.sleep(10); r = W.RECT(); U.GetWindowRect(h, ctypes.byref(r)); style = U.GetWindowLongW(h, -16); screen = (U.GetSystemMetrics(0), U.GetSystemMetrics(1)); seen = U.IsWindowVisible(h)
for i in range(25): U.PostMessageW(h, 6, 1, 0); U.PostMessageW(h, 0x200, 0, (300 + 9 * i) << 16 | (300 + 7 * i)); time.sleep(0.1)
time.sleep(0.6); p.wait(); text = open(log, errors='replace').read(); told = re.findall(r'the pointer: (\w+) \(([^)]*)\)', text); ini = open('build/runs/%s/user/settings.ini' % name).read()
new = [bool(re.search(r'(?m)^%s = 1\b' % k, ini)) for k in ('fullscreen', 'skip_intro')]; whole = bool(style & 0x80000000) and not style & 0xC00000 and (r.right - r.left, r.bottom - r.top) == screen; shown = any(a == 'shown' and 'in front' in b for a, b in told)
print('style %X,' % (style & 0xFFFFFFFF), 'new settings', new, 'window %dx%d of %dx%d, borderless over the whole screen %s, pointer shown in front %s, visible %s' % (r.right - r.left, r.bottom - r.top, *screen, whole, shown, bool(seen)), told)
ok = all(new) and whole != small and not shown; print('window:', 'ok' if ok else 'WRONG'); sys.exit(not ok)
