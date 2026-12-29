"""python tools/timed.py PROGRAM: runs it and says how much processor time it took; tools/run.sh uses it (out.txt of the run)"""
import ctypes as C, subprocess, sys, time
t = time.time(); p = subprocess.Popen(sys.argv[1:]); r = p.wait(); x = [C.c_ulonglong() for _ in range(4)]; C.windll.kernel32.GetProcessTimes(C.c_void_p(int(p._handle)), *map(C.byref, x)); s = time.time() - t
print('%s: %.1f s, processor %.1f s, %.2f cores, exit %d' % (sys.argv[1].replace('\\', '/').split('/')[-1], s, (x[2].value + x[3].value) / 1e7, (x[2].value + x[3].value) / 1e7 / s, r)); sys.exit(r)
