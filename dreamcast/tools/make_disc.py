#!/usr/bin/env python3
"""Build the disc image build/dc/sasr.gdi (and, with --cdi, a burnable build/dc/sasr.cdi).

Input: build/dc/sasr.elf and the tree build/dc/disc/. Needs the KOS environment (dreamcast/env.sh)
and genisoimage. The images contain game data from the user's ROM: they are git-ignored."""
import os
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
B = ROOT / "build/dc"
KOS = Path(os.environ.get("KOS_BASE") or sys.exit("KOS_BASE is not set: source dreamcast/env.sh"))
TITLE = "SONIC & SEGA ALL-STARS RACING"


def run(*a):
    subprocess.run([str(x) for x in a], check=True, stdout=subprocess.DEVNULL)


def tool(name):
    """Host tools of KallistiOS, built on first use."""
    exe = KOS / "utils" / name / name
    if not exe.exists():
        run("make", "-C", exe.parent)
    return exe


def iso(out, boot, ip, lba):
    """ISO 9660 with Rock Ridge and Joliet names; addresses are absolute from the start of the disc."""
    tree = B / "disc"
    shutil.copy(boot, tree / "1ST_READ.BIN")
    shutil.copy(B / "1st_read.bin", tree / "data/program.bin")  # for the restart, never scrambled
    run("genisoimage", "-quiet", "-C", f"0,{lba}", "-V", "SASR", "-r", "-J", "-joliet-long", "-l", "-G", ip, "-o", out, tree)
    (tree / "1ST_READ.BIN").unlink()


def gdi(boot, ip):
    d = B / "gdi"
    d.mkdir(exist_ok=True)
    # Tracks 1 and 2 are the short low-density area; the game never reads them.
    (d / "track01.iso").write_bytes(bytes(2048 * 600))
    (d / "track02.raw").write_bytes(bytes(2352 * 300))
    iso(d / "track03.iso", boot, ip, 45000)
    (d / "sasr.gdi").write_text("3\n1 0 4 2048 track01.iso 0\n2 600 0 2352 track02.raw 0\n3 45000 4 2048 track03.iso 0\n")
    return d / "sasr.gdi"


def main():
    (B / "disc").mkdir(parents=True, exist_ok=True)
    raw = B / "1st_read.bin"
    run(os.environ["KOS_OBJCOPY"], "-R", ".stack", "-O", "binary", B / "sasr.elf", raw)
    cfg = B / "ip.txt"
    cfg.write_text(f"""Hardware ID   : SEGA SEGAKATANA
Maker ID      : SEGA ENTERPRISES
Device Info   : 0000 CD-ROM1/1
Area Symbols  : JUE
Peripherals   : E000F10
Product No    : T0000
Version       : V1.000
Release Date  : 20261223
Boot Filename : 1ST_READ.BIN
SW Maker Name : HOMEBREW
Game Title    : {TITLE}
""")
    ip = B / "IP.BIN"
    run(tool("makeip"), "-f", cfg, ip) if not ip.exists() else None
    print(gdi(raw, ip))


if __name__ == "__main__":
    main()
