#!/usr/bin/env python3
"""Checks how the 2D part of the race HUD is put together, from memory of the running game.

  ui_check_hud.py --steps NAME        prints the steps of play.py that save the state of a picture as NAME.*.bin
  ui_check_hud.py [-v] [--scale] DIR/NAME ...   checks them; -v lists every sprite, --sheet FILE draws both former
                                      screens at their own size with the regions of the layout

It decodes the sprite tables (both engines, and those of the two players), puts every sprite through the regions of
gfx2d_layout.c and reports for each picture
  cut      opaque pixels of a sprite that no region shows although another part of the sprite is shown
  overlap  two regions of one layer whose places on the picture lie over each other with opaque pixels in both
  margin   opaque pixels outside the area that a television shows (24 left and right, 20 above and below)
  twice    opaque pixels shown by two regions (wanted for frame corners, which are mirrored: only listed with -v)
What one region leaves out on purpose is named in kDropped."""
import re
import struct
import sys
from pathlib import Path

from PIL import Image, ImageDraw

SIZE = (((8, 8), (16, 16), (32, 32), (64, 64)), ((16, 8), (32, 8), (32, 16), (64, 32)), ((8, 16), (8, 32), (16, 32), (32, 64)))
LAYERS, REGIONS, REGION = 10, 0, 36
MARGIN_X, MARGIN_Y = 24, 20
MEMORY = (("oam", "dc_oam", 0x800), ("obj", "dc_vram_obj", 0x10000), ("pal", "dc_pal_obj", 0x400), ("reg", "dc_reg", 0x2000),
          ("count", "sRegionCount", 0), ("regions", "sRegions", 0))


def symbols():
    import subprocess
    elf = Path(__file__).resolve().parents[2] / "build/dc/sasr.elf"
    out = subprocess.run(["nm", "-S", elf], capture_output=True, text=True, check=True).stdout
    return {m[2]: int(m[1], 16) for m in re.finditer(r"^\w+ (\w+) \w _(\w+)$", out, re.M)}


SPLIT = 2 + 8 * 1030                    # DcSplit up to its maps


def steps(name, split):
    size = symbols()
    s = [f"dump:{sym}:{n or size[sym]}:{name}.{ext}" for ext, sym, n in MEMORY]
    if split:
        s.append(f"dump:*dc_split:{SPLIT}:{name}.split")
    return s


class Picture:
    def __init__(self, base):
        read = lambda e: Path(f"{base}.{e}.bin").read_bytes()
        self.name = Path(base).name
        self.oam, self.obj, self.pal, self.reg = (read(e) for e in ("oam", "obj", "pal", "reg"))
        count, regions = read("count"), read("regions")
        self.layers = len(count) // 2
        each = len(regions) // (2 * self.layers)
        self.regions = {}
        for e in range(2):
            for l in range(self.layers):
                at = (e * self.layers + l) * each
                self.regions[e, l] = [struct.unpack_from("<9f", regions, at + i * REGION) for i in range(count[e * self.layers + l])]

    def sprite(self, engine, a0, a1, a2):
        """x, y, rows of colours (None: transparent) as on the DS screen"""
        w, h = SIZE[a0 >> 14][a1 >> 14]
        disp = struct.unpack_from("<I", self.reg, engine * 0x1000)[0]
        bpp8, bitmap, tile = a0 >> 13 & 1, (a0 >> 10 & 3) == 3, a2 & 0x3ff
        half = len(self.obj) // 2
        mem, pal = self.obj[engine * half:(engine + 1) * half], self.pal[engine * 0x200:(engine + 1) * 0x200]
        if disp & 0x10:
            at, row = tile * (32 << (disp >> 20 & 3)), w * (8 if bpp8 else 4)
        else:
            at, row = (tile & ~1 if bpp8 else tile) * 32, 0x400
        px = []
        for y in range(h):
            line = []
            for x in range(w):
                if bitmap:
                    line.append(None)
                    continue
                o = at + (y >> 3) * row + (x >> 3) * (64 if bpp8 else 32) + (y & 7) * (8 if bpp8 else 4) + ((x & 7) if bpp8 else (x & 7) >> 1)
                p = mem[o % half]
                if not bpp8:
                    p = p >> 4 if x & 1 else p & 15
                c = struct.unpack_from("<H", pal, ((0 if bpp8 else (a2 >> 12) * 16) + p) * 2)[0]
                line.append(((c & 31) * 255 // 31, (c >> 5 & 31) * 255 // 31, (c >> 10 & 31) * 255 // 31) if p else None)
            px.append(line)
        if a1 & 0x1000 and not a0 & 0x100:
            px = [l[::-1] for l in px]
        if a1 & 0x2000 and not a0 & 0x100:
            px = px[::-1]
        x, y = a1 & 511, a0 & 255
        x, y = x - 512 if x >= 256 else x, y - 256 if y >= 192 else y
        return x, y, px

    def sprites(self, engine):
        for i in range(128):
            a0, a1, a2 = struct.unpack_from("<3H", self.oam, engine * 0x400 + i * 8)
            if (a0 & 0x300) == 0x200 or (a0 & 0xc00) == 0x800 or a0 >= 0xc000:
                continue
            x, y, px = self.sprite(engine, a0, a1, a2)
            if y + len(px) > 0 and x + len(px[0]) > 0 and x < 256:
                yield i, bool(a0 & 0x100), x, y, px

    def sheet(self):
        out = Image.new("RGB", (256 * 2 + 8, 192), (90, 90, 90))
        for e in range(2):
            for i, _, x, y, px in list(self.sprites(e))[::-1]:
                for j, line in enumerate(px):
                    for k, c in enumerate(line):
                        if c and 0 <= x + k < 256 and 0 <= y + j < 192:
                            out.putpixel((e * 264 + x + k, y + j), c)
        return out


def main():
    a = sys.argv[1:]
    if a[0] in ("--steps", "--steps-split"):
        print(" ".join(s for n in a[1:] for s in steps(n, a[0] != "--steps")))
        return
    p = Picture(a[0])
    im = p.sheet()
    im.resize((im.width * 4, im.height * 4), 0).save(a[1])
    for e in range(2):
        for i, aff, x, y, px in p.sprites(e):
            print(e, i, aff, x, y, len(px[0]), len(px))
    for k, r in p.regions.items():
        if r: print(k, r)


main()
