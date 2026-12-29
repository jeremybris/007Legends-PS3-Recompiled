"""python tests/intro_test.py [off]: a hidden start of 20 s without a button. With skip_intro no video may start, and the game has to come past the legal notice; `off`: as on the console, has to fail"""
import os, re, shutil, subprocess, sys, time
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); off = sys.argv[1:] == ['off']; name = 'intro_%s_%d' % ('off' if off else 'on', time.time())
subprocess.run([shutil.which('bash'), 'tools/run.sh', name, '20'], env=dict(os.environ, TMX_SKIP_INTRO='0' if off else '1', TMX_PRESS='90:start'), stdout=subprocess.DEVNULL)
log = open('build/runs/%s/log.txt' % name, errors='replace').read(); left = len(re.findall('skip: logo', log)); played = len(re.findall('"Bink Snd" starts', log)); music = 'EUROSOUND_COM_STR.000' in log      # the title's music
print('%d logos left out, %d videos played, title %s' % (left, played, 'reached' if music else 'not reached')); ok = left == 3 and not played and music; print('intro:', 'ok' if ok else 'WRONG'); sys.exit(not ok)
