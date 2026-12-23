#!/usr/bin/env python3
"""Copy the extracted game files to build/dc/disc/data. Files whose converted form is used instead
(music, streamed cues, the movie) and files that only network play needed stay out."""
import os
import shutil
from pathlib import Path

import vmu_art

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

vmu_art.make((ROOT / "extract/baserom_sasr_eur.nds").read_bytes(), SRC / "Sprites/Items", DST)
print(n, "files copied")
