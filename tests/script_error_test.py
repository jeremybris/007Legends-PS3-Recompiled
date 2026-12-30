"""python tests/script_error_test.py: hidden, goes on from a copy of the player's save (SAVE, default user) in a mission, and three calls of its scripts find no function (TMX_SCRIPT_ERROR). Each has to be written into the log with
Lua's own words, and the game has to play on for the rest of the run, as on the console. A translation that does not know the places Lua jumps back to stops at the first one with code 3. 70 s"""
import os, re, saved, shutil, subprocess, sys, time
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); name = 'script_%d' % time.time(); D = 'build/runs/%s/' % name; SECONDS = 70; os.makedirs(D); saved.copy(D + 'user')
press = '3:start,6:start,9:start,12:start,15:start,18:start,21:cross,23.5:cross,26:cross,29:cross,32:cross,' + ','.join('%d:%s/1.5' % (t, 'ly-' if t % 4 else 'rx+') for t in range(36, SECONDS, 2))
subprocess.run([shutil.which('bash'), 'tools/run.sh', name, str(SECONDS)], env=dict(os.environ, TMX_SCRIPT_ERROR='1', TMX_PRESS=press, TMX_SHOT=os.path.abspath(D).replace('\\', '/'), TMX_SHOT_AT='+10s', TMX_SKIP_INTRO='1'), stdout=subprocess.DEVNULL)
log = open(D + 'log.txt', errors='replace').read(); made = [float(x) for x in re.findall(r'(?m)^\s*([\d.]+) .*test: a mission\'s script call finds no function', log)]; told = re.findall(r'script error \d+: (.*attempt to call.*)', log)
end = re.search(r'STOPPED: (.*)', log); last = max([float(x) for x in re.findall(r'(?m)^\s*([\d.]+) graphics\s+flip ', log)] or [0]); wrong = 0
def need(ok, text):
    global wrong; print(('right  ' if ok else 'WRONG  ') + text); wrong += not ok
need(len(made) == 3, 'script calls without a function: %d, at %s' % (len(made), ' '.join('%.0f' % x for x in made))); need(len(told) >= 3, 'errors with Lua\'s words in the log: %d%s' % (len(told), ', ' + told[0] if told else ''))
need(bool(end) and 'seconds are over' in end[1], 'how it ended: ' + (end[1][:160] if end else 'by itself')); need(bool(made) and last > made[0] + 15, 'pictures until %.0f s' % last); print('%d wrong' % wrong); sys.exit(wrong != 0)
