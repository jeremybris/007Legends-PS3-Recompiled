"""python tools/drawstate.py FRAME.tmxf DRAW: blending, targets and vertices of one draw of a recorded frame (draws counted as replay.cpp does: from 0, by begin/end)"""
import struct, sys
d = open(sys.argv[1], 'rb').read(); want = int(sys.argv[2]); magic, ver, n, scr = struct.unpack_from('<4I', d, 0); o = 16
R = 0x10000 // 4; import re
def go(regs):
    global o
    reg = list(struct.unpack_from('<%dI' % regs, d, o)); p = o + 4 * regs + 512 * 16 + CONST; cmd = struct.unpack_from('<%dI' % (2 * n), d, p); return reg, cmd, p + 8 * n
CONST = 512 * 16
reg, cmd, end = go(int(sys.argv[3], 0) if len(sys.argv) > 3 else R)
draws = -1; inside = False; hit = []
mem = {}
q = end + 8 * 16
def scan(q):                                                           # memory follows behind the screens: { space, offset, 100000 }
    while True:
        s, off, size = struct.unpack_from('<3I', d, q)
        if s == 0xFFFFFFFF: return
        assert s in (0, 1) and size == 0x100000, (hex(q), s, hex(off), hex(size)); mem[s, off >> 20] = q + 12; q += 12 + size
for q in range(end, end + 1024, 4):
    if struct.unpack_from('<I', d, q + 8)[0] == 0x100000 and struct.unpack_from('<I', d, q)[0] == 0:
        scan(q); break
def byte(space, off, k): return d[mem[space, off >> 20] + (off & 0xFFFFF):][:k] if 0 else d[mem[space, off >> 20] + (off & 0xFFFFF):mem[space, off >> 20] + (off & 0xFFFFF) + k]
arr = []
for i in range(n):
    m, x = cmd[2 * i], cmd[2 * i + 1]
    if m // 4 < len(reg): reg[m // 4] = x
    if m == 0x1808:
        if x: arr = []
        elif arr: 
            draws += 1
            if draws == want: break
    elif m in (0x1814, 0x1824): arr.append((m, x))
r = lambda a: reg[a // 4]
print('draws seen', draws, 'primitive arrays', [(hex(a), x & 0xFFFFFF, (x >> 24) + 1) for a, x in arr])
print('blend on %X, func %08X %08X, equation %08X, colour mask %08X, srgb write %X, surface format %X, alpha test %X %X %X' % (r(0x310), r(0x314), r(0x318), r(0x320), r(0x324), r(0x1D0C) if 0 else r(0x1FF8) if 0 else 0, r(0x208), r(0x304), r(0x308), r(0x30C)))
for k in (0, 6, 7):
    f = r(0x1740 + 4 * k); off = r(0x1680 + 4 * k); base = r(0x1738); a = (off & 0x7FFFFFFF) + base; print('stream %d format %08X at %X' % (k, f, a))
    if f >> 4 & 15:
        st = f >> 8 & 255; c = f >> 4 & 15; t = f & 15; first = arr[0][1] & 0xFFFFFF
        for v in range(min(4, (arr[0][1] >> 24) + 1)):
            b = byte(off >> 31, a + (first + v) * st, 16); print('   ', [round(z, 4) for z in struct.unpack('>%df' % c, b[:4 * c])] if t == 2 else b[:c].hex())
for k in (3, 7): print('constant value of attribute %d:' % k, [round(z, 4) for z in struct.unpack('<4f', struct.pack('<4I', *(r(0x1C00 + 16 * k + 4 * i) for i in range(4))))], 'as bytes %08X' % r(0x1940 + 4 * k))
