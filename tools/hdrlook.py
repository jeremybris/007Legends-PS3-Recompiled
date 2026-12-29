"""python tools/hdrlook.py PNG.hdr [OUT.png]: what goes to the window with HDR (beside a picture of a run with TMX_HDR=1): nits, and a picture with the light in steps: grey as SDR up to white, then blue to 2 times white, green to 3, yellow to 4, red above. Import nits() for tests"""
import sys
import numpy as np
INV = np.linalg.inv(np.array([[0.627404, 0.329283, 0.043313], [0.069097, 0.919540, 0.011362], [0.016391, 0.088013, 0.895595]]))
def nits(p): d = np.fromfile(p, np.uint32); w, h = d[:2]; x = d[2:].reshape(h, w); m = (np.stack([x & 1023, x >> 10 & 1023, x >> 20 & 1023], -1) / 1023.0) ** (1 / 78.84375); return (10000 * (np.maximum(m - 0.8359375, 0) / (18.8515625 - 18.6875 * m)) ** (1 / 0.1593017578125)) @ INV.T
if __name__ == '__main__':
    from PIL import Image
    n = nits(sys.argv[1]); white = float(sys.argv[3]) if len(sys.argv) > 3 else 200; m = n.max(-1); print('%dx%d: brightest %.0f nits, above white %.2f %%, above 2x %.2f %%, above 3x %.2f %%, median %.1f' % (m.shape[1], m.shape[0], m.max(), *(100 * (m > white * k * 1.02).mean() for k in (1, 2, 3)), np.median(m)))
    if len(sys.argv) > 2:
        o = np.repeat((255 * np.clip(m / white, 0, 1) ** (1 / 2.2) * .7)[..., None], 3, -1)
        for k, c in ((1.02, (60, 90, 255)), (2, (40, 220, 60)), (3, (250, 230, 40)), (4, (255, 50, 30))): o[m > white * k] = c
        Image.fromarray(o.astype(np.uint8)).resize((960, 540)).save(sys.argv[2])
