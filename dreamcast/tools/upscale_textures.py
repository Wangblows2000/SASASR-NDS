#!/usr/bin/env python3
"""Enlarge the game's own textures for the optional second disc (dreamcast/docs/TEXTURES.md).

  upscale_textures.py list                     find every texture of the user's files, write index.json and groups.txt
  upscale_textures.py run [--limit N]          enlarge what is still missing in png/ (can be stopped and continued)
  upscale_textures.py sheet OUT.png [KEY ...]  original, Lanczos and result side by side (without keys: a selection)
  upscale_textures.py match RAM.bin            compare with a dump of main memory of the running game
  upscale_textures.py report                   check the finished pictures and print the numbers

Everything is written to build/dc/hires. The files stay on this machine: no service is used, the models are
downloaded once by fetch_models() below and checked by their SHA-256.

The keys are described in dreamcast/docs/TEXTURES.md. Nothing is drawn or invented here: each picture is the
result of an enlargement of one texture of the ROM.
"""
import argparse
import hashlib
import json
import os
import struct
import sys
from collections import OrderedDict, defaultdict
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "extract/eur/files"
PATCHED = ROOT / "build/dc/disc/data"       # button pictures that patch_ui.py changed
OUT = ROOT / "build/dc/hires"
BPP = [0, 8, 2, 4, 8, 2, 8, 16]
NM = os.environ.get("KOS_CC_BASE", "/opt/toolchains/dc/sh-elf") + "/bin/sh-elf-nm"
UNUSED = ("phystest", "TestTrack")           # tracks that the game cannot reach
RACE = ("Common", "Effects", "Items", "PowerUps", "Traps")      # needed on every track


# ---------------------------------------------------------------- files

def unpack(b):
    """LZ10 and LZ11; other data is returned as it is"""
    if len(b) < 5 or b[0] not in (0x10, 0x11):
        return b
    n, i, o = int.from_bytes(b[1:4], "little"), 4, bytearray()
    try:
        while len(o) < n:
            flags = b[i]
            i += 1
            for k in range(7, -1, -1):
                if len(o) >= n:
                    break
                if not flags >> k & 1:
                    o.append(b[i])
                    i += 1
                    continue
                a = b[i] >> 4
                if b[0] == 0x10 or a > 1:
                    ln, d = a + (3 if b[0] == 0x10 else 1), (b[i] & 15) << 8 | b[i + 1]
                    i += 2
                elif a == 0:
                    ln, d = ((b[i] & 15) << 4 | b[i + 1] >> 4) + 17, (b[i + 1] & 15) << 8 | b[i + 2]
                    i += 3
                else:
                    ln = ((b[i] & 15) << 12 | b[i + 1] << 4 | b[i + 2] >> 4) + 273
                    d = (b[i + 2] & 15) << 8 | b[i + 3]
                    i += 4
                s = len(o) - d - 1
                if s < 0:
                    return b
                if d + 1 >= ln:
                    o += o[s:s + ln]
                else:
                    for j in range(ln):
                        o.append(o[s + j])
    except IndexError:
        return b
    return bytes(o)


# ---------------------------------------------------------------- textures

def fnv(data):
    h = 0xCBF29CE484222325
    for c in data:
        h = (h ^ c) * 0x100000001B3 & 0xFFFFFFFFFFFFFFFF
    return h


def rgb5(c):
    """DS colours to 8 bits per channel"""
    c = np.asarray(c, np.uint32)
    v = np.stack([c & 31, c >> 5 & 31, c >> 10 & 31], -1)
    return (v << 3 | v >> 2).astype(np.uint8)


class Tex:
    def __init__(self, kind, fmt, w, h, clear0, texels, pal, name, wrap=(0, 0)):
        self.kind, self.fmt, self.w, self.h = kind, fmt, w, h
        self.clear0 = clear0 if fmt in (2, 3, 4) else 0
        self.texels, self.name, self.wrap = bytes(texels), name, wrap
        n = self.colours()
        self.pal = np.frombuffer(bytes(pal[:n * 2]), "<u2") if n else np.zeros(0, "<u2")
        self.short = len(self.pal) < n      # the picture names colours behind the end of its palette
        head = struct.pack("<BBHHBB", kind, fmt, w, h, self.clear0, 0)
        self.key = "%016x" % fnv(head + self.texels + self.pal.tobytes())

    def index(self):
        b = np.frombuffer(self.texels[:self.w * self.h * BPP[self.fmt] // 8], np.uint8)
        bits = BPP[self.fmt]
        if bits == 8:
            i = b
        else:
            i = np.stack([b >> s & (1 << bits) - 1 for s in range(0, 8, bits)], 1).reshape(-1)
        if self.kind == 1:                  # 8x8 tiles
            i = i.reshape(self.h // 8, self.w // 8, 8, 8).swapaxes(1, 2)
        return i.reshape(self.h, self.w)

    def colours(self):
        f = self.fmt
        if f == 7:
            return 0
        if f == 5:
            info = np.frombuffer(self.texels[self.w * self.h // 4:], "<u2").astype(int)
            return int(((info & 0x3FFF) * 2 + np.array([3, 2, 4, 2])[info >> 14]).max())
        i = self.index()
        return int((i & 31 if f == 1 else i & 7 if f == 6 else i).max()) + 1

    def rgba(self):
        o = np.zeros((self.h, self.w, 4), np.uint8)
        if self.fmt == 7:
            c = np.frombuffer(self.texels, "<u2").reshape(self.h, self.w)
            o[..., :3], o[..., 3] = rgb5(c), np.where(c >> 15, 255, 0)
            return o
        pal = rgb5(self.pal)
        if self.fmt == 5:
            return self.blocks(pal, o)
        i = self.index().astype(int)
        a = np.full(i.shape, 255)
        if self.fmt == 1:
            a, i = (i >> 5) * 255 // 7, i & 31
        elif self.fmt == 6:
            a, i = (i >> 3) * 255 // 31, i & 7
        elif self.clear0:
            a = np.where(i == 0, 0, 255)
        pal = np.concatenate([pal, np.zeros((256, 3), np.uint8)])
        o[..., :3], o[..., 3] = pal[i], a
        return o

    def blocks(self, pal, o):
        t = np.frombuffer(self.texels, np.uint8)
        info = np.frombuffer(self.texels[self.w * self.h // 4:], "<u2")
        pal = np.concatenate([pal, np.zeros((4, 3), np.uint8)]).astype(int)
        for n, k in enumerate(info):
            k = int(k)
            p, mode = (k & 0x3FFF) * 2, k >> 14
            a, b = pal[p], pal[p + 1]
            c = [a, b, pal[p + 2], pal[p + 3]]
            if mode == 1:
                c[2] = (a + b) // 2
            elif mode == 3:
                c[2], c[3] = (a * 5 + b * 3) // 8, (a * 3 + b * 5) // 8
            y0, x0 = n // (self.w // 4) * 4, n % (self.w // 4) * 4
            for y in range(4):
                for x in range(4):
                    v = t[n * 4 + y] >> (x * 2) & 3
                    clear = v == 3 and mode < 2
                    o[y0 + y, x0 + x] = (0, 0, 0, 0) if clear else (*c[v], 255)
        return o


class Collection:
    def __init__(self):
        self.tex = OrderedDict()
        self.places = defaultdict(set)
        self.context = {}               # key -> picture around a part, and its place in there
        self.notes = []

    def add(self, t, place, context=None):
        if t.key not in self.tex:
            self.tex[t.key] = t
            if context is not None:
                self.context[t.key] = context
        else:                           # borders: repeated anywhere = seamless
            o = self.tex[t.key]
            o.wrap = tuple(max(a, b) for a, b in zip(o.wrap, t.wrap))
        self.places[place].add(t.key)


# ---------------------------------------------------------------- 3D models

def read_pack(b):
    """Texture pack (.sttex and the files *t of a track): names, texels and palettes"""
    if len(b) < 0x14 or struct.unpack_from("<I", b)[0] & 0xFFFFFF != 1:
        return None
    nt, np_, o = *struct.unpack_from("<II", b, 4), 0x14
    if nt + np_ > 4096:
        return None
    tex, pal, mem = {}, {}, bytearray()
    for i in range(nt + np_):
        if o + 24 > len(b):
            return None
        name = b[o:o + 16].rstrip(b"\0").decode("latin1")
        size, v = struct.unpack_from("<II", b, o + 16)
        d = b[o + 24:o + 24 + size]
        o += 24 + size
        if i < nt:
            tex.setdefault(name, (v, d))
        else:                           # the palettes follow each other in memory at steps of 16 bytes
            pal.setdefault(name, len(mem))
            mem += d + bytes(-len(d) % 16)
    return tex, {k: bytes(mem[p:]) for k, p in pal.items()}


def models(c, files):
    """Packs of a folder and the lists (.stmap, *m) that say which palette a material uses with a texture"""
    folders = defaultdict(list)
    for rel in files:
        folders[str(Path(rel).parent)].append(rel)
    for folder, rels in sorted(folders.items()):
        top = folder.split("/")[0]
        if top not in RACE + ("Tracks", "Characters"):
            continue
        place = "race" if top in RACE else folder.split("/")[1] if "/" in folder else None
        if place is None or place in UNUSED:
            continue
        packs, maps = [], []
        for rel in sorted(rels):
            n = Path(rel).name
            if n.lower().endswith(".sttex") or (top == "Tracks" and "." not in n and n.endswith("t")):
                p = read_pack(unpack(files[rel].read_bytes()))
                if p:
                    packs.append((rel, *p))
            if n.lower().endswith(".stmap") or (top == "Tracks" and "." not in n and n.endswith("m")):
                stem = rel[:-6] if "." in n else rel[:-1]
                dl = next((files[stem + e] for e in (".stdl", ".STDL", "d") if stem + e in files), None)
                maps.append((stem, unpack(files[rel].read_bytes()), unpack(dl.read_bytes()) if dl else b""))
        used = defaultdict(int)
        for stem, m, dl in maps:
            for o in range(0, len(m) - 0x2F, 0x30):
                tn = m[o:o + 16].rstrip(b"\0").decode("latin1")
                pn = m[o + 24:o + 40].rstrip(b"\0").decode("latin1")
                at = struct.unpack_from("<I", m, o + 20)[0] + 0x4BC
                if tn:
                    used[tn, pn] |= struct.unpack_from("<I", dl, at)[0] & 0x30000 if at + 4 <= len(dl) else 0
        for rel, tex, pal in packs:
            for tn, (v, d) in tex.items():
                pairs = [(pn, w) for (n, pn), w in used.items() if n == tn] or [(tn + "_pl", 0x30000)]
                for pn, repeat in pairs:
                    sources = [pal[pn]] if pn in pal else [q[2][pn] for q in packs if pn in q[2]]
                    if not sources and v >> 26 & 7 != 7:
                        c.notes.append("%s: no palette %s for %s" % (rel, pn, tn))
                    for p in sources or ([b""] if v >> 26 & 7 == 7 else []):
                        wrap = tuple((2 if v >> 18 + i & 1 else 1) if repeat >> 16 + i & 1 else 0 for i in (0, 1))
                        t = Tex(0, v >> 26 & 7, 8 << (v >> 20 & 7), 8 << (v >> 23 & 7), v >> 29 & 1, d, p,
                                "%s:%s" % (rel, tn), wrap)
                        c.add(t, place)


# effects whose format the program sets itself: name, width, height
LOOSE = [("Common/CAR_shad01", 32, 32), ("Common/shadow", 32, 32), ("Common/CPDS_BANG", 64, 64),
         ("Common/conf01", 16, 16), ("Common/lensflare", 128, 128), ("Effects/CHALKY_CLOUD_2", 64, 64),
         ("Effects/CIRCLE_1", 64, 64), ("Effects/firetrail", 16, 8), ("Effects/skidmark", 16, 8),
         ("Effects/trail", 16, 16), ("Effects/trail", 32, 8)]


def loose(c, files):
    for name, w, h in LOOSE:
        d, p = files[name + ".ntft"].read_bytes(), files[name + ".ntfp"].read_bytes()
        c.add(Tex(0, 6, w, h, 0, d, p + bytes(16), name, (1 if "trail" in name or "skid" in name else 0, 0)), "race")


# ---------------------------------------------------------------- UI packages

def ui_blocks(b):
    p = 0
    while p + 16 <= len(b) and b[p:p + 4] != b"\0\0\0\0":
        tag, size, used, magic = struct.unpack_from("<4sIII", b, p)
        if magic != 0x44332211:
            return
        yield tag, b[p + 16:p + 16 + used]
        p += size


def ui(c, files):
    shapes = defaultdict(set)
    for rel in sorted(files):
        if not rel.endswith(".dat"):
            continue
        for tag, d in ui_blocks(unpack(files[rel].read_bytes())):
            if tag != b"PTEX":
                continue
            for i in range(struct.unpack_from("<I", d, 8)[0]):
                key, fmt, clear, s, t, w, h, pal, npal, x, size, tex = \
                    struct.unpack_from("<IBBBBHHIIIII", d, 12 + 48 * i)
                place = "race" if "HUD" in rel else "menu"
                tw, th = 8 << s, 8 << t
                shapes[fmt, tw * th * BPP[fmt] // 8].add((tw, th, int(clear == 1)))
                texels = d[tex:tex + tw * th * BPP[fmt] // 8]
                if fmt == 0 or len(texels) < tw * th * BPP[fmt] // 8:
                    c.notes.append("%s: %08x has no picture" % (rel, key))
                    continue
                p = bytearray(d[pal:pal + npal])
                if clear != 1 and fmt in (1, 6):
                    p[:2] = b"\0\0"             # UiTextureList_AddBlock clears the first colour
                c.add(Tex(0, fmt, tw, th, int(clear == 1), texels, bytes(p) + bytes(512),
                          "%s:%08x" % (rel, key)), place)
    # pictures that the menus load into the place of a texture of the same shape
    for rel in sorted(files):
        if not (rel.startswith("Resource/") and rel.endswith(".ntft")):
            continue
        d, p = unpack(files[rel].read_bytes()), files[rel[:-1] + "p"].read_bytes()
        fmts = [4] if len(p) > 32 else [3, 4] if len(p) > 8 else [2, 3, 4]
        best = None
        for fmt in fmts:
            for tw, th, clear in shapes.get((fmt, len(d)), ()):
                t = Tex(0, fmt, tw, th, clear, d, p + bytes(512), rel)
                if t.short or t.colours() > max(len(p) // 2, 1):
                    continue
                a = t.rgba().astype(int)
                rough = np.abs(a[1:] - a[:-1]).mean() + np.abs(a[:, 1:] - a[:, :-1]).mean()
                if best is None or rough < best[0]:
                    best = rough, t
        if best is None:
            c.notes.append("%s: no texture of this size in the menus (%d bytes)" % (rel, len(d)))
        else:
            c.add(best[1], "menu")


# ---------------------------------------------------------------- 2D: sprites and layers of the HUD

def nitro(b):
    n, o, r = struct.unpack_from("<H", b, 14)[0], struct.unpack_from("<H", b, 12)[0], {}
    for _ in range(n):
        tag, size = struct.unpack_from("<4sI", b, o)
        r[tag] = b[o + 8:o + size]
        o += size
    return r


OBJ_SIZE = {(0, 0): (8, 8), (0, 1): (16, 16), (0, 2): (32, 32), (0, 3): (64, 64),
            (1, 0): (16, 8), (1, 1): (32, 8), (1, 2): (32, 16), (1, 3): (64, 32),
            (2, 0): (8, 16), (2, 1): (8, 32), (2, 2): (16, 32), (2, 3): (32, 64)}


def palette_file(files, rel):
    d = nitro(files[rel].read_bytes())[b"TTLP"]
    return d[struct.unpack_from("<I", d, 12)[0]:]


def packages(files):
    """The .pkg lists: {kind of entry: file}"""
    low = {r.lower(): r for r in files}
    for rel in sorted(files):
        if not rel.endswith(".pkg"):
            continue
        d = {}
        for line in files[rel].read_text("latin1").splitlines():
            w = line.split()
            if len(w) == 2 and w[1].replace("\\", "/").lower() in low:
                d[w[0]] = low[w[1].replace("\\", "/").lower()]
        yield rel, d


def sprites(c, files):
    for rel, d in packages(files):
        if not {"CellInfo", "CharInfo", "Palette"} <= d.keys():
            continue
        cells = nitro(files[d["CellInfo"]].read_bytes())[b"KBEC"]
        chars = nitro(files[d["CharInfo"]].read_bytes())[b"RAHC"]
        fmt, mapping, _, size, at = struct.unpack_from("<IIIII", chars, 4)
        chars, pal = chars[at:at + size], palette_file(files, d["Palette"])
        step = 32 << (mapping >> 20 & 3)
        n, kind, first, shift = struct.unpack_from("<HHII", cells)
        stride = 16 if kind & 1 else 8
        oam = first + n * stride
        for i in range(n):
            count, _, start = struct.unpack_from("<HHI", cells, first + i * stride)
            parts = []
            for j in range(count):
                a0, a1, a2 = struct.unpack_from("<HHH", cells, oam + start + 6 * j)
                w, h = OBJ_SIZE.get((a0 >> 14, a1 >> 14), (0, 0))
                bpp8 = a0 >> 13 & 1
                tile = (a2 & 0x3FF) * step
                texels = chars[tile:tile + w * h // (1 if bpp8 else 2)]
                if not w or len(texels) < w * h // (1 if bpp8 else 2):
                    c.notes.append("%s: cell %d part %d is outside the picture" % (rel, i, j))
                    continue
                p = pal if bpp8 else pal[(a2 >> 12) * 32:][:32]
                t = Tex(1, 4 if bpp8 else 3, w, h, 1, texels, p, "%s#%d.%d" % (d["CellInfo"], i, j))
                x, y = (a1 & 511) - (a1 & 256) * 2, (a0 & 255) - (a0 & 128) * 2
                parts.append((t, x, y, a1 >> 12 & 1, a1 >> 13 & 1))
            whole = np.zeros((288, 544, 4), np.uint8)       # the cell as it is seen, first part in front
            for t, x, y, fh, fv in reversed(parts):
                a = t.rgba()[::-1 if fv else 1, ::-1 if fh else 1]
                v = whole[y + 144:y + 144 + t.h, x + 272:x + 272 + t.w]
                a = a[:v.shape[0], :v.shape[1]]
                v[a[..., 3] > 0] = a[a[..., 3] > 0]
            for t, x, y, fh, fv in parts:
                pic = np.pad(whole, ((16, 16), (16, 16), (0, 0)))[y + 144:y + 176 + t.h, x + 272:x + 304 + t.w].copy()
                pic = pic[::-1 if fv else 1, ::-1 if fh else 1]
                if pic.shape[:2] == (t.h + 32, t.w + 32):
                    pic[16:16 + t.h, 16:16 + t.w] = t.rgba()
                    c.add(t, "race", pic)
                else:
                    c.add(t, "race")


def layers(c, files):
    for rel, d in packages(files):
        if not {"ScreenInfo", "CharInfo", "Palette"} <= d.keys():
            continue
        scr = nitro(files[d["ScreenInfo"]].read_bytes())[b"NRCS"]
        w, h, colour, kind, size = struct.unpack_from("<HHHHI", scr)
        scr = scr[12:12 + size]
        chars = nitro(files[d["CharInfo"]].read_bytes())[b"RAHC"]
        n, at = struct.unpack_from("<II", chars, 16)
        chars = np.frombuffer(chars[at:at + n], np.uint8)
        chars = np.pad(chars, (0, -len(chars) % 64)).reshape(-1, 8, 8)
        pal = np.frombuffer(palette_file(files, d["Palette"]), "<u2")
        pal = np.pad(pal, (0, max(0, 4096 - len(pal))))
        out = np.zeros((256, 256), "<u2")
        for i in range(len(scr) // (1 if kind == 1 else 2)):
            e = scr[i] if kind == 1 else struct.unpack_from("<H", scr, i * 2)[0]
            if (e & 0x3FF) >= len(chars):
                continue
            t = chars[e & 0x3FF][::-1 if e & 0x800 else 1, ::-1 if e & 0x400 else 1]
            y, x = i // 32 * 8, i % 32 * 8
            out[y:y + 8, x:x + 8] = np.where(t, pal[t.astype(int) + (e >> 12) * 256] | 0x8000, 0)
        c.add(Tex(2, 7, 256, 256, 0, out.tobytes(), b"", d["ScreenInfo"], (0, 0)), "race")


def collect():
    files = {}
    for root in (SRC, PATCHED):
        for p in root.rglob("*"):
            if p.is_file():
                files[str(p.relative_to(root))] = p
    c = Collection()
    models(c, files)
    loose(c, files)
    ui(c, files)
    sprites(c, files)
    layers(c, files)
    return c


# ---------------------------------------------------------------- compare with the running game

def live_textures(ram, elf):
    """Every texture in the caches of the program, from a dump of the 16 MB of main memory"""
    import subprocess
    sym = defaultdict(list)
    for line in subprocess.run([NM, "-S", str(elf)], capture_output=True, text=True, check=True).stdout.splitlines():
        w = line.split()
        if len(w) == 4:
            sym[w[3]].append((int(w[0], 16) - 0x8C000000, int(w[1], 16)))
    at = lambda n, size=None: next(a for a, s in sym[n] if size in (None, s))
    tex = ram[at("_dc_vram_tex"):][:0x80000]
    plt = ram[at("_dc_vram_texpltt"):][:0x20000]
    word = lambda a: struct.unpack_from("<I", ram, a)[0]
    table = at("_sTable", 0x400)
    for b in range(256):
        p = word(table + 4 * b)
        while p:
            key, pltt, p = struct.unpack_from("<III", ram, p & 0xFFFFFF)
            fmt, w, h, a = key >> 26 & 7, 8 << (key >> 20 & 7), 8 << (key >> 23 & 7), (key & 0xFFFF) << 3
            d = tex[a:a + w * h * BPP[fmt] // 8]
            if fmt == 5:
                i = 0x20000 + ((a & 0x1FFFF) >> 1) + ((a & 0x40000) >> 2)
                d += tex[i:i + w * h // 8]
            if len(d) == w * h * BPP[fmt] // 8 + (w * h // 8 if fmt == 5 else 0) and fmt:
                yield Tex(0, fmt, w, h, key >> 29 & 1, d, plt[pltt:] + bytes(512), "live %08x %05x" % (key, pltt))
    obj, obj_pal = at("_dc_vram_obj"), at("_dc_pal_obj")
    vram_size = 0x8000                      # of one engine
    for i in range(256):
        e = at("_sSprites") + 96 * i
        key, engine, w, h, a = word(e), *ram[e + 28:e + 31], word(e + 32)
        if key == 0xFFFFFFFF or not word(e + 20) or not w:
            continue
        bpp8, bitmap = key >> 18 & 1, key >> 19 & 1
        line = w * 16 if bitmap else w * (8 if bpp8 else 4)     # bytes of a row of tiles
        step = line if key >> 20 & 1 or bitmap else 0x400
        mem = ram[obj + engine * vram_size:][:vram_size] * 2
        d = b"".join(mem[a + y * step:][:line] for y in range(h // 8))
        pal = ram[obj_pal + engine * 0x200 + (0 if bpp8 else (key >> 10 & 15) * 32):][:0x200 if bpp8 else 32]
        yield Tex(1, 7 if bitmap else 4 if bpp8 else 3, w, h, 1, d, pal, "sprite %08x" % key)
    for i in range(8):
        e = at("_sLayers") + 160 * i
        engine, bg, kind, w, h, map_at, _, char_at, char_size, ext = struct.unpack_from("<iiiiiIIIII", ram, e + 40)
        if not ram[e + 17] or kind not in (1, 2, 3):
            continue
        mem = ram[at("_dc_vram_bg") + engine * 0x20000:][:0x20000] * 2
        pal = np.frombuffer(ram, "<u2", 256, at("_dc_pal_bg") + engine * 0x200)
        out = np.zeros((h, w), "<u2")
        for ty in range(h // 8):
            for tx in range(w // 8):
                if kind == 2:
                    v = mem[map_at + ty * (w // 8) + tx]
                else:
                    o = ty * (w // 8) + tx if kind == 3 else \
                        ((ty >> 5) * (w >> 8) + (tx >> 5)) * 0x400 + (ty & 31) * 32 + (tx & 31)
                    v = struct.unpack_from("<H", mem, map_at + o * 2)[0]
                small = kind == 1 and char_size == 0x8000
                t = np.frombuffer(mem, np.uint8, 32 if small else 64, char_at + (v & 0x3FF) * (32 if small else 64))
                if small:
                    t = np.stack([t & 15, t >> 4], 1).reshape(-1)
                t = t.reshape(8, 8)[::-1 if v & 0x800 else 1, ::-1 if v & 0x400 else 1].astype(int)
                base = (v >> 12) * 16 if small else 0
                p = np.frombuffer(ram, "<u2", 256, (ext & 0xFFFFFF) + (v >> 12) * 512) if ext and not small else pal
                out[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8] = np.where(t, p[(t + base) & 255] | 0x8000, 0)
        yield Tex(2, 7, w, h, 0, out.tobytes(), b"", "layer %d.%d kind %d" % (engine, bg, kind))


def match(c, dump, elf):
    found, lost = 0, []
    for t in live_textures(dump.read_bytes(), elf):
        if t.key in c.tex:
            found += 1
        else:
            lost.append(t)
    print("%s: %d textures in use, %d found in the files, %d not" % (dump.name, found + len(lost), found, len(lost)))
    texels = {t.texels: t for t in c.tex.values()}
    for t in lost:
        o = texels.get(t.texels)
        why = "same texels as %s: palette %d/%d colours, clear0 %d/%d" % (
            o.name, len(t.pal), len(o.pal), t.clear0, o.clear0) if o else "texels unknown"
        print("  %s  format %d %dx%d  %s" % (t.name, t.fmt, t.w, t.h, why))
    return lost


# ---------------------------------------------------------------- enlarging

MODEL_URL = "https://github.com/nihui/waifu2x-ncnn-vulkan/releases/download/20220728/waifu2x-ncnn-vulkan-20220728-ubuntu.zip"
MODEL_SHA = "f2244412aeaf474d58e262f636737abca24ee24cd632d86eb8f0a4c4f9649aaa"
MODEL = "models-cunet/%sscale2.0x_model"        # "" = noise level -1 (no noise reduction at all)
MARGIN = 24                                     # pixels around a picture that the model sees, more than its reach of 18
DITHER = 20 / 255                               # a stronger chessboard is a picture of one
VERSION = 3                                     # a new number makes all pictures again


def fetch_models():
    import io
    import urllib.request
    import zipfile
    d = OUT / "models"
    if not (d / (MODEL % "" + ".bin")).exists():
        b = urllib.request.urlopen(MODEL_URL).read()
        if hashlib.sha256(b).hexdigest() != MODEL_SHA:
            sys.exit("the archive with the models is not the expected one")
        z = zipfile.ZipFile(io.BytesIO(b))
        for n in z.namelist():
            if "/models-cunet/" in n and n.endswith((".bin", ".param")) and "scale2.0x" in n or n.endswith("LICENSE"):
                p = d / n.split("/", 1)[1]
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_bytes(z.read(n))
    return d


class Enlarger:
    """waifu2x (cunet) on the processor through ncnn; pictures are arrays h x w x 3, 0..1"""

    def __init__(self, noise="", threads=4):
        import ncnn
        self.ncnn = ncnn
        self.net = ncnn.Net()
        self.net.opt.num_threads = threads
        base = str(fetch_models() / (MODEL % noise))
        if self.net.load_param(base + ".param") or self.net.load_model(base + ".bin"):
            sys.exit("cannot load " + base)

    def __call__(self, x):
        h, w = x.shape[:2]
        y = np.pad(x, ((18, 18 + -h % 4), (18, 18 + -w % 4), (0, 0)), "edge").astype(np.float32)
        e = self.net.create_extractor()
        y = np.ascontiguousarray(y.transpose(2, 0, 1))      # must live until the network has run
        e.input("Input1", self.ncnn.Mat(y))
        ret, o = e.extract("Eltwise4")
        if ret:
            raise RuntimeError("ncnn: %d" % ret)
        return np.clip(np.array(o).transpose(1, 2, 0)[:h * 2, :w * 2], 0, 1)


def border(a, wrap):
    """A margin of what lies next to the picture on a surface: itself again, its mirror image, or its edge"""
    for axis in (0, 1):
        mode = {0: "edge", 1: "wrap", 2: "symmetric"}[wrap[1 - axis]]
        pad = [(0, 0)] * a.ndim
        pad[axis] = (MARGIN, MARGIN)
        a = np.pad(a, pad, mode)
    return a


def spread(rgb, solid):
    """Colours of the nearest visible pixels for the transparent ones, so that no edge gets a fringe"""
    rgb, have = rgb.copy(), solid.copy()
    if not have.any():
        return rgb
    while not have.all():
        total, count = np.zeros_like(rgb), np.zeros(have.shape)
        p, q = np.pad(rgb * have[..., None], ((1, 1), (1, 1), (0, 0))), np.pad(have.astype(float), 1)
        for dy in (0, 1, 2):
            for dx in (0, 1, 2):
                total += p[dy:dy + have.shape[0], dx:dx + have.shape[1]]
                count += q[dy:dy + have.shape[0], dx:dx + have.shape[1]]
        new = ~have & (count > 0)
        rgb[new] = total[new] / count[new][:, None]
        have |= new
    return rgb


def calm(rgb):
    """Takes out the chessboard pattern with which the artists mixed two near colours: the model would draw
    lines into it. Only a pattern that goes on over several pixels counts, so grain and edges stay."""
    p = np.pad(rgb, ((1, 1), (1, 1), (0, 0)), "symmetric")
    v = p[:-2] - 2 * p[1:-1] + p[2:]
    v = (v[:, :-2] - 2 * v[:, 1:-1] + v[:, 2:]) / 16
    sign = 1 - 2.0 * (np.add.outer(np.arange(rgb.shape[0]), np.arange(rgb.shape[1])) & 1)[..., None]
    q = np.pad(v * sign, ((1, 1), (1, 1), (0, 0)), "symmetric")
    near = np.stack([q[i:i + v.shape[0], j:j + v.shape[1]] for i in range(3) for j in range(3)])
    amount = np.median(near, 0)
    amount[np.abs(amount) > DITHER] = 0
    return rgb - amount * sign


def half(a):
    h, w = a.shape[:2]
    return a.reshape(h // 2, 2, w // 2, 2, *a.shape[2:]).mean((1, 3))


def double(a):
    return a.repeat(2, 0).repeat(2, 1)


def soften(a):
    """Twice the size with mixed pixels between, for corrections that must not show the old pixels as blocks"""
    for axis in (0, 1):
        pad = [(0, 0)] * a.ndim
        pad[axis] = (1, 1)
        p = np.moveaxis(np.pad(a, pad, "edge"), axis, 0)
        o = np.empty((2 * a.shape[axis],) + p.shape[1:])
        o[0::2] = p[1:-1] * 0.75 + p[:-2] * 0.25
        o[1::2] = p[1:-1] * 0.75 + p[2:] * 0.25
        a = np.moveaxis(o, 0, axis)
    return a


def correct(y, x):
    """Brings y so close to x that it is x again when it is reduced"""
    for _ in range(3):
        y = np.clip(y + soften(x - half(y)), 0, 1)
    return y


def restrain(y, x):
    """Holds the model back. No pixel leaves the range of the 3x3 original pixels around it, so there are no halos
    and no contrast that was not there. The share of pixels that wanted to leave it by more than 10 of 255 tells how
    much the model makes up on this picture (it slants or bends the bars of small grids): up to three quarters are
    then simple mixing."""
    x = np.clip(x, 0, 1)
    p = np.pad(x, ((1, 1), (1, 1), (0, 0)), "edge")
    near = np.stack([p[i:i + x.shape[0], j:j + x.shape[1]] for i in range(3) for j in range(3)])
    low, high = double(near.min(0)), double(near.max(0))
    beyond = np.maximum(y - high, low - y).max(2)
    share = float((inner(beyond, 2) > 10 / 255).mean())
    part = min(0.75, max(0.0, share - 0.04) / 0.16)
    y = np.clip(y, low, high)
    y = y + (soften(x) - y) * part
    for _ in range(3):
        y = np.clip(y + soften(x - half(y)), low, high)
    return y, share


def outline(m):
    """The mask of a cut-out at twice the size (rule of Scale2x): steps along slopes are halved, single pixels,
    thin lines and straight edges stay as they are"""
    p = np.pad(m, 1, "edge")
    up, down, left, right = p[:-2, 1:-1], p[2:, 1:-1], p[1:-1, :-2], p[1:-1, 2:]
    o = m.repeat(2, 0).repeat(2, 1)
    o[0::2, 0::2] = np.where((left == up) & (left != down) & (up != right), left, m)
    o[0::2, 1::2] = np.where((up == right) & (up != left) & (right != down), right, m)
    o[1::2, 0::2] = np.where((left == down) & (left != up) & (down != right), left, m)
    o[1::2, 1::2] = np.where((down == right) & (down != left) & (right != up), right, m)
    return o


def inner(a, scale=1):
    m = MARGIN * scale
    return a[m:-m, m:-m]


def enlarge(t, context, model):
    """Returns the picture as RGBA bytes and the mean error against the original, before the correction"""
    if context is not None:
        a = np.pad(context, ((MARGIN - 16,) * 2, (MARGIN - 16,) * 2, (0, 0)))
    else:
        a = border(t.rgba(), t.wrap)
    a = a / 255.0
    solid = a[..., 3] > 0
    v = t.rgba()[..., 3]
    soft = t.fmt in (1, 6) and bool(((v > 0) & (v < 255)).any())    # else the game draws it among the solid things
    rgb = calm(spread(a[..., :3], solid))
    y = np.clip(model(rgb), 0, 1)
    seen = inner(solid)
    err = float(np.abs(half(inner(y, 2)) - inner(rgb))[seen].mean() * 255) if seen.any() else 0.0
    y, _ = restrain(y, rgb)
    aerr = 0.0
    if soft:
        x = calm(np.repeat(a[..., 3:], 3, 2))
        g = model(x).mean(2)
        aerr = float(np.abs(inner(half(g)) - inner(x[..., 0])).mean() * 255)
        part = min(1.0, max(0.0, aerr - 0.5) / 1.5)     # foam and the like: the model would draw curls into it
        v = inner(x[..., 0])                            # glows: it would make a hard star of a soft one
        half_clear = ((v > 0.06) & (v < 0.94)).sum() / max(1, (v > 0.06).sum())
        part = max(part, min(1.0, max(0.0, half_clear - 0.3) / 0.3))
        g, _ = restrain((g + (soften(x[..., 0]) - g) * part)[..., None], x[..., :1])
        alpha = g[..., 0]
        alpha[alpha < 1 / 62] = 0                       # less than half a step of the DS
    else:
        alpha = outline(solid).astype(float)
    o = np.concatenate([y, alpha[..., None]], 2)
    return (inner(o, 2) * 255 + 0.5).astype(np.uint8), err, aerr


def plain(t):
    """Why a texture stays as it is, or None"""
    a = t.rgba()
    if not a[..., 3].any():
        return "transparent"
    if (a == a[0, 0]).all():
        return "one colour"
    return None


def smooth(t):
    """Enlarged like the PowerVR does it: the pixels between are mixed"""
    from PIL import Image
    a = t.rgba()
    a[..., :3] = (spread(a[..., :3] / 255.0, a[..., 3] > 0) * 255 + 0.5).astype(np.uint8)
    b = np.pad(a, ((1, 1), (1, 1), (0, 0)), "edge")
    planes = [np.asarray(Image.fromarray(b[..., i]).resize((b.shape[1] * 2, b.shape[0] * 2), Image.BILINEAR))
              for i in range(4)]
    return np.stack(planes, 2)[2:-2, 2:-2].astype(int)


# limits: a picture that breaks one is not used, the game shows the original
MAX_ERROR = 12          # mean difference of the colours after reducing, before the correction, of 255
MAX_ALPHA = 12          # the same for the transparency
MIN_GAIN = 3            # largest difference to simple mixing; below it the larger texture shows nothing new


def write_index(c, done):
    index = OrderedDict()
    for k, t in c.tex.items():
        index[k] = dict(name=t.name, kind=t.kind, format=t.fmt, width=t.w, height=t.h, wrap=t.wrap,
                        places=sorted(p for p, s in c.places.items() if k in s), **done.get(k, {}))
    (OUT / "index.json").write_text(json.dumps(index, indent=0))
    with open(OUT / "groups.txt", "w") as f:
        for p in sorted(c.places):
            keys = [k for k in c.tex if k in c.places[p] and done.get(k, {}).get("state") == "done"]
            if keys:
                f.write(p + " " + " ".join(keys) + "\n")


def load_state():
    p = OUT / "state.json"
    d = json.loads(p.read_text()) if p.exists() else {}
    return d if d.get("version") == VERSION else {"version": VERSION, "done": {}}


def save_state(d):
    p = OUT / "state.json"
    p.with_suffix(".new").write_text(json.dumps(d))
    p.with_suffix(".new").replace(p)


def run(c, limit, threads):
    import time
    from PIL import Image
    state, png = load_state(), OUT / "png"
    done = state["done"]
    png.mkdir(parents=True, exist_ok=True)
    todo = [k for k in c.tex if k not in done or done[k]["state"] == "done" and not (png / (k + ".png")).exists()]
    print("%d textures, %d to do" % (len(c.tex), len(todo)), flush=True)
    model, start = None, time.time()
    for n, k in enumerate(todo[:limit]):
        t = c.tex[k]
        why = plain(t)
        if why:
            done[k] = dict(state="kept", why=why)
            continue
        model = model or Enlarger(threads=threads)
        o, err, aerr = enlarge(t, c.context.get(k), model)
        r = dict(state="done", error=round(err, 2), alpha=round(aerr, 2))
        diff = np.abs(o.astype(int) - smooth(t))
        gain = max(int((diff[..., :3] * (o[..., 3:] > 0)).max()), int(diff[..., 3].max()))
        if err > MAX_ERROR or aerr > MAX_ALPHA:
            r.update(state="kept", why="too different")
        elif gain < MIN_GAIN:
            r.update(state="kept", why="nothing gained")
        else:
            tmp = png / (k + ".tmp")
            Image.fromarray(o).save(tmp, "PNG")
            tmp.replace(png / (k + ".png"))
        done[k] = r
        if n % 100 == 99:
            save_state(state)
            print("%d of %d, %d s" % (n + 1, len(todo), time.time() - start), flush=True)
    for p in png.glob("*.png"):         # left from other versions of the files or of this tool
        if done.get(p.stem, {}).get("state") != "done" or p.stem not in c.tex:
            p.unlink()
    save_state(state)
    write_index(c, done)
    report(c)


def report(c):
    from collections import Counter
    from PIL import Image
    done = load_state()["done"]
    count = Counter((d["state"], d.get("why", "")) for k, d in done.items() if k in c.tex)
    for (s, why), n in sorted(count.items()):
        print("%5d %s %s" % (n, s, why))
    raw, back, cover, bad = [], [], [], []
    for k, t in c.tex.items():
        if done.get(k, {}).get("state") != "done":
            continue
        o = np.asarray(Image.open(OUT / "png" / (k + ".png"))).astype(float)
        a = t.rgba().astype(float)
        if o.shape != (t.h * 2, t.w * 2, 4):
            bad.append(k)
            continue
        seen = a[..., 3] > 0
        e = np.abs(half(o[..., :3]) - a[..., :3])[seen].mean()
        raw.append(done[k]["error"])
        back.append(e)
        if not seen.all() and t.fmt not in (1, 6):
            cover.append((o[..., 3] > 0).mean() / seen.mean())
            if set(np.unique(o[..., 3])) - {0.0, 255.0}:
                bad.append(k)
    q = lambda v: "median %.2f, 95 %% below %.2f, largest %.2f" % (np.median(v), np.percentile(v, 95), max(v))
    if raw:
        print("reduced to the original size, mean difference of the colours (of 255):")
        print("  the model alone:       " + q(raw))
        print("  the finished picture:  " + q(back))
    if cover:
        print("visible area of cut-outs against the original: %.3f to %.3f, median %.3f"
              % (min(cover), max(cover), np.median(cover)))
    print("wrong files: %s" % (bad or "none"))


def sheet(c, out, keys):
    from PIL import Image, ImageDraw
    if keys:
        keys = [k for q in keys for k in c.tex if k.startswith(q) or q in c.places and k in c.places[q]]
    else:
        keys = [k for k in c.tex if (OUT / "png" / (k + ".png")).exists()][::37]
    width, x, y, high = 1900, 4, 4, 0
    im = Image.new("RGB", (width, 8000), (40, 40, 40))
    d = ImageDraw.Draw(im)
    for k in keys:
        t, p = c.tex[k], OUT / "png" / (k + ".png")
        if not p.exists():
            continue
        a = Image.fromarray(t.rgba())
        size = (t.w * 2, t.h * 2)
        pics = [a.resize(size, Image.NEAREST), a.resize(size, Image.LANCZOS), Image.open(p)]
        room = 3 * (size[0] * 2 + 3)
        if x + room > width:
            x, y, high = 4, y + high + 16, 0
        if y + size[1] * 2 > im.height - 20:
            break
        d.text((x, y), k[:6], fill=(255, 255, 0))
        for q in pics:
            q = q.resize((q.width * 2, q.height * 2), Image.NEAREST)
            ground = Image.new("RGB", q.size, (110, 60, 130))
            ground.paste(q, (0, 0), q)
            im.paste(ground, (x, y + 11))
            x += q.width + 3
        x, high = x + 8, max(high, size[1] * 2)
    im.crop((0, 0, width, y + high + 14)).save(out)


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    s = a.add_subparsers(dest="what", required=True)
    s.add_parser("list")
    p = s.add_parser("run")
    p.add_argument("--limit", type=int)
    p.add_argument("--threads", type=int, default=4)
    s.add_parser("report")
    p = s.add_parser("sheet")
    p.add_argument("out", type=Path)
    p.add_argument("keys", nargs="*")
    p = s.add_parser("match")
    p.add_argument("dump", type=Path, nargs="+")
    a = a.parse_args()
    c = collect()
    OUT.mkdir(parents=True, exist_ok=True)
    if a.what == "list":
        write_index(c, load_state()["done"])
        print("%d textures in %d places" % (len(c.tex), len(c.places)))
        for n in c.notes:
            print("  " + n)
    elif a.what == "run":
        run(c, a.limit, a.threads)
    elif a.what == "report":
        report(c)
    elif a.what == "sheet":
        sheet(c, a.out, a.keys)
    else:
        for d in a.dump:
            match(c, d, ROOT / "build/dc/sasr.elf")


if __name__ == "__main__":
    sys.exit(main())
