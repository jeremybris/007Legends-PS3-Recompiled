"""python tools/ppc.py refs ADDRESS | callers ADDRESS | dis FROM TO : where the game's program names an address (lis + addi), who calls a function, and a listing (capstone)"""
import struct, sys, os
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); d = open('exe/game/EBOOT.elf', 'rb').read(); ph = struct.unpack_from('>Q', d, 32)[0]; o, v, _, n = struct.unpack_from('>QQQQ', d, ph + 8); W = struct.unpack_from('>%dI' % (n // 4), d, o)
import re
def start(a):                                                          # the function: back to its stdu r1
    i = (a - v) // 4
    while W[i] & 0xFFFF0003 != 0xF8210001: i -= 1
    return v + 4 * i
def callers(t): return [v + 4 * i for i, w in enumerate(W) if w >> 26 == 18 and not w & 2 and (v + 4 * i + ((w & 0x3FFFFFC) ^ 0x2000000) - 0x2000000) == t]
def refs(t):
    hi, lo = (t + 0x8000) >> 16 & 0xFFFF, t & 0xFFFF; r = []
    for i, w in enumerate(W):
        if w >> 26 == 15 and w & 0xFFFF == hi and not w >> 16 & 31: 
            x = w >> 21 & 31; r += [v + 4 * k for k in range(i + 1, min(i + 40, len(W))) if W[k] >> 26 == 14 and W[k] & 0xFFFF == lo and (W[k] >> 16 & 31) == x][:1]
    return r
if __name__ == '__main__':
    k, a = sys.argv[1], int(sys.argv[2], 16)
    if k == 'dis':
        import capstone; b = int(sys.argv[3], 16); cs = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_64 | capstone.CS_MODE_BIG_ENDIAN)
        for x in range(a, b, 4): t = next(cs.disasm(d[o + x - v:o + x - v + 4], x), None); print('%x  %s' % (x, t.mnemonic + ' ' + t.op_str if t else '.long 0x%08x' % W[(x - v) // 4]))
    else: print([('%X' % x, 'in %X' % start(x)) for x in (callers if k == 'callers' else refs)(a)])
