"""python tests/errors_test.py: the game recovers from errors of its scripts (Lua 5.1) and of loading by jumping back to a place it saved before (setjmp, longjmp). Each function that saves such a place must have been
translated so that it can be jumped back to; else the port stops with code 3, "longjmp to ..., which this thread has not set", where the console plays on. Most of these calls go over a stub of the linker.
Finds setjmp, its stubs and who calls them in the program itself, and does not ask the translator. Without exe/game/EBOOT.elf and generated/ there is nothing to look at: that is an error, not a pass."""
import bisect, re, struct, sys
from pathlib import Path
here = Path(__file__).resolve().parent.parent; d = (here / 'exe/game/EBOOT.elf').read_bytes(); gen = here / 'generated/ppu'
o, v, _, n = struct.unpack_from('>QQQQ', d, struct.unpack_from('>Q', d, 32)[0] + 8); W = struct.unpack_from('>%dI' % (n // 4), d, o)
starts = sorted(int(x, 16) for x in re.findall(r'\{0x([0-9A-F]+), f_', (gen / 'ppu_table.cpp').read_text()))
# setjmp: the place is rounded up to 16 bytes, r1 and r2 are kept in it, and somewhere below 0 is given back; longjmp begins alike and loads them
sets = [v + 4 * i for i in range(len(W) - 4) if W[i] == 0x3863000F and W[i + 1] == 0x786306E4 and W[i + 2] >> 16 == 0xF823]
jumps = {}
for i, w in enumerate(W):
    if w >> 26 == 18 and not w & 2: li = w & 0x03FFFFFC; jumps.setdefault(v + 4 * i + (li - (1 << 26) if li >> 25 else li), []).append((i, w & 1))
wrong = 0
def need(ok, text):
    global wrong; print(('right  ' if ok else 'WRONG  ') + text); wrong += not ok
need(len(sets) == 1, 'one setjmp: ' + ' '.join('%X' % a for a in sets)); places = set(sets)
for a in sets:
    for i, link in jumps.get(a, []):
        if not link:
            k = i
            while k > i - 3 and W[k] != 0xF8410028: k -= 1             # the stub begins where it keeps r2
            places.add(v + 4 * k)
calls = sorted(v + 4 * i for p in places for i, link in jumps.get(p, []) if link); need(len(calls) >= 2, 'who saves a place: ' + ' '.join('%X' % a for a in calls))
text = {f: f.read_text() for f in gen.glob('ppu_*.cpp')}
for a in calls:
    f = starts[bisect.bisect(starts, a) - 1]; body = next((m[1] for t in text.values() if (m := re.search(r'TM_FUNC\(f_%08X\) \{(.*?)\n\}' % f, t, re.S))), None)
    need(body is not None and 'TMX_SETJMP' in body, '%X in %X can be jumped back to' % (a, f))
print('%d wrong' % wrong); sys.exit(wrong != 0)
