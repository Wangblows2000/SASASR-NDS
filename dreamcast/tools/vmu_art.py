"""Pictures for the memory card, made from the game's own ones (called by make_tree.py):
vmu_icon.bin   the picture of the DS menu as icon of the save file
vmu_lcd.bin    the same picture and the item pictures of the HUD in black and white, for the screen"""
import struct

ITEMS = ["Boost", "Shield", "Superhorn", "Bullet", "Rocket", "Giantrocket", "Fliprocket", "Mortar", "Mine",
         "Smokebomb", "Allstar_Generic", "Detonator"]     # order of the I_ names in vmu.c
ITEM_W, ITEM_H = 16, 15
SIZES = [[(8, 8), (16, 16), (32, 32), (64, 64)], [(16, 8), (32, 8), (32, 16), (64, 32)],
         [(8, 16), (8, 32), (16, 32), (32, 64)]]


def light(c):
    return (3 * (c & 31) + 6 * (c >> 5 & 31) + (c >> 10 & 31)) / 310


def banner(rom):
    """32 x 32 colour numbers and 16 colours."""
    b = struct.unpack_from("<I", rom, 0x68)[0]
    px = [rom[b + 0x20 + (y // 8 * 4 + x // 8) * 32 + y % 8 * 4 + x % 8 // 2] >> (x & 1) * 4 & 15
          for y in range(32) for x in range(32)]
    return px, struct.unpack_from("<16H", rom, b + 0x220)


def save_icon(px, colours):
    """Palette in ARGB4444, then two dots per byte, the left one in the high half."""
    pal = [(c & 31) >> 1 << 8 | (c >> 5 & 31) >> 1 << 4 | (c >> 10 & 31) >> 1 | 0xF000 for c in colours]
    return struct.pack("<16H", 0, *pal[1:]) + bytes(a << 4 | b for a, b in zip(px[::2], px[1::2]))


def blocks(path):
    d = path.read_bytes()
    out, o = {}, struct.unpack_from("<H", d, 12)[0]
    for _ in range(struct.unpack_from("<H", d, 14)[0]):
        size = struct.unpack_from("<I", d, o + 4)[0]
        out[d[o:o + 4]] = d[o + 8:o + size]
        o += size
    return out


def sprite(path):
    """First cell of a sprite with 16 colours: {(x, y): colour}."""
    cell, chars = blocks(path.with_suffix(".NCER"))[b"KBEC"], blocks(path.with_suffix(".NCGR"))[b"RAHC"]
    colours = blocks(path.with_suffix(".NCLR"))[b"TTLP"][16:]
    px = chars[struct.unpack_from("<I", chars, 20)[0]:]
    n, extended, table = struct.unpack_from("<HHI", cell, 0)
    count, _, first = struct.unpack_from("<HHI", cell, table)
    base, out = table + n * (16 if extended & 1 else 8) + first, {}
    for i in reversed(range(count)):
        a, b, c = struct.unpack_from("<HHH", cell, base + 6 * i)
        w, h = SIZES[a >> 14][b >> 14]
        x0, y0 = (b + 256) % 512 - 256, (a % 256 + 128) % 256 - 128
        for y in range(h):
            for x in range(w):
                o = ((c & 1023) + y // 8 * w // 8 + x // 8) * 32 + y % 8 * 4 + x % 8 // 2
                v = px[o] >> (x & 1) * 4 & 15
                if v:
                    out[x0 + x, y0 + y] = struct.unpack_from("<H", colours, ((c >> 12) * 16 + v) * 2)[0]
    return out


def reduce(dots, w, h):
    """{(x, y): colour} -> rows of w dots: outline and the darker half of the picture."""
    x0, x1 = min(x for x, _ in dots), max(x for x, _ in dots) + 1
    y0, y1 = min(y for _, y in dots), max(y for _, y in dots) + 1
    step = max((x1 - x0) / w, (y1 - y0) / h)
    ox, oy = x0 - (w * step - (x1 - x0)) / 2, y0 - (h * step - (y1 - y0)) / 2
    tone = {}
    for y in range(h):
        for x in range(w):
            area = [dots.get((int(ox + (x + (i + .5) / 6) * step // 1), int(oy + (y + (j + .5) / 6) * step // 1)))
                    for i in range(6) for j in range(6)]
            inside = [light(c) for c in area if c is not None]
            if len(inside) * 2 >= len(area):
                tone[x, y] = sum(inside) / len(inside)
    order = sorted(tone.values())
    limit = order[len(order) * 2 // 5]
    edge = {p for p in tone if any((p[0] + i, p[1] + j) not in tone for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))}
    return [sum(1 << (w - 1 - x) for x in range(w) if (x, y) in edge or tone.get((x, y), 9) <= limit) for y in range(h)]


def make(rom, sprites, out):
    px, colours = banner(rom)
    (out / "vmu_icon.bin").write_bytes(save_icon(px, colours))
    # a colour that is darker than the middle becomes a dot
    face = [sum(1 << (31 - x) for x in range(32) if px[y * 32 + x] and light(colours[px[y * 32 + x]]) < 0.42) for y in range(32)]
    lcd = struct.pack(">32I", *face)
    for name in ITEMS:
        lcd += struct.pack(f">{ITEM_H}H", *reduce(sprite(sprites / f"Item_{name}"), ITEM_W, ITEM_H))
    (out / "vmu_lcd.bin").write_bytes(lcd)
