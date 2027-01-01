"""SAVE=FOLDER python tests/content_test.py [console | damaged]: a hidden start with additional content (DLC), 50 s. FOLDER is a user folder of the game in which the DLC was added and unlocked; a copy is used.
The main menu has to come without a press for the prompt "Additional content found."; `console`: with the prompt, has to fail; `damaged`: the unlocked DLC is spoilt in the copy, and the game has to say so still.
CONTENT=FOLDER: the folder "updates or DLC" to take the DLC from anew, as at a first start; the version of the disc needs it, without the program of the update, which it would refuse together with the DLC"""
import os, re, saved, shutil, subprocess, sys, time
from pathlib import Path
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); how = (sys.argv[1:] or ['found'])[0]; how in ('found', 'console', 'damaged') or sys.exit(__doc__)
name = 'content_%s_%d' % (how, time.time()); os.makedirs('build/runs', exist_ok=True); copy = Path(saved.copy('build/runs/%s_save' % name)); dlc = [f for f in (copy / 'unlocked').rglob('*') if f.is_file()]
dlc or sys.exit('no unlocked DLC in this folder')
if how == 'damaged':
    for f in dlc: f.write_bytes(bytes(len(f.read_bytes())))
content = os.environ.get('CONTENT')
if content: (copy / 'updates_and_dlc.txt').unlink(missing_ok=True)
presses = '3:start,6:start,9:start,12:start,15:start,18:start,21:cross,23:cross'      # the last cross is for the page before the check; none is made after it
env = dict(os.environ, FIRST=presses, SAVE=str(copy).replace('\\', '/'), SHOTS='30s,40s', TMX_SHOT_WINDOW='1', TMX_SHOT_COVER='1', TMX_TRACE_MENU='1', TMX_CONTENT_PROMPT='1' if how == 'console' else '0')
if content:
    alone = Path('build/runs/%s_dlc' % name).resolve(); shutil.copytree(content, alone, ignore=lambda d, names: [n for n in names if n.upper() == 'EBOOT.BIN' or n.lower().endswith('.rap')]); env['TMX_CONTENT'] = str(alone).replace('\\', '/')
subprocess.run([shutil.which('bash'), 'tools/live.sh', 'start', name, '50'], env=env, stdout=subprocess.DEVNULL); log = open('build/runs/%s/log.txt' % name, errors='replace').read()
menu = re.search(r'([\d.]+) \S+ +menu: page 64B00008', log); found = 'additional content: ' in log; prompt = 'menu: text 49201F40' in log; spoilt = 'menu: text 49201F41' in log
print('content %s, prompt %s, warning %s, main menu %s (%s)' % ('found' if found else 'not found', 'shown' if prompt else 'not shown', 'shown' if spoilt else 'not shown', 'after %s s' % menu[1] if menu else 'not reached', name))
ok = spoilt and not menu if how == 'damaged' else bool(found and not prompt and not spoilt and menu); print('content %s:' % how, 'ok' if ok else 'WRONG'); sys.exit(not ok)
