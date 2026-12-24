#!/usr/bin/env python3
"""Checks how the 2D part of the race HUD is put together, from memory of the running game.

  ui_check_hud.py --steps NAME ...    prints the steps of play.py that save the state of a picture as NAME.*.bin
  ui_check_hud.py --steps-split NAME  the same with the sprite tables of two views (also reads one view)
  ui_check_hud.py [-v] DIR [NAME ...] checks the saved pictures of a folder; -v also lists what is in order
  ui_check_hud.py --screen DIR/NAME OUT.png   both former screens at their own size

It decodes all sprites, puts them through the regions of gfx2d_layout.c as gfx2d.c does, and reports
  cut      opaque pixels of a sprite that no region shows, when another part of it is shown. Pieces of the frame of
           the panels are exempt, they are cut on purpose, and so is the checker behind the faces
  open     a panel without a line on one of its four sides
  overlap  two groups of elements that cover each other (item, position, panels, map with its icons)
  margin   opaque pixels outside the part of the picture that a television shows, 24 at the sides, 20 above and
           below; with two views also at the line between them
  stray    in the photograph NAME.png, a line at an edge of the picture that a black bar leaves open
The return value is the number of reports."""
import re
import struct
import sys
from pathlib import Path

from PIL import Image, ImageDraw

SIZE = (((8, 8), (16, 16), (32, 32), (64, 64)), ((16, 8), (32, 8), (32, 16), (64, 32)), ((8, 16), (8, 32), (16, 32), (32, 64)))
REGION = 40                             # bytes of a DcRegion
SHORT_LIST, LONG_LIST = 3, 19            # as in gfx2d_layout.c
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
        s = Path(f"{base}.split.bin")
        self.split = s.read_bytes() if s.exists() and s.read_bytes()[0] == 1 else None
        self.regions, at = {}, 0
        for i in range(2 * self.layers):
            self.regions[divmod(i, self.layers)] = [struct.unpack_from("<8f2I", regions, (at + k) * REGION) for k in range(count[i])]
            at += LONG_LIST if self.layers + OBJ <= i < self.layers + OBJ + 3 else SHORT_LIST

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

    def sprites(self, engine, player=-1):
        """number, turned, x, y, pixels, first word"""
        if player < 0:
            mem, at, count = self.oam, engine * 0x400, 128
        else:
            mem, at = self.split, 2 + (engine * 2 + player) * 2 * 1030      # DC_SET_HUD
            count = struct.unpack_from("<H", mem, at + 1024)[0]
        for i in range(count):
            a0, a1, a2 = struct.unpack_from("<3H", mem, at + i * 8)
            if (a0 & 0x300) == 0x200 or (a0 & 0xc00) == 0x800 or a0 >= 0xc000:
                continue
            x, y, px = self.sprite(engine, a0, a1, a2)
            if y + len(px) > 0 and x + len(px[0]) > 0 and x < 256:
                yield i, bool(a0 & 0x100), x, y, px, a0

    def sheet(self):
        out = Image.new("RGB", (256 * 2 + 8, 192), (90, 90, 90))
        for e in range(2):
            for i, _, x, y, px, _ in list(self.sprites(e))[::-1]:
                for j, line in enumerate(px):
                    for k, c in enumerate(line):
                        if c and 0 <= x + k < 256 and 0 <= y + j < 192:
                            out.putpixel((e * 264 + x + k, y + j), c)
        return out


    def regions_of(self, engine, layer):
        return self.regions.get((engine, layer), [])


KINDS = ("item and place", "panel", "text", "face", "checker", "map")
ALL, FRAME, TEXT, FACES, CHECKER, MAP = range(6)
OBJ, SPLIT_OBJ = 4, 5                       # DC_LAYER_*
RAINBOW = 0x400                             # blended sprites are effects over the whole screen


def kind_of(engine, x, y, w, h, battle):
    """dc_layout_kind"""
    cx, cy = x + w / 2, y + h / 2
    if engine == 0:
        return ALL
    if (y == 5 and h == 16) or (y == 21 and h == 8):
        return FRAME
    if cy < 28:
        return TEXT
    if battle and cx < 48:
        return FACES
    if battle and cx >= 217:
        return CHECKER
    return MAP


def check(p, verbose):
    """the reports of one picture"""
    out, views = [], [(-1, OBJ, p.oam)] if p.split is None else \
        [(i, SPLIT_OBJ + i, None) for i in range(2)]
    for player, layer, _ in views:
        top, bottom = (0, 480) if player < 0 else (player * 240, player * 240 + 240)
        area = (MARGIN_X, top + MARGIN_Y, 640 - MARGIN_X, bottom - MARGIN_Y)
        groups = {}
        where = "" if player < 0 else f" (view {player + 1})"
        for engine in range(2):
            regions = p.regions_of(engine, layer)
            battle = any(r[8] == CHECKER for r in regions)
            tops = sorted({r[5] for r in regions if r[8] == FRAME})     # panels are counted from the top
            table = any(r[8] == TEXT and r[3] == 192 for r in regions)
            for i, affine, x, y, px, a0 in p.sprites(engine, player):
                if a0 & 0xc00 == RAINBOW or affine:     # effects; turned sprites are only on the map and on the item
                    continue
                w, h = len(px[0]), len(px)
                kind = kind_of(engine, x, y, w, h, battle)
                if table and kind != FRAME:
                    kind = None if h == 8 else TEXT
                opaque = [(x + k, y + j) for j, l in enumerate(px) for k, c in enumerate(l) if c and 0 <= x + k < 256 and 0 <= y + j < 192]
                shown = set()
                for r in regions:
                    x0, y0, x1, y1, dx, dy, sx, sy, pick, whole = r
                    if pick and pick != kind:
                        continue
                    if whole:
                        part = opaque if x0 <= x + w / 2 < x1 and y0 <= y + h / 2 < y1 else []
                    else:
                        part = [(a, b) for a, b in opaque if x0 <= a < x1 and y0 <= b < y1]
                    if not part:
                        continue
                    shown.update(part)
                    box = (dx + (min(a for a, _ in part) - x0) * sx, dy + (min(b for _, b in part) - y0) * sy,
                           dx + (max(a for a, _ in part) + 1 - x0) * sx, dy + (max(b for _, b in part) + 1 - y0) * sy)
                    name = {MAP: "map", FACES: "faces"}.get(kind)
                    if engine == 0:
                        name = "item" if box[0] < 320 else "place"
                    elif name is None:
                        name = "faces" if battle else f"panel {sum((box[1] + box[3]) / 2 > t for t in tops)}"
                    g = groups.setdefault(name, [])
                    g.append((box, kind, i))
                if shown and len(shown) < len(opaque) and kind not in (FRAME, CHECKER):
                    out.append(f"cut: {len(opaque) - len(shown)} of {len(opaque)} pixels of sprite {i} ({KINDS[kind]}){where}")
        boxes = {}
        for name, g in sorted(groups.items()):
            b = boxes[name] = tuple(f(q[0][k] for q in g) for k, f in enumerate((min, min, max, max)))
            if verbose:
                print(f"  {name}{where}: {b[0]:.1f} {b[1]:.1f} to {b[2]:.1f} {b[3]:.1f}, {len(g)} pieces")
            if b[0] < area[0] - 0.6 or b[1] < area[1] - 0.6 or b[2] > area[2] + 0.6 or b[3] > area[3] + 0.6:
                out.append(f"margin: {name} at {b[0]:.1f} {b[1]:.1f} .. {b[2]:.1f} {b[3]:.1f}{where}")
            frame = [q[0] for q in g if q[1] == FRAME]
            if frame:
                f = tuple(m(q[k] for q in frame) for k, m in enumerate((min, min, max, max)))
                for side, k in (("left", 0), ("top", 1), ("right", 2), ("bottom", 3)):
                    along = 1 - k % 2                   # the pieces at this side must follow each other without a gap
                    spans = sorted((q[along], q[along + 2]) for q in frame if abs(q[k] - f[k]) < 3.1)
                    at = f[along] + 3
                    for a, b2 in spans:
                        if a <= at + 0.1:
                            at = max(at, b2)
                    if at < f[along + 2] - 3:
                        out.append(f"open: {side} side of {name}, from {at:.1f}{where}")
                for q in g:
                    if q[1] in (TEXT, FACES) and (q[0][0] < f[0] + 4 or q[0][1] < f[1] + 4 or q[0][2] > f[2] - 4 or q[0][3] > f[3] - 4):
                        out.append(f"overlap: {KINDS[q[1]]} sprite {q[2]} on the frame of {name}{where}")
        names = sorted(boxes)
        for i, a in enumerate(names):
            for b in names[i + 1:]:
                p1, p2 = boxes[a], boxes[b]
                if p1[0] < p2[2] and p2[0] < p1[2] and p1[1] < p2[3] and p2[1] < p1[3]:
                    out.append(f"overlap: {a} and {b}{where}")
    return out


def strays(path):
    """lines beside black bars: black from the third pixel on, not black before it"""
    im = Image.open(path).convert("L")
    w, h = im.size
    px, out = im.load(), []
    def dark(points):
        points = list(points)
        return sum(px[q] < 10 for q in points) > 0.97 * len(points)
    for name, line in (("top", lambda k: ((x, k) for x in range(8, w - 8))), ("bottom", lambda k: ((x, h - 1 - k) for x in range(8, w - 8))),
                       ("left", lambda k: ((k, y) for y in range(5, 18))), ("right", lambda k: ((w - 1 - k, y) for y in range(5, 18)))):
        if all(dark(line(k)) for k in range(3, 7)):
            open_lines = [k for k in range(3) if not dark(line(k))]
            if open_lines:
                out.append(f"stray: {len(open_lines)} open line(s) beside the black bar at the {name} edge")
    return out


def main():
    a = sys.argv[1:]
    if a[0] in ("--steps", "--steps-split"):
        print(" ".join(s for n in a[1:] for s in steps(n, a[0] != "--steps")))
        return
    if a[0] == "--screen":
        im = Picture(a[1]).sheet()
        im.resize((im.width * 3, im.height * 3), 0).save(a[2])
        return
    verbose = "-v" in a
    a = [x for x in a if x != "-v"]
    names = a[1:] or sorted(f.name[:-8] for f in Path(a[0]).glob("*.oam.bin"))
    total = 0
    for n in names:
        if verbose:
            print(n)
        found = check(Picture(Path(a[0]) / n), verbose)
        photo = Path(a[0]) / f"{n}.png"
        if photo.exists():
            found += strays(photo)
        total += len(found)
        for r in found:
            print(f"{n}: {r}")
    print(f"{len(names)} pictures, {total} reports")
    sys.exit(min(total, 99))


main()
