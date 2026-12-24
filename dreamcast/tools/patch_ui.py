#!/usr/bin/env python3
"""Make the game's button names and button pictures right for a Dreamcast pad.

Reads the user's extracted files (extract/eur/files) and writes the changed ones to the disc tree
(build/dc/disc/data) under the same names. Nothing of the original is stored here: ui_text.json
holds only new texts and hashes of the texts they replace, and the pictures are recoloured from the
user's files or drawn by the code below.

    patch_ui.py [--src DIR] [--out DIR] [--png DIR]     --png also writes the new pictures as PNG

The buttons are swapped by position: DS A -> B, B -> A, X -> Y, Y -> X. The game refers to a button
picture by its DS meaning, so each picture is redrawn in place.

UI package (X.dat, LZ10): blocks of tag, size with header, data size, magic; offsets inside a block
count from its data. X.rel lists the words of the .dat that hold offsets. For texts these are the
table entries, whose number stays, so a .rel never changes.
"""
import argparse
import hashlib
import json
import math
import re
import struct
import sys
import unicodedata
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ASSETS = "Resource/SumoToolResources/Assets/"
TEXTURES = "Resource/SumoToolResources/texture/"
PACKAGE_DIR = {"HUD": "FrontEnd/HUD2/"}
LANGS = ["EN", "US", "FR", "GE", "IT", "SP"]


class Error(Exception):
    pass


# ---------------------------------------------------------------- LZ10

def lz_unpack(b):
    if b[0] != 0x10:
        raise Error("not LZ10 data")
    n = int.from_bytes(b[1:4], "little")
    o = bytearray()
    i = 4
    while len(o) < n:
        flags = b[i]
        i += 1
        for k in range(7, -1, -1):
            if len(o) >= n:
                break
            if flags >> k & 1:
                v = b[i] << 8 | b[i + 1]
                i += 2
                ln, d = (v >> 12) + 3, (v & 0xFFF) + 1
                if d >= ln:
                    o += o[-d:len(o) - d + ln]
                else:
                    for _ in range(ln):
                        o.append(o[-d])
            else:
                o.append(b[i])
                i += 1
    return bytes(o[:n])


def lz_pack(b):
    out = bytearray(b"\x10" + len(b).to_bytes(3, "little"))
    n = len(b)
    chain = {}
    i = 0
    while i < n:
        at = len(out)
        out.append(0)
        flags = 0
        for k in range(7, -1, -1):
            if i >= n:
                break
            best, dist = 0, 0
            cand = chain.get(b[i:i + 3])
            if cand and i + 3 <= n:
                lim = min(18, n - i)
                for p in reversed(cand[-24:]):
                    d = i - p
                    if d > 4096:
                        break
                    if d < 2 or (best and b[p + best:p + best + 1] != b[i + best:i + best + 1]):
                        continue
                    m = 3
                    while m < lim and b[p + m] == b[i + m]:
                        m += 1
                    if m > best:
                        best, dist = m, d
                        if m == lim:
                            break
            step = best or 1
            if best:
                flags |= 1 << k
                out += ((best - 3) << 12 | (dist - 1)).to_bytes(2, "big")
            else:
                out.append(b[i])
            for j in range(i, i + step):
                chain.setdefault(b[j:j + 3], []).append(j)
            i += step
        out[at] = flags
    while len(out) & 3:
        out.append(0)
    return bytes(out)


# ---------------------------------------------------------------- UI packages

def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


class Package:
    """A decompressed UI package; blocks are changed in place."""

    def __init__(self, path):
        self.raw = lz_unpack(path.read_bytes())
        self.blocks = []
        p = 0
        while p + 16 <= len(self.raw) and self.raw[p:p + 4] != b"\0\0\0\0":
            tag, size, used, magic = struct.unpack_from("<4sIII", self.raw, p)
            if magic != 0x44332211:
                raise Error("%s: bad block at %#x" % (path.name, p))
            self.blocks.append([tag.decode(), bytearray(self.raw[p + 16:p + 16 + used])])
            p += size

    def block(self, tag):
        return next((d for t, d in self.blocks if t == tag), None)

    def build(self):
        o = bytearray()
        for tag, d in self.blocks:
            size = (len(d) + 16 + 63) & ~63
            o += struct.pack("<4sIII", tag.encode(), size, len(d), 0x44332211) + d
            o += bytes(size - 16 - len(d))
        return bytes(o + bytes(-len(o) & 511))

    # texts
    def strings(self):
        d = self.block("TEXT")
        if d is None:
            return {}
        r = {}
        for i in range(u32(d, 8)):
            key, o = struct.unpack_from("<II", d, 12 + 8 * i)
            r[key] = d[o:d.index(0, o)].decode("utf-8")
        return r

    def set_strings(self, new):
        """Rebuild the text table with some texts replaced; keys and string order stay."""
        d = self.block("TEXT")
        n = u32(d, 8)
        ent = [struct.unpack_from("<II", d, 12 + 8 * i) for i in range(n)]
        text = self.strings()
        text.update(new)
        first = min(o for _, o in ent)
        out = bytearray(d[:first])
        pos = {}
        for key, _ in sorted(ent, key=lambda e: e[1]):
            pos[key] = len(out)
            out += text[key].encode("utf-8") + b"\0"
        for i, (key, _) in enumerate(ent):
            struct.pack_into("<I", out, 16 + 8 * i, pos[key])
        d[:] = out

    # fonts: {font key: {char code: advance}}
    def fonts(self):
        d = self.block("FONT")
        r = {}
        for i in range(u32(d, 8) if d else 0):
            key, glyphs, kerns, go, ko = struct.unpack_from("<IHHII", d, 12 + 32 * i)
            f = {}
            for j in range(glyphs):
                g = struct.unpack_from("<IHHHHHhhhhH", d, go + 24 * j)
                f[g[1]] = g[7]
            f["kern"] = {u32(d, ko + 8 * j): struct.unpack_from("<i", d, ko + 8 * j + 4)[0]
                         for j in range(kerns)}
            f["height"] = u32(d, 12 + 32 * i + 20)
            r[key] = f
        return r

    def boxes(self):
        """(font, width, height) of the text objects that the game wraps to a scissor box"""
        d, k = self.block("OBJS"), self.block("KFRM")
        size = {}
        for i in range(u32(k, 0)):
            key, first = struct.unpack_from("<II", k, 4 + 20 * i)
            size[key] = struct.unpack_from("<ii", k, first + 20)
        r = set()
        for i in range(u32(d, 8)):
            kind, par = struct.unpack_from("<4sI", d, 16 + 16 * i)
            if kind == b"TEXT" and d[par + 0x2A]:
                w, h = size[u32(d, par + 16)]
                r.add((u32(d, par), w * 256 >> 12, h * 192 >> 12))
        return sorted(r)

    # textures
    def textures(self):
        d = self.block("PTEX")
        r = {}
        for i in range(u32(d, 8) if d else 0):
            v = struct.unpack_from("<IBBBBHHIIIIIII", d, 12 + 48 * i)
            r[v[0]] = dict(fmt=v[1], w=v[5], h=v[6], tw=8 << v[3], th=8 << v[4],
                           pal=v[7], npal=v[8] // 2, tex=v[11])
        return r

    def pixels(self, key):
        """Rows of BGR555 colours, None where transparent."""
        t = self.textures()[key]
        d = self.block("PTEX")
        pal = struct.unpack_from("<%dH" % t["npal"], d, t["pal"])
        bits = {2: 2, 3: 4, 4: 8}[t["fmt"]]
        rows = []
        for y in range(t["h"]):
            row = []
            for x in range(t["w"]):
                i = (y * t["tw"] + x) * bits
                v = d[t["tex"] + (i >> 3)] >> (i & 7) & ((1 << bits) - 1)
                row.append(pal[v] if v else None)
            rows.append(row)
        return rows

    def set_pixels(self, key, rows):
        """Write a picture into its old place: same size, same format, no more colours than before."""
        t = self.textures()[key]
        d = self.block("PTEX")
        bits = {2: 2, 3: 4, 4: 8}[t["fmt"]]
        if len(rows) != t["h"] or any(len(r) != t["w"] for r in rows):
            raise Error("picture %08x: wrong size" % key)
        room = min(t["npal"], 1 << bits) - 1
        table = reduce_colours(rows, room)
        pal = sorted(set(table.values()))
        for i, c in enumerate(pal):
            struct.pack_into("<H", d, t["pal"] + 2 + 2 * i, c)
        for i in range(len(pal) + 1, t["npal"]):
            struct.pack_into("<H", d, t["pal"] + 2 * i, 0)
        mask = (1 << bits) - 1
        for y in range(t["th"]):
            for x in range(t["tw"]):
                c = rows[y][x] if y < t["h"] and x < t["w"] else None
                v = 0 if c is None else pal.index(table[c]) + 1
                i = (y * t["tw"] + x) * bits
                o = t["tex"] + (i >> 3)
                d[o] = d[o] & ~(mask << (i & 7)) & 255 | v << (i & 7)

    def replace_glyph(self, font, unused, char, like, shape, texts):
        """Give a font a letter it lacks, with the metrics of the letter `like`. The cell of the
        "missing letter" box takes the new picture; that box points to the cell of the unused glyph."""
        d = self.block("FONT")
        head = next(o for o in range(12, 12 + 32 * u32(d, 8), 32) if u32(d, o) == font)
        n, _, o = struct.unpack_from("<HHI", d, head + 4)

        def code(g):
            return struct.unpack_from("<H", g, 4)[0]
        glyphs = {code(g): g for g in (bytearray(d[o + 24 * j:o + 24 * j + 24]) for j in range(n))}
        if ord(char) in glyphs or any(unused in s for s in texts):
            raise Error("font %08x: cannot replace %s by %s" % (font, unused, char))
        box, old, new = glyphs[0xFFFF], glyphs.pop(ord(unused)), bytearray(glyphs[ord(like)])
        tex, _, u, v, w, h = struct.unpack_from("<IHHHHH", box)
        rows = self.pixels(tex)
        for y in range(h):
            for x in range(w):
                rows[v + y][u + x] = shape(x, y)
        self.set_pixels(tex, rows)
        new[:4], new[6:10] = box[:4], box[6:10]
        struct.pack_into("<H", new, 4, ord(char))
        box[:4], box[6:] = old[:4], old[6:]
        glyphs[ord(char)] = new
        d[o:o + 24 * n] = b"".join(glyphs[c] for c in sorted(glyphs))

    # scene objects
    def object(self, key):
        """Offset of the parameters of an object in OBJS."""
        d = self.block("OBJS")
        for i in range(u32(d, 8)):
            if u32(d, 12 + 16 * i) == key:
                return d, u32(d, 12 + 16 * i + 8)
        raise Error("no object %08x" % key)

    def set_text_key(self, key, old, new):
        """A text object shows another text of the table."""
        d, o = self.object(key)
        if u32(d, o + 4) != old:
            raise Error("object %08x shows an unexpected text" % key)
        struct.pack_into("<I", d, o + 4, new)

    def drop_last(self, group, child):
        """The last member of a group is not created any more."""
        d, o = self.object(group)
        n, first = u32(d, o + 28), u32(d, o + 32)
        if u32(d, first + 4 * (n - 1)) != child:
            raise Error("group %08x ends with an unexpected object" % group)
        struct.pack_into("<I", d, o + 28, n - 1)

    def object_track(self, key):
        """Offset in KFRM of the animation track of an object; it must have no other user."""
        d = self.block("OBJS")
        tracks = {}
        for i in range(u32(d, 8)):
            k, kind, par = struct.unpack_from("<4s4sI", d, 12 + 16 * i)
            tracks[u32(k, 0)] = u32(d, par + (8 if kind in (b"TXTR", b"TEXT") else 0))
        if list(tracks.values()).count(tracks[key]) != 1:
            raise Error("track of object %08x is shared" % key)
        k = self.block("KFRM")
        for i in range(u32(k, 0)):
            if u32(k, 4 + 20 * i) == tracks[key]:
                return 4 + 20 * i
        raise Error("no track for object %08x" % key)

    def keyframes(self, key):
        k = self.block("KFRM")
        o = self.object_track(key)
        first, count, kind = struct.unpack_from("<IHH", k, o + 4)
        if kind not in (0, 2):
            raise Error("track of object %08x has kind %d" % (key, kind))
        return k, [first + (0x28 if kind == 0 else 0x38) * i for i in range(count)]

    def hide(self, key):
        k, frames = self.keyframes(key)
        for f in frames:
            struct.pack_into("<H", k, f + 0x1E, 0)

    def move(self, key, x):
        k, frames = self.keyframes(key)
        for f in frames:
            struct.pack_into("<i", k, f + 12, x * 4096 // 256)


# ---------------------------------------------------------------- pictures

def rgb(c):
    return tuple(((c >> s & 31) * 255 + 15) // 31 for s in (0, 5, 10))


def c555(c):
    r, g, b = (min(31, max(0, int(v * 31 / 255 + 0.5))) for v in c)
    return r | g << 5 | b << 10


def mix(a, b, t):
    return tuple(x + (y - x) * t for x, y in zip(a, b))


def reduce_colours(rows, room):
    """{colour: colour used}; joins the nearest pairs until the palette is small enough."""
    count = {}
    for row in rows:
        for c in row:
            if c is not None:
                count[c] = count.get(c, 0) + 1
    group = {c: [c] for c in count}
    while len(group) > room:
        keys = [(a, count[a]) + rgb(a) for a in sorted(group)]
        best = None
        for i, (a, na, ar, ag, ab) in enumerate(keys):
            for b, nb, br, bg, bb in keys[i + 1:]:
                e = ((ar - br) ** 2 + (ag - bg) ** 2 + (ab - bb) ** 2) * (na if na < nb else nb)
                if best is None or e < best[0]:
                    best = (e, a, b)
        _, a, b = best
        if count[a] < count[b]:
            a, b = b, a
        group[a] += group.pop(b)
        count[a] += count.pop(b)
    return {c: k for k, g in group.items() for c in g}


RED, BLUE = (228, 36, 40), (28, 92, 232)
YELLOW, GREEN = (250, 200, 0), (16, 164, 64)
WHITE, DARK = (255, 255, 255), (66, 66, 66)
#  picture (by DS meaning) -> (picture that shows the new letter, colour, colour of the letter)
ICON_A, ICON_B, ICON_X, ICON_Y = 0xCA47E007, 0xDC01967F, 0x1D793470, 0x3C73C905
ICONS = {
    ICON_A: (ICON_B, BLUE, WHITE),
    ICON_B: (ICON_A, RED, WHITE),
    ICON_X: (ICON_Y, GREEN, WHITE),
    ICON_Y: (ICON_X, YELLOW, DARK),
}
LETTER = 0x318C       # colour of the letters in the original icons


def tint(c, colour, letter):
    """Give a grey of the original button the colour of the Dreamcast button."""
    if c is None:
        return None
    r, g, b = c & 31, c >> 5 & 31, c >> 10 & 31
    if max(r, g, b) - min(r, g, b) > 4 or g < 10:
        return c                            # blue shadow, black outline
    if c == LETTER and letter:
        return c555(letter)
    t = (g - 14) / 17                       # 0 = darkest edge, 1 = highlight
    return c555(mix(tuple(v * 0.5 for v in colour), mix(colour, WHITE, 0.22), min(1, max(0, t))))


# "A" in the slanted style of the two HUD pictures of a button going down, over the old "B"
HUD_BUTTONS = {0x917EF773: (7, 2), 0x9064483B: (7, 3)}
HUD_LETTER = 0x4E73
HUD_A = [".#####.",
         "##...##",
         "#######",
         "##...##",
         "##...##"]


def hud_button(rows, x0, y0):
    face = rows[y0 + 1][x0 - 1]
    rows = [[face if c == HUD_LETTER else c for c in r] for r in rows]
    rows = [[tint(c, RED, None) for c in r] for r in rows]
    for y, line in enumerate(HUD_A):
        for x, ch in enumerate(line):
            if ch == "#":
                rows[y0 + y][x0 + x] = c555(WHITE)
    return rows


# The two pictures of the shoulder button of the all-star move: light grey letter on a white key, whose
# upper right corner is square as on the side of a DS. The trigger of the pad gets the left corner on both
# sides, and a dark letter in the middle, one pixel further right.
SHOULDER = (0x060B10BA, 0x81E93858)


def trigger(rows):
    out = []
    for r in rows:
        face = [next(d for d in reversed(r[:x]) if d != HUD_LETTER) if c == HUD_LETTER else c for x, c in enumerate(r)]
        half = face[:len(r) // 2 + 1]
        line = half + half[-2::-1]
        for x, c in enumerate(r):
            if c == HUD_LETTER:
                line[x + 1] = c555(DARK)
        out.append(line)
    return out

# The rows of the pause menu, 24 lines high below two empty ones: left end, middle, right end, plain and
# chosen. Their white frame has no upper edge; it becomes the mirrored lower one.
PAUSE_ROWS = (0x5039E45C, 0x35B539D8, 0x713B7B69, 0x3ACF7641, 0x3570713B, 0xF3A66C71)


def close_frame(rows):
    if any(c is not None for r in rows[:2] for c in r) or any(c != 0x7FFF for c in rows[24]):
        raise Error("row of the pause menu: unexpected picture")
    return rows[:2] + [rows[25], rows[24]] + rows[4:]


# Icon beside menu entries that used the console's radio: it showed the console, now a pad.
PAD_ICON = ["................",
            "................",
            "...++......++...",
            "..############..",
            ".######++######.",
            "##.####++###.###",
            "#...###++##.#.##",
            "##.####++###.###",
            "################",
            "################",
            "#######..#######",
            ".######++######.",
            ".####......####.",
            "..##........##..",
            "................",
            "................"]
PAD_ICONS = (0x5F28FA6E, 0xC872848F)


# The letter X in the style of the tutorial font: white, one pixel of black around it
TUTORIAL_FONT = 0xE27FF15C
SMALL_X = ["#...#", "#...#", "#...#", ".###.", "#...#", "#...#", "#...#"]


def small_x(x, y):
    def on(a, b):
        return 0 <= b < 7 and 0 <= a < 5 and SMALL_X[b][a] == "#"
    if on(x - 2, y - 2):
        return 0x7FFF
    return 0 if any(on(x - 2 + a, y - 2 + b) for a in (-1, 0, 1) for b in (-1, 0, 1)) else None


def pad_icon():
    c = {".": 0x0000, "#": 0x7FFF, "+": 0x318C}
    return [[c[ch] for ch in line] for line in PAD_ICON]


FONT5 = {"A": "010101111101101", "B": "110101110101110", "X": "101101010101101", "Y": "101101010010010"}


def draw_pad(w, h):
    """A Dreamcast pad, drawn so that each part lies where the callout lines of the screen end."""
    def circle(px, py, r):
        return lambda x, y: math.hypot(x - px, y - py) - r

    def box(x0, y0, x1, y1, r):
        cx, cy, hx, hy = (x0 + x1) / 2, (y0 + y1) / 2, (x1 - x0) / 2 - r, (y1 - y0) / 2 - r

        def f(x, y):
            dx, dy = abs(x - cx) - hx, abs(y - cy) - hy
            return math.hypot(max(dx, 0), max(dy, 0)) + min(max(dx, dy), 0) - r
        return f

    def capsule(ax, ay, bx, by, ra, rb):
        def f(x, y):
            t = ((x - ax) * (bx - ax) + (y - ay) * (by - ay)) / ((bx - ax) ** 2 + (by - ay) ** 2)
            t = min(1, max(0, t))
            return math.hypot(x - ax - t * (bx - ax), y - ay - t * (by - ay)) - ra - t * (rb - ra)
        return f

    def join(k, *fs):
        def f(x, y):
            d = fs[0](x, y)
            for g in fs[1:]:
                e = g(x, y)
                t = max(k - abs(d - e), 0) / k
                d = min(d, e) - t * t * k / 4
            return d
        return f

    def triangle(cx, cy, r):
        def f(x, y):
            x, y = abs(x - cx), y - cy
            return max(x * 0.866 - y * 0.5 - r * 0.5, y - r * 0.5)
        return f

    mid = (w - 3) / 2
    body = join(10, capsule(32, 36, mid * 2 - 32, 36, 29, 29), box(40, 8, mid * 2 - 40, 76, 16),
                capsule(27, 50, 20, 80, 17, 13), capsule(mid * 2 - 27, 50, mid * 2 - 20, 80, 17, 13))
    trig = [box(0, 2, 44, 22, 7), box(mid * 2 - 44, 2, mid * 2, 22, 7)]
    img = [[None] * w for _ in range(h)]

    def paint(f, colour):
        """colour(x, y, d) for the inside of f, d = distance to its edge"""
        for y in range(h):
            for x in range(w):
                d = f(x + 0.5, y + 0.5)
                a = 0.5 - d
                if a <= 0:
                    continue
                c = colour(x, y, -d)
                old = img[y][x]
                img[y][x] = c if a >= 1 else mix(old, c, a) if old else c if a >= 0.5 else None

    def flat(c):
        return lambda x, y, d: c

    def edged(edge, top, bottom, y0, y1):
        def f(x, y, d):
            c = mix(top, bottom, min(1, max(0, (y - y0) / (y1 - y0))))
            return mix(edge, c, min(1, d / 1.6))
        return f

    for f in trig + [body]:                 # shadow as in the original picture
        paint(lambda x, y, f=f: f(x - 2, y - 2), flat((0, 0, 0)))
    for f in trig:
        paint(f, edged((92, 94, 104), (206, 208, 216), (150, 152, 162), 2, 22))

    def shell(x, y, d):
        c = mix((250, 250, 252), (222, 222, 230), y / h)
        c = mix((196, 198, 208), c, min(1, d / 7))
        return mix((140, 142, 154), c, min(1, d / 1.4))
    paint(body, shell)
    # window with the memory card
    paint(box(mid - 23, 13, mid + 23, 45, 5), edged((150, 152, 164), (176, 178, 188), (204, 206, 214), 13, 45))
    paint(box(mid - 20, 16, mid + 20, 42, 3), edged((40, 42, 50), (92, 94, 104), (70, 72, 82), 16, 42))
    paint(box(mid - 14, 20, mid + 14, 38, 2), edged((60, 72, 62), (172, 190, 166), (146, 164, 142), 20, 38))
    # stick and D-pad
    paint(circle(30, 21, 10.5), edged((120, 122, 134), (188, 190, 200), (214, 216, 224), 10, 32))
    paint(circle(30, 21, 7.5), edged((104, 106, 118), (246, 246, 250), (186, 188, 198), 14, 28))
    paint(circle(30, 21, 3), edged((168, 170, 182), (206, 208, 216), (232, 232, 238), 18, 24))
    paint(circle(20, 46, 13.5), edged((176, 178, 190), (206, 208, 216), (228, 228, 236), 32, 60))
    cross = [box(16.5, 35.5, 23.5, 56.5, 1.5), box(9.5, 42.5, 30.5, 49.5, 1.5)]
    paint(lambda x, y: min(f(x, y) for f in cross), edged((84, 86, 98), (246, 246, 250), (200, 202, 212), 35, 57))
    # buttons: top Y, right B, bottom A, left X
    for name, bx, by, col in (("Y", 145, 33, GREEN), ("B", 155, 43, BLUE), ("A", 145, 53, RED), ("X", 135, 43, YELLOW)):
        paint(circle(bx + 0.5, by + 0.5, 6), edged(mix(col, (0, 0, 0), 0.45), mix(col, WHITE, 0.3), col, by - 6, by + 5))
        ink = DARK if name == "X" else WHITE
        for i, bit in enumerate(FONT5[name]):
            if bit == "1":
                img[by - 2 + i // 3][bx - 1 + i % 3] = ink
    # Start
    paint(triangle(mid + 3, 69, 11), edged((104, 106, 118), (232, 232, 238), (186, 188, 198), 58, 75))
    return [[None if c is None else c555(c) for c in row] for row in img]


def patch_options(pkg):
    """The entry for the network settings goes: the credits take its place (see patch_scripts.py)."""
    pkg.set_text_key(0xC44C1E2F, 0x360265F5, 0xE90EC3A4)
    pkg.drop_last(0x045272FD, 0x3030DEBD)
    pkg.drop_last(0xBB345092, 0xE4DE6B42)


def patch_controls(pkg):
    """The controls screen: the picture of the console becomes a pad."""
    left, right = 0x48447769, 0x5FF1A66A
    t = pkg.textures()
    wl, wr, h = t[left]["w"], t[right]["w"], t[left]["h"]
    pad = draw_pad(wl + wr, h)
    pkg.set_pixels(left, [r[:wl] for r in pad])
    pkg.set_pixels(right, [r[wl:] for r in pad])
    # "Item" by touch, line and dot on both screens (the text is emptied by ui_text.json)
    pkg.hide(0xDCEB96E2)
    pkg.hide(0xDF1F0101)
    # Start sits at the end of its vertical line: no corner, no horizontal part
    pkg.move(0xEDB38FA7, 125)
    pkg.hide(0x0A21999C)
    pkg.hide(0x54F50EC0)
    return left, right


# ---------------------------------------------------------------- checks

BUTTON_WORDS = [  # each finds one button name as group 1
    r"\b([ABXYLR])[ \u00a0]BUTTON", r"\bBOUTON[ \u00a0]([ABXYLR])\b", r"\b([ABXYLR])-(?:KNOPF|TASTE)\b",
    r"\bPULSANTE[ \u00a0]([ABXYLR])\b", r"\bBOTÓN[ \u00a0]([ABXYLR])\b"]
SWAP = {"A": "B", "B": "A", "X": "Y", "Y": "X", "L": "L", "R": "R"}
HARDWARE = re.compile(
    r"NINTENDO|\bWFC\b|\bC[WF]{2}\b|WI-?FI|WIRELESS|SANS FIL|DRAHTLOS|INAL[ÁA]MBRIC|\bDSI?\b|GAME CARD|"
    r"-CARD\b|MULTI-CARTES|KARTEN?-SPIEL|\bSCHEDA\b|\bSCHEDE\b|TARJETA|TOUCH ?SCREEN|TACTILE|T[ÁA]CTIL|STYLUS|"
    r"STYLET|PENNINO|TOUCHPEN|CONTROL PAD|MANETTE \+|PULSANTIERA|PANEL DE CONTROL|ACCESS POINT|POINT D'ACC|"
    r"PUNTO DE ACC", re.I)
HARDWARE_KEPT = {0xB98A74CF, 0xE4FFE8A4}    # "Licensed by Nintendo": legal notice
KEPT_PACKAGES = {"Credits"}


def button_names(s):
    found = []
    for w in BUTTON_WORDS:
        found += [(m.start(1), m.group(1)) for m in re.finditer(w, s)]
    return [n for _, n in sorted(found)]


def glyph(font, ch):
    """The game's own fallback: the letter without its accent, then a star."""
    c = 0x20 if ch == "\u00a0" else ord(ch)
    if c in font:
        return c
    base = unicodedata.normalize("NFD", ch)[0]
    return ord(base) if ord(base) in font else None


def width(font, s):
    w, last = 0, None
    for ch in s:
        c = glyph(font, ch)
        if last is not None:
            w += font["kern"].get(ord(ch) << 16 | last, 0)
        w += font[c] if c is not None else 0
        last = ord(ch)
    return w


def wrap(font, s, room):
    """Number of lines after the game's word wrap."""
    n = 0
    for line in s.split("\n"):
        n += 1
        cur = ""
        for word in line.split(" "):
            t = cur + " " + word if cur else word
            if cur and width(font, t) + 4 >= room:
                n += 1
                t = word
            cur = t
    return n


def shows(font, s):
    s = s.replace("+", "")          # taken out of the tutorial font
    return all(ch == "\n" or glyph(font, ch) is not None for ch in s)


def check_text(where, old, new, fonts, longest, boxes):
    """Every glyph exists and the text fits: wrapped texts need no more lines than the box or the
    longest original has, others are no wider than the widest original shown in the same place."""
    bad = []
    used = {k: f for k, f in fonts.items() if shows(f, old)}
    if not used:
        bad.append("%s: no font shows the original text" % where)
    for k, f in used.items():
        miss = sorted({ch for ch in new if ch != "\n" and glyph(f, ch) is None})
        if miss:
            bad.append("%s: no glyph for %s" % (where, " ".join(miss)))
            continue
        old_fit = [s for s in longest if shows(f, s)]
        if boxes:
            for font, w, h in boxes:
                need = wrap(f, new, w)
                room = max([h // f["height"]] + [wrap(f, s, w) for s in old_fit])
                if font == k and need > room:
                    bad.append("%s: %d lines, room for %d" % (where, need, room))
            continue
        room = max(max(width(f, l) for l in s.split("\n")) for s in old_fit)
        need = max(width(f, l) for l in new.split("\n"))
        if need > room:
            bad.append("%s: %d pixels wide, the originals need at most %d" % (where, need, room))
    return bad


def check_rel(pkg, rel, name):
    """Each word that the .rel lists must exist in the package and hold an offset inside its block."""
    p = i = 0
    while p + 16 <= len(rel) and rel[p:p + 4] != b"\0\0\0\0":
        size, used = struct.unpack_from("<II", rel, p + 4)
        i += 1
        d = pkg.block(rel[p + 16:p + 20].decode())
        for o in range(p + 20, p + 16 + used, 8):
            kind, at = struct.unpack_from("<II", rel, o)
            if d is None or at + 4 > len(d) or kind and u32(d, at) > len(d) + 63:  # empty lists may start in the padding
                raise Error("%s: relocation %#x points outside" % (name, at))
        p += size
    if not i:
        raise Error("%s: empty relocation file" % name)


def png(path, rows):
    raw = b"".join(b"\0" + b"".join(bytes((0, 0, 0, 0)) if c is None else bytes(rgb(c)) + b"\xff" for c in r)
                   for r in rows)

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", len(rows[0]), len(rows), 8, 6, 0, 0, 0))
                     + chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))


# ---------------------------------------------------------------- main

def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--src", type=Path, default=ROOT / "extract/eur/files")
    ap.add_argument("--out", type=Path, default=ROOT / "build/dc/disc/data")
    ap.add_argument("--png", type=Path)
    a = ap.parse_args()
    table = json.loads((Path(__file__).parent / "ui_text.json").read_text("utf-8"))["texts"]
    errors, written = [], []

    # all UI packages: Assets plus the race HUD
    paths = {p.stem: p for p in sorted((a.src / ASSETS).glob("*.dat"))}
    paths.update({p.stem: p for p in sorted((a.src / PACKAGE_DIR["HUD"]).glob("HUD*.dat")) if p.stem != "HUD_JP"})
    packs = {n: Package(p) for n, p in paths.items()}
    before = {n: p.strings() for n, p in packs.items()}
    fonts = {n: p.fonts() for n, p in packs.items()}

    # the font of the tutorial has no X; "+" was only in the texts that named the Control Pad
    tut = packs["TutorialHud"]
    new = {int(t["key"], 16): t["new"] for t in table if "TutorialHud" in t["packages"]}
    texts = [new.get(k, {}).get(lang, s) for lang in LANGS for k, s in before["TutorialHud_" + lang].items()]
    tut.replace_glyph(TUTORIAL_FONT, "+", "X", "Y", small_x, texts)
    fonts["TutorialHud"] = tut.fonts()

    # texts
    ntext = 0
    new_texts = {}
    for t in table:
        key = int(t["key"], 16)
        for base in t["packages"]:
            olds = [before["%s_%s" % (base, lang)][k] for lang in t["new"]
                    for k in [key] + [int(k, 16) for k in t.get("slot", [])] if k in before["%s_%s" % (base, lang)]]
            for lang, new in t["new"].items():
                n = "%s_%s" % (base, lang)
                old = before[n][key]
                if hashlib.sha1(old.encode("utf-8")).hexdigest()[:12] not in t["old"][lang]:
                    errors.append("%s %08x: the original text is not the expected one" % (n, key))
                    continue
                new_texts.setdefault(n, {})[key] = new
                ntext += 1
                own = {**fonts["GlobalBG"], **fonts.get(t.get("box"), {})} if base == "Common_text" else {
                    **fonts.get(base, {}), **fonts[n]}
                if new:
                    errors += check_text("%s %08x" % (n, key), old, new, own, olds,
                                         packs[t["box"]].boxes() if "box" in t else [])
    for n, texts in new_texts.items():
        packs[n].set_strings(texts)

    # pictures
    shapes = {k: packs["GlobalBG"].pixels(k) for k in ICONS}
    pics = []
    for n, p in packs.items():
        have = p.textures()
        for k, (source, colour, letter) in ICONS.items():
            if k in have:
                p.set_pixels(k, [[tint(c, colour, letter) for c in r] for r in shapes[source]])
                pics.append((n, k))
        for k, (x, y) in HUD_BUTTONS.items():
            if k in have:
                p.set_pixels(k, hud_button(p.pixels(k), x, y))
                pics.append((n, k))
        for k in PAD_ICONS:
            if k in have:
                p.set_pixels(k, pad_icon())
                pics.append((n, k))
        for k in SHOULDER:
            if k in have:
                p.set_pixels(k, trigger(p.pixels(k)))
                pics.append((n, k))
        for k in PAUSE_ROWS:
            if k in have:
                p.set_pixels(k, close_frame(p.pixels(k)))
                pics.append((n, k))
        if n == "OptionsMenu":
            patch_options(p)
        if n == "Options_Controls":
            pics += [(n, k) for k in patch_controls(p)]

    # every text of every language, changed or not
    for n, p in packs.items():
        if n.rsplit("_", 1)[0] in KEPT_PACKAGES:
            continue
        for key, s in p.strings().items():
            want = [SWAP[b] for b in button_names(before[n][key])]
            if button_names(s) != want:
                errors.append("%s %08x: names button %s, must be %s" % (n, key, button_names(s), want))
            if HARDWARE.search(s) and key not in HARDWARE_KEPT:
                errors.append("%s %08x: still names the old hardware" % (n, key))
    if errors:
        for e in errors:
            print("patch_ui: " + e, file=sys.stderr)
        return 1

    # write, read back
    for n, p in packs.items():
        data = p.build()
        if data == p.raw:
            continue
        rel = paths[n].relative_to(a.src)
        dst = a.out / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_bytes(lz_pack(data))
        q = Package(dst)
        if q.raw != data or q.strings() != p.strings():
            raise Error("%s: reads back differently" % rel)
        check_rel(q, paths[n].with_suffix(".rel").read_bytes(), rel)
        written.append((rel, paths[n].stat().st_size, dst.stat().st_size))
    # menu picture of the network mode (radio mast and globe) -> the one of the group mode (two cars)
    for ext in (".ntft", ".ntfp"):
        rel = Path(TEXTURES + "Topboximg_mainmenu_nintendowfc" + ext)
        data = (a.src / TEXTURES / ("Topboximg_mainmenu_group" + ext)).read_bytes()
        (a.out / rel).parent.mkdir(parents=True, exist_ok=True)
        (a.out / rel).write_bytes(data)
        written.append((rel, (a.src / rel).stat().st_size, len(data)))
    if a.png:
        a.png.mkdir(parents=True, exist_ok=True)
        for n, k in pics:
            png(a.png / ("%s_%08x.png" % (n, k)), packs[n].pixels(k))

    for rel, old, new in written:
        print("%-72s %6d -> %6d" % (rel, old, new))
    print("%d texts (%d keys) and %d pictures changed, %d files written to %s"
          % (ntext, len({t["key"] for t in table}), len(pics) + 1, len(written), a.out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
