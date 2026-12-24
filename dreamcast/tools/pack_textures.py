#!/usr/bin/env python3
"""Pack the enlarged textures (build/dc/hires/png, written by upscale_textures.py) for the second disc.

  pack_textures.py [--png DIR] [--out DIR] [--place NAME ...] [--no-mipmaps] [--raw-below N] [--preview DIR]

Output: build/dc/hires/pack/<place>.hrp, one file for each track folder, each character, "race" and "menu"; the game
reads the files of a race while it loads (platform/hires.c). make_disc.py --hires puts them on a disc.

Each picture becomes a twiddled PowerVR texture. More than --raw-below texels (default 1024): VQ, 2 bits per texel and
a code book of up to 256 blocks of 2x2 texels, cut to the entries in use. Smaller ones and those that VQ would change
visibly (mean error over --max-error, 8-bit steps; twice that for 512x256, the
pictures that change while one scrolls in a menu) stay at 16 bits per texel, so nothing is smudged here. Square 3D
textures get mipmaps that keep the grain of the picture (levels_of). Results are kept in build/dc/hires/cache by the hash of the picture.

File: "HRP1", u32 entries, u32 bytes of data, u32 0; the entries, sorted by key; zeros up to a multiple of 32; data.
Entry: u32 key low, key high, offset in the data, bytes; u8 log2 of width, height, enlargement; u8 0 opaque, 1 cut out,
2 with alpha; u8 0: ARGB1555, 1: RGB565, 2: ARGB4444, +8 VQ, +16 mipmaps; u8 0; u16 missing entries at the start of
the code book. With missing entries the texture address lies before the data, where nothing is ever read."""
import argparse
import collections
import ctypes
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
B = ROOT / os.environ.get("DC_BUILD", "build/dc")
VERSION = 5
P1555, P565, P4444, VQ, MIP = 0, 1, 2, 8, 16
BITS = {P1555: (5, 5, 5, 1), P565: (5, 6, 5, 0), P4444: (4, 4, 4, 4)}
LUMA = np.sqrt(np.array([0.299, 0.587, 0.114], np.float32) * 3)     # weight of an error in r, g, b
_lib = None


def lib():
    global _lib
    if _lib is None:
        so, src = B / "host/texture_vq.so", Path(__file__).with_name("texture_vq.c")
        if not so.exists() or so.stat().st_mtime < src.stat().st_mtime:
            so.parent.mkdir(parents=True, exist_ok=True)
            tmp = so.with_suffix(f".{os.getpid()}")
            subprocess.run(["cc", "-O3", "-march=native", "-ffast-math", "-shared", "-fPIC", "-o", tmp, src, "-lm"], check=True)
            tmp.replace(so)
        _lib = ctypes.CDLL(str(so))
        _lib.vq_encode.restype = ctypes.c_double
    return _lib


def spread_colours(a):
    """Transparent texels take the mean colour of their opaque neighbours, ring by ring, so that filtering
    does not bring in a colour that nobody sees."""
    rgb, known = a[..., :3].astype(np.float32), a[..., 3] > 0
    if known.all() or not known.any():
        return a
    while not known.all():
        s, n = np.zeros_like(rgb), np.zeros(known.shape, np.float32)
        for dy, dx in ((0, 1), (0, -1), (1, 0), (-1, 0), (1, 1), (1, -1), (-1, 1), (-1, -1)):
            y0, y1, x0, x1 = max(dy, 0), min(dy, 0) or None, max(dx, 0), min(dx, 0) or None
            u0, u1, v0, v1 = max(-dy, 0), min(-dy, 0) or None, max(-dx, 0), min(-dx, 0) or None
            m = known[u0:u1, v0:v1]
            s[y0:y1, x0:x1] += rgb[u0:u1, v0:v1] * m[..., None]
            n[y0:y1, x0:x1] += m
        new = (n > 0) & ~known
        rgb[new] = s[new] / n[new][:, None]
        known |= new
    return np.dstack([np.rint(rgb).clip(0, 255).astype(np.uint8), a[..., 3]])


def levels_of(a, mip, soft):
    """The picture and its mipmaps down to 1x1, the largest first."""
    out = [a.astype(np.float32)]
    while mip and out[-1].shape[0] > 1:
        p = out[-1]
        w = np.maximum(p[..., 3:], 0.5)             # what is transparent does not count
        f = lambda v: (v[0::2, 0::2] + v[1::2, 0::2] + v[0::2, 1::2] + v[1::2, 1::2]) / 4
        alpha, rgb = f(p[..., 3:]), f(p[..., :3] * w) / f(w)
        if len(out) == 1:
            want = grain(rgb)                       # this is the size of the original
        elif out[-1].shape[0] > 4:
            one = p[len(out) & 1::2, len(out) >> 1 & 1::2]
            some = np.where(one[..., 3:] > 127, one[..., :3], rgb)
            # The mean of four texels is flat where grass or sand has its grain, which the usual disc, without
            # mipmaps, shows at any distance: put as much of a single texel in as the grain needs.
            part = next((k for k in (0, .2, .4, .6, .8) if grain(rgb + (some - rgb) * k) >= want * .95), .8)
            rgb += (some - rgb) * part
        out.append(np.concatenate([rgb, alpha if soft else np.where(alpha >= 127.5, 255, 0)], -1))
    return out


def grain(a):
    """How much neighbouring texels differ (the picture repeats)."""
    y = a @ LUMA
    return float(np.abs(y - np.roll(y, 1, 0)).mean() + np.abs(y - np.roll(y, 1, 1)).mean())


def twiddle(w, h):
    """For each position in memory its y and x."""
    side = min(w, h)
    y, x = np.divmod(np.arange(w * h), w)
    code = np.zeros(w * h, np.int64)
    for b in range(side.bit_length() - 1):
        code |= (y >> b & 1) << 2 * b | (x >> b & 1) << 2 * b + 1
    code += (x // side + y // side) * side * side
    order = np.argsort(code)
    return y[order], x[order]


def quantise(v, bits):
    m = np.array([(1 << b) - 1 for b in bits], np.float32)
    q = np.rint(np.clip(v, 0, 255) * m / 255).astype(np.uint32)
    return q


def words(q, mode):
    r, g, b, a = (q[..., i] for i in range(4))
    if mode == P565:
        return (r << 11 | g << 5 | b).astype("<u2")
    if mode == P1555:
        return (a << 15 | r << 10 | g << 5 | b).astype("<u2")
    return (a << 12 | r << 8 | g << 4 | b).astype("<u2")


def dequantise(q, bits):
    return np.stack([q[..., i] * (255 / max(1, (1 << b) - 1)) if b else np.full(q.shape[:-1], 255.0) for i, b in enumerate(bits)], -1).astype(np.float32)


def encode(path, kind, fmt, opt):
    """Returns the fields of the entry, its data and what the console will show (for checks)."""
    a = np.array(Image.open(path).convert("RGBA"))
    h, w = a.shape[:2]
    if w & (w - 1) or h & (h - 1) or not 8 <= w <= 1024 or not 8 <= h <= 1024:
        raise ValueError(f"{path}: {w}x{h}")
    soft = kind == 0 and fmt in (1, 6) and bool(((a[..., 3] > 7) & (a[..., 3] < 248)).any())
    if not soft:
        a[..., 3] = np.where(a[..., 3] >= 128, 255, 0)
    lo, partial = a[..., 3].min(), ((a[..., 3] > 7) & (a[..., 3] < 248)).any()
    see = 2 if partial and soft else 1 if lo < 128 else 0
    mode = P4444 if soft else P1555 if see else P565
    if soft and not partial and lo >= 248:
        mode = P565
    bits = BITS[mode]
    a = spread_colours(a)
    mip = opt["mipmaps"] and kind == 0 and w == h
    lv = levels_of(a, mip, soft)
    raw_bytes = sum(x.shape[0] * x.shape[1] * 2 for x in lv) + (6 if mip else 0)

    def raw():
        out = bytearray(6 if mip else 0)            # 1x1 is the fourth word
        for x in reversed(lv):
            ty, tx = twiddle(x.shape[1], x.shape[0])
            out += words(quantise(x[ty, tx], bits), mode).tobytes()
        return mode | (MIP if mip else 0), 0, bytes(out), dequantise(quantise(lv[0], bits), bits), 0.0

    def vq():
        blocks, where = [], []
        for n, x in enumerate(reversed(lv)):
            if x.shape[0] == 1:                     # 1x1 uses one code whose texels are all the same
                x = np.repeat(np.repeat(x, 2, 0), 2, 1)
            hh, ww = x.shape[0] // 2, x.shape[1] // 2
            b = np.stack([x[0::2, 0::2], x[1::2, 0::2], x[0::2, 1::2], x[1::2, 1::2]], 2)       # hh ww 4 rgba
            ty, tx = twiddle(ww, hh)
            blocks.append(b[ty, tx])
            where.append((ww, hh, ty, tx))
        p = np.concatenate(blocks).astype(np.float32)
        scale = np.concatenate([LUMA, [1.0 if soft else 1.5]]).astype(np.float32)
        seen = p.copy()                             # the colour of transparent texels hardly matters
        hidden = p[..., 3] == 0
        seen[..., :3] = np.where(hidden[..., None], np.rint(seen[..., :3] / 32) * 32, seen[..., :3])
        pts = np.ascontiguousarray((seen * scale).reshape(-1, 16))
        # An error shows in smooth parts more than in lively ones.
        wt = (1 + 7 * np.exp(-pts.reshape(-1, 4, 4).std(1).max(1) / 5)).astype(np.float32)
        flat = quantise(p, bits).reshape(len(p), -1)
        distinct, inverse = np.unique(flat, axis=0, return_inverse=True)
        if len(distinct) <= 256:
            book, idx = distinct.reshape(-1, 4, 4), inverse.ravel()
        else:
            step = np.tile(np.array([255 / max(1, (1 << b) - 1) if b else 0 for b in bits], np.float32) * scale, 4)
            out, ix = np.zeros((256, 16), np.float32), np.zeros(len(p), np.uint8)
            ptr = lambda v, t: v.ctypes.data_as(ctypes.POINTER(t))
            lib().vq_encode(ptr(pts, ctypes.c_float), ptr(wt, ctypes.c_float), len(p), 256, opt["rounds"], ptr(step, ctypes.c_float),
                            ptr(out, ctypes.c_float), ptr(ix, ctypes.c_uint8))
            used, idx = np.unique(ix, return_inverse=True)
            book, idx = quantise(out[used].reshape(-1, 4, 4) / scale, bits), idx.ravel()
        pad = -len(book) % 4                        # the data stays aligned to 32 bytes
        skip = 256 - len(book) - pad
        data = words(np.concatenate([book, np.repeat(book[-1:], pad, 0)]), mode).tobytes() + (idx + skip).astype(np.uint8).tobytes()
        ww, hh, ty, tx = where[-1]
        show = np.zeros((hh * 2, ww * 2, 4), np.float32)
        top = dequantise(book, bits)[idx[-ww * hh:]]
        for k, (dy, dx) in enumerate(((0, 0), (1, 0), (0, 1), (1, 1))):
            show[ty * 2 + dy, tx * 2 + dx] = top[:, k]
        d = np.abs(show - lv[0])
        vis = lv[0][..., 3] > 0
        err = float((d[..., :3] @ (LUMA ** 2 / 3))[vis].mean() + d[..., 3].mean()) if vis.any() else 0.0
        return mode | VQ | (MIP if mip else 0), skip, data, show, err

    if w * h <= opt["raw_below"]:
        r = raw()
    else:
        r = vq()
        if len(r[2]) >= raw_bytes or r[4] > opt["max_error"] * (2 if w * h == 512 * 256 else 1):
            err = r[4]
            r = (*raw()[:4], err)
    mode, skip, data, show, err = r
    data += bytes(-len(data) % 32)
    grow = w.bit_length() - 1
    return dict(w=grow, h=h.bit_length() - 1, kind=see, mode=mode, skip=skip, err=err), data, show, a


def job(a):
    key, path, kind, fmt, opt, cache, preview = a
    tag = hashlib.sha1(Path(path).read_bytes() + repr((VERSION, kind, fmt, sorted(opt.items()))).encode()).hexdigest()[:20]
    c = Path(cache) / f"{key}.{tag}"
    if not preview and c.exists():
        b = c.read_bytes()
        n = b.index(b"\n")
        return key, json.loads(b[:n]), b[n + 1:]
    e, data, show, src = encode(path, kind, fmt, opt)
    if preview:
        both = np.concatenate([src, np.rint(show).clip(0, 255).astype(np.uint8)], 1)
        Image.fromarray(both, "RGBA").save(Path(preview) / f"{key}_{e['mode']:02d}_{e['err']:.1f}.png")
    for old in Path(cache).glob(key + ".*"):
        old.unlink(missing_ok=True)
    c.write_bytes(json.dumps(e).encode() + b"\n" + data)
    return key, e, data


def shared(groups):
    """What several characters, or a character and a track, have in common goes to "race", which every race loads;
    what is there needs no second place."""
    race = set(groups.get("race", []))
    count = collections.Counter(k for p, ks in groups.items() if is_character(p) for k in ks)
    tracks = {k for p, ks in groups.items() if not is_character(p) and p not in ("race", "menu") for k in ks}
    race |= {k for k, n in count.items() if n > 1 or k in tracks}
    return {p: sorted(race if p == "race" else set(ks) if p == "menu" else set(ks) - race) for p, ks in {"race": [], **groups}.items()}


# Folder of a track's screens below BG -> its folder below Tracks, without the difficulty.
SCREENS = {"BILLYH": "bh", "CP": "cp", "FINALF": "ff", "HOTD": "hotd", "JSRF": "jsrf", "SDA": "sda", "SMB": "smb",
           "SSH": "ssh", "SMBA": "monkey_arena", "SSHA": "seasidehill_arena", "HOTDA": "hotd_arena"}


def place_screens(groups, index):
    """The maps of all tracks are large and a race shows one of them: move each from "race" to its track. The game
    takes package 0, 1 or 2 for easy, medium or hard, and the packages name their pictures (not always in order).
    The pictures of the loading screen are shown before a race has loaded its files: they belong to "menu"."""
    used = {}
    for f in sorted((B / "disc/data/BG").glob("*/MAP_BG*_[012].pkg")):
        track = SCREENS.get(f.parent.name)
        if track:
            place = track if "arena" in track else track + ("_easy", "_medium", "_hard")[int(f.stem[-1])]
            for m in re.findall(rb"BG/[\w/]+\.NSCR", f.read_bytes()):
                used.setdefault(m.decode(), set()).add(place)
    names = {p.lower(): p for p in groups}
    for k in list(groups.get("race", [])):
        n = index[k]["name"]
        to = {"menu"} if n.startswith("BG/Loading/") else used.get(n)
        if index[k]["kind"] == 2 and to:
            groups["race"].remove(k)
            for t in to:
                ks = groups.setdefault(names.get(t, t), [])
                if k not in ks:
                    ks.append(k)


def is_character(place):
    return any(p.name.lower() == place.lower() for p in (B / "disc/data/Characters").iterdir())


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--png", type=Path, default=B / "hires/png")
    p.add_argument("--out", type=Path, default=B / "hires/pack")
    p.add_argument("--place", nargs="*", help="only these files")
    p.add_argument("--no-mipmaps", action="store_true")
    p.add_argument("--raw-below", type=int, default=1024)
    p.add_argument("--max-error", type=float, default=5.0)
    p.add_argument("--rounds", type=int, default=40)
    p.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    p.add_argument("--preview", type=Path, help="write each picture beside its encoded form")
    a = p.parse_args()
    index = json.loads((a.png.parent / "index.json").read_text())
    have = {f.stem: f for f in a.png.glob("*.png")}
    gfile = a.png.parent / "groups.txt"
    groups = {}
    for line in gfile.read_text().splitlines() if gfile.exists() else ["race " + " ".join(have)]:
        place, *keys = line.split()
        groups.setdefault(place, []).extend(k for k in keys if k in have)
    place_screens(groups, index)
    groups = shared(groups)
    if a.place:
        groups = {k: v for k, v in groups.items() if k in a.place}
    opt = dict(mipmaps=not a.no_mipmaps, raw_below=a.raw_below, max_error=a.max_error, rounds=a.rounds)
    cache = a.png.parent / "cache"
    for d in (cache, a.out, *([a.preview] if a.preview else [])):
        d.mkdir(parents=True, exist_ok=True)
    lib()
    jobs = [(k, str(have[k]), index[k]["kind"], index[k]["format"], opt, str(cache), a.preview and str(a.preview)) for k in sorted({k for v in groups.values() for k in v})]
    with ProcessPoolExecutor(a.jobs) as pool:
        done = {k: (e, d) for k, e, d in pool.map(job, jobs, chunksize=8)}
    if not a.place:
        for old in a.out.glob("*.hrp"):
            old.unlink()
    for place, keys in sorted(groups.items()):
        if not keys:
            continue
        # 2D pictures first: when texture memory runs out, the end of the file is left out. By name, what a menu
        # shows together lies together.
        data, entries = bytearray(), []
        for k in sorted(keys, key=lambda k: (index[k]["kind"] == 0, index[k]["name"], k)):
            e, d = done[k]
            grow = e["w"] - (index[k]["width"].bit_length() - 1)
            if grow != e["h"] - (index[k]["height"].bit_length() - 1):
                sys.exit(f"{k}: not enlarged by the same power of two both ways")
            v = int(k, 16)
            entries.append((v, struct.pack("<4I6BH", v & 0xffffffff, v >> 32, len(data), len(d), e["w"], e["h"], grow, e["kind"], e["mode"], 0, e["skip"])))
            data += d
        head = b"HRP1" + struct.pack("<3I", len(entries), len(data), 0) + b"".join(x for _, x in sorted(entries))
        (a.out / f"{place.lower()}.hrp").write_bytes(head + bytes(-len(head) % 32) + data)
        print(f"{place}: {len(keys)} textures, {len(data) // 1024} KB, the originals "
              f"{sum(index[k]['width'] * index[k]['height'] * 2 for k in keys) // 1024} KB")
    e = [e for e, _ in done.values()]
    vq = [x["err"] for x in e if x["mode"] & VQ]
    print(f"{len(e)} textures: {len(vq)} VQ (mean error {np.mean(vq or [0]):.2f}, largest {max(vq or [0]):.2f} of 255), "
          f"{sum(not x['mode'] & VQ for x in e)} with 16 bits, {sum(x['err'] > 0 and not x['mode'] & VQ for x in e)} of them because of the error")


if __name__ == "__main__":
    main()
