# Mousiggler - Copyright (C) 2026 Jean-Michel EZES - SPDX-License-Identifier: GPL-3.0-or-later
# Découpe les icônes Mousiggler dans l'image fournie (res/source-icons.png) :
#  - app.ico     : icône carrée de l'exe
#  - tray.ico    : petite icône ronde de la zone de notification
#  - paused.ico  : la même, en gris (application en pause)
import sys
from PIL import Image, ImageDraw, ImageOps, ImageEnhance
src, out = sys.argv[1], sys.argv[2]
img = Image.open(src).convert("RGBA")
SS = 4  # suréchantillonnage du masque (bords lissés)

def masked(box, shape, radius=0):
    crop = img.crop(box)
    w, h = crop.size
    m = Image.new("L", (w * SS, h * SS), 0)
    d = ImageDraw.Draw(m)
    if shape == "circle":
        d.ellipse((0, 0, w * SS - 1, h * SS - 1), fill=255)
    else:
        d.rounded_rectangle((0, 0, w * SS - 1, h * SS - 1), radius=radius * SS, fill=255)
    crop.putalpha(m.resize((w, h), Image.LANCZOS))
    return crop

def save_ico(im, name, sizes):
    big = im.resize((256, 256), Image.LANCZOS)
    imgs = [im.resize((s, s), Image.LANCZOS) for s in sizes]
    big.save(f"{out}/{name}.ico", sizes=[(s, s) for s in sizes], append_images=imgs)
    big.save(f"{out}/{name}_preview.png")

app = masked((169, 217, 503, 550), "rect", radius=68)
save_ico(app, "app", [16, 20, 24, 32, 40, 48, 64, 128, 256])

tray = masked((790, 332, 889, 431), "circle")
save_ico(tray, "tray", [16, 20, 24, 32, 40, 48, 64])

alpha = tray.getchannel("A")
grey = ImageOps.grayscale(tray.convert("RGB"))
grey = ImageEnhance.Brightness(grey).enhance(2.2).convert("RGBA")
grey.putalpha(alpha)
save_ico(grey, "paused", [16, 20, 24, 32, 40, 48, 64])
print("ok")
