"""Draws the program's icon, launcher/icon/game.ico: our own drawing, nothing from the game. python tools/make_icon.py"""
from pathlib import Path
from PIL import Image, ImageDraw
S = 1024; im = Image.new('RGBA', (S, S), (0, 0, 0, 0)); d = ImageDraw.Draw(im); BRASS, LIGHT, DARK = (199, 154, 75, 255), (242, 215, 156, 255), (24, 25, 27, 255)
d.rounded_rectangle((32, 32, S - 32, S - 32), 180, fill=DARK); d.rounded_rectangle((56, 56, S - 56, S - 56), 158, outline=BRASS, width=14)
c = S // 2; d.ellipse((c - 290, c - 290, c + 290, c + 290), outline=LIGHT, width=44)      # a dial with four marks and one hand
for dx, dy in ((0, -1), (1, 0), (0, 1), (-1, 0)): x, y = c + dx * 225, c + dy * 225; w, h = (18, 46) if dy else (46, 18); d.rectangle((x - w, y - h, x + w, y + h), fill=BRASS)
d.polygon([(c - 34, c + 34), (c + 34, c - 34), (c + 178, c - 178)], fill=LIGHT); d.polygon([(c - 34, c + 34), (c + 34, c + 34), (c + 178, c - 178)], fill=BRASS); d.ellipse((c - 52, c - 52, c + 52, c + 52), fill=LIGHT)
out = Path(__file__).resolve().parent.parent / 'launcher/icon/game.ico'; out.parent.mkdir(parents=True, exist_ok=True)
im.resize((256, 256), Image.LANCZOS).save(out, sizes=[(n, n) for n in (16, 24, 32, 48, 64, 128, 256)]); print(out.name, out.stat().st_size)
