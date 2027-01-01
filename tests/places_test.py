"""python tests/places_test.py: the table of addresses (src/places.h) against the lists of both versions and the two programs. Nothing is started.
Every address of a row has to stand in that version's hooks or patches, and in none of the other's; those that are only called or compared have to have the same code in both programs, but for moved addresses. A program that is not there is said, and is an error."""
import re, struct, sys
from pathlib import Path
R = Path(__file__).resolve().parent.parent; wrong = 0
def need(ok, text):
    global wrong; wrong += not ok; ok or print('WRONG  ' + text)
rows = [(m[1], int(m[2], 16), int(m[3], 16)) for m in re.finditer(r'X\((\w+), 0x(\w+), 0x(\w+)\)', (R / 'src/places.h').read_text('utf8'))]; only_called = {'sound', 'walk', 'lights_end', 'string_of', 'lua_text', 'mission'}
listed = lambda *f: {int(l.split()[0], 16) for x in f for l in (R / x).read_text('utf8').splitlines() if l.split(';')[0].strip()}
lists = listed('hooks.txt', 'patches.txt'), listed('hooks_101.txt', 'patches_101.txt'); need(len(rows) == 24, f'{len(rows)} rows'); used = ' '.join(p.read_text('utf8') for p in (R / 'src').glob('*.cpp'))
for n, *at in rows:
    need('at_.' + n in used, f'{n} is not used'); need(at[0] != at[1], f'{n}: the same in both')
    for k in (0, 1):
        if n not in only_called: need(at[k] in lists[k], f'{n}: {at[k]:X} is not in the lists of version {k}'); need(at[k] not in lists[1 - k], f'{n}: {at[k]:X} is in the lists of the other version')
need(not re.search(r'0x[0-9A-Fa-f]{5,6} - g_code_begin|take\(0x[0-9A-Fa-f]{5,}|at == 0x[0-9A-Fa-f]{5,}', used), 'an address stands in a source and not in the table')
def words(f):
    d = (R / f).read_bytes(); ph, = struct.unpack_from('>Q', d, 32); n, = struct.unpack_from('>H', d, 56); s = [struct.unpack_from('>IIQQQQQQ', d, ph + 56 * i) for i in range(n)]
    def word(at): return next((struct.unpack_from('>I', d, o + at - va)[0] for t, _, o, va, _, fs, _, _ in s if t == 1 and va <= at < va + fs), None)
    return word
there = [(R / f).is_file() for f in ('exe/game/EBOOT.elf', 'exe/update/EBOOT.elf')]; need(all(there), f'the unpacked programs of both versions: {there}')
if all(there):
    a, b = words('exe/game/EBOOT.elf'), words('exe/update/EBOOT.elf'); same = lambda x, y: x is not None and y is not None and x >> 26 == y >> 26 and (x == y or x >> 26 in (14, 15, 16, 18, 24, 32, 58, 62, 48, 50, 36))
    for n, x, y in rows: k = [i for i in range(12) if not same(a(x + 4 * i), b(y + 4 * i))]; need(not k, f'{n}: other code at {x:X} and {y:X}, words {k}')
    L = [sorted((l.split() for l in (R / f).read_text('utf8').splitlines() if l.split(';')[0].strip()), key=lambda l: int(l[0], 16)) for f in ('patches.txt', 'patches_101.txt')]; need(len(L[0]) == len(L[1]), 'as many patches in both')
    for l, w in zip(L, (a, b)):
        for x in l: need(w(int(x[0], 16)) == int(x[1], 16), f'patch {x[0]}: the program has {w(int(x[0], 16)):X} there, not {x[1]}')
print(f'{len(rows)} addresses, {wrong} wrong'); sys.exit(wrong != 0)
