"""Render multi-colour Langton ants (rule string of R/L; colour c -> turn rule[c], then c -> c+1 mod n). For the site."""
import sys, numpy as np
from PIL import Image
def run(rule, steps, size=6000):
    n = len(rule); turn = [1 if ch == "R" else -1 for ch in rule]
    g = np.zeros((size, size), np.uint8); x = y = size // 2; d = 0; DX = (0, 1, 0, -1); DY = (-1, 0, 1, 0)
    gl = g  # local alias
    for t in range(steps):
        c = gl[y, x]; d = (d + turn[c]) % 4; gl[y, x] = (c + 1) % n; x += DX[d]; y += DY[d]
        if not (0 < x < size - 1 and 0 < y < size - 1): print("edge at", t); break
    return g, n
def save(rule, steps, out, px=700):
    g, n = run(rule, steps)
    ys, xs = np.nonzero(g); pad = 10
    y0, y1, x0, x1 = ys.min() - pad, ys.max() + pad, xs.min() - pad, xs.max() + pad
    s = max(y1 - y0, x1 - x0); cy, cx = (y0 + y1) // 2, (x0 + x1) // 2
    crop = g[max(0, cy - s // 2):cy + s // 2, max(0, cx - s // 2):cx + s // 2]
    pal = np.array([[250, 248, 242], [30, 30, 30], [140, 20, 30], [40, 90, 160], [200, 150, 40], [60, 140, 90], [120, 60, 150], [90, 90, 90]], np.uint8)
    img = Image.fromarray(pal[crop]).resize((px, px), Image.NEAREST if s < px else Image.BOX)
    img.save(out); print(rule, steps, "crop", s, "->", out)
if __name__ == "__main__":
    save(sys.argv[1], int(sys.argv[2]), sys.argv[3])
