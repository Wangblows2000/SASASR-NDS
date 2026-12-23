#!/usr/bin/env python3
"""Copy the extracted game files to build/dc/disc/data. Files whose converted form is used instead
(music, streamed cues, the movie) and files that only network play needed stay out."""
import os
import shutil
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC, DST = ROOT / "extract/eur/files", ROOT / "build/dc/disc/data"
SKIP_DIRS = ("mb/", "dwc/", "Sprites/Multiboot/")
SKIP_ENDS = (".sdat", ".dss", ".mods")

n = 0
for d, _, files in os.walk(SRC):
    for f in files:
        s = Path(d, f)
        r = s.relative_to(SRC).as_posix()
        t = DST / r
        if r.startswith(SKIP_DIRS) or r.endswith(SKIP_ENDS):
            t.unlink(missing_ok=True)
            continue
        a = s.stat()
        if t.exists() and t.stat().st_mtime_ns >= a.st_mtime_ns:
            continue  # already there, possibly patched by patch_ui.py
        t.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(s, t)
        n += 1


def vmu_icon(rom):
    """The picture of the console's menu (32 x 32, 16 colours) as icon of the save file: palette in
    ARGB4444, then rows of two pixels per byte, the left one in the high half."""
    b = struct.unpack_from("<I", rom, 0x68)[0]
    pal = [(c & 31) >> 1 << 8 | (c >> 5 & 31) >> 1 << 4 | (c >> 10 & 31) >> 1 | 0xF000
           for c in struct.unpack_from("<16H", rom, b + 0x220)]
    out = bytearray(512)
    for i in range(1024):
        x, y = i % 32, i // 32
        v = rom[b + 0x20 + (y // 8 * 4 + x // 8) * 32 + y % 8 * 4 + x % 8 // 2] >> (x & 1) * 4 & 15
        out[i // 2] |= v if x & 1 else v << 4
    return struct.pack("<16H", 0, *pal[1:]) + out


(DST / "vmu_icon.bin").write_bytes(vmu_icon((ROOT / "extract/baserom_sasr_eur.nds").read_bytes()))
print(n, "files copied")
