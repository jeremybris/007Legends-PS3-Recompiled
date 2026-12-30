"""python tests/jobs_test.py [--update] [PATCHES]: every place of the game that raises the raw SPUs' count of jobs (+BA8) must be told to the resting SPU (src/waits.cpp), and the sleep for a full queue must be ours.
PATCHES: another list in place of patches.txt; a copy without the line of 8C60C8, 8C6294 or 89C2F4 has to fail.
Looks at the program itself, so a place that nobody thought of is found too. Without exe/game/EBOOT.elf there is nothing to look at: that is an error, not a pass."""
import re, struct, sys
from pathlib import Path
here = Path(__file__).resolve().parent.parent; new = '--update' in sys.argv; a = [x for x in sys.argv[1:] if x != '--update']; d = (here / ('exe/update/EBOOT.elf' if new else 'exe/game/EBOOT.elf')).read_bytes()
ph, = struct.unpack_from('>Q', d, 32); n, = struct.unpack_from('>H', d, 56); wrong = 0; raised = []; sleeps = []
listed = {int(l.split()[0], 16): l.split() for l in Path(a[0] if a else here / ('patches_101.txt' if new else 'patches.txt')).read_text('utf8').splitlines() if l.strip() and not l.startswith(';')}
for i in range(n):
    t, f, o, va, _, fs, _, _ = struct.unpack_from('>IIQQQQQQ', d, ph + 56 * i)
    if t != 1 or not f & 1: continue
    w = struct.unpack_from('>%dI' % (fs // 4), d, o)
    for k in range(2, len(w) - 4):
        if w[k] >> 26 == 32 and w[k] & 0xFFFF == 0xBA8 and w[k + 2] == (w[k] & 0x03FFFFFF | 36 << 26):      # lwz a, BA8(b); addi a, a, 1; stw a, BA8(b)
            a = w[k] >> 21 & 31
            if w[k + 1] == (14 << 26 | a << 21 | a << 16 | 1): raised.append((va + 4 * k + 12, w[k] >> 16 & 31))
        if w[k] == 0x38607530 and w[k - 2] == 0x3960008D: sleeps.append(va + 4 * k)                          # li r11, 141 (sleep); compare; li r3, 30000
place = {m[1]: int(m[3 if new else 2], 16) for m in re.finditer(r'X\((\w+), 0x(\w+), 0x(\w+)\)', (here / 'src/places.h').read_text('utf8'))}; src = {place[x] for x in ('raised', 'queued', 'full')}; assert all('at_.' + x in (here / 'src/waits.cpp').read_text('utf8') for x in ('raised', 'queued', 'full'))
def need(ok, text):
    global wrong; print(('right  ' if ok else 'WRONG  ') + text); wrong += not ok
need(len(raised) == 2, 'two places raise the count: ' + ' '.join('%X' % a for a, _ in raised)); need(len(sleeps) == 1, 'one sleep for a full queue: ' + ' '.join('%X' % a for a in sleeps))
for a, b in raised:
    need(b == 11, '%X: the table is in r11, where job_waits looks' % a); need(listed.get(a, ['', '', ''])[2] == 'first' and a in src, '%X is told to the SPU' % a)
for a in sleeps: need(listed.get(a, ['', '', ''])[2] == 'instead' and a in src, '%X sleeps for a short time' % a)
print('%d wrong' % wrong); sys.exit(wrong != 0)
