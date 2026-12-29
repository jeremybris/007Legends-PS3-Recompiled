"""All pictures of a run on one sheet: python tools/sheet.py RUN [COLUMNS]     writes build/runs/RUN/sheet.png"""
import sys
from pathlib import Path
from PIL import Image, ImageDraw
d = Path('build/runs') / sys.argv[1]; n = int(sys.argv[2]) if len(sys.argv) > 2 else 5; f = sorted((d / 'shots').glob('*.png')) or sorted(d.glob('shot_*.png')) or sys.exit('no pictures there: PICTURES=5 bash tools/run.sh NAME SECONDS makes some'); w, h = 384, 216
s = Image.new('RGB', (w * n, (h + 14) * ((len(f) + n - 1) // n)), (40, 40, 40)); t = ImageDraw.Draw(s)
for i, p in enumerate(f): x, y = i % n * w, i // n * (h + 14); s.paste(Image.open(p).convert('RGB').resize((w, h)), (x, y + 14)); t.text((x + 4, y + 1), p.stem[5:], fill=(255, 255, 255))
s.save(d / 'sheet.png'); print(len(f), 'pictures')
