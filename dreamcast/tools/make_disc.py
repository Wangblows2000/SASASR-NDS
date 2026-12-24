#!/usr/bin/env python3
"""Build the disc image build/dc/gdi/sasr.gdi, or with --cdi the burnable build/dc/sasr.cdi.

--hires adds the enlarged textures that pack_textures.py has written to build/dc/hires/pack and writes
build/dc/sasr-hires.cdi, with --gdi build/dc/gdi-hires/sasr.gdi for the emulator. The usual images never hold them.

Input: build/dc/sasr.elf and the tree build/dc/disc/. Needs the KOS environment (dreamcast/env.sh)
and genisoimage. The images contain game data from the user's ROM: they are git-ignored."""
import os
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

import cdi       # START

ROOT = Path(__file__).resolve().parents[2]
B = ROOT / os.environ.get("DC_BUILD", "build/dc")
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


def file_order(tree):
    """The files in the order in which the game reads them (dreamcast/disc_order.txt): a seek of the drive takes
    longer than reading a hundred kilobytes. Lines are paths below data/ with * and ? within the names. Lines
    whose text is the same up to a * for a directory describe each such directory in turn. An exact name counts
    before a pattern, an earlier pattern before a later one; other files come at the end of their directory
    where that has a *, else behind everything."""
    lines = [x.strip() for x in open(ROOT / "dreamcast/disc_order.txt", encoding="utf-8")]
    lines = [x for x in lines if x and x[0] != "#"]
    exact, patterns, groups, last = {}, [], {}, None
    for i, x in enumerate(lines):
        folder = x.rsplit("/", 1)[0]
        head = folder.split("*")[0] if "*" in folder else None
        if head is None or head != last:
            start = i
        last = head
        if "*" in x or "?" in x:
            patterns.append((re.compile(re.escape(x).replace(r"\*", "([^/]*)").replace(r"\?", "[^/]")), "*" in folder, start, i))
            if head is not None:
                groups[folder] = re.compile(re.escape(folder).replace(r"\*", "([^/]*)") + "/.*"), start, i
        else:
            exact[x] = i

    def key(path):
        name = path.relative_to(tree / "data").as_posix().lower()
        if name in exact:
            return exact[name], "", exact[name], name
        for p, grouped, start, i in patterns:
            m = p.fullmatch(name)
            if m:
                return start, m[1] if grouped else "", i, name
        for p, start, i in groups.values():
            m = p.fullmatch(name)
            if m:
                return start, m[1], i, name
        return len(lines), "", 0, name

    return sorted((p for p in (tree / "data").rglob("*") if p.is_file()), key=key)


def iso(out, boot, ip, lba):
    """ISO 9660 with Rock Ridge and Joliet names; addresses are absolute from the start of the disc."""
    tree = B / "disc"
    shutil.copy(boot, tree / "1ST_READ.BIN")
    shutil.copy(B / "1st_read.bin", tree / "data/program.bin")  # for the restart, never scrambled
    files = [tree / "1ST_READ.BIN", *file_order(tree)]
    order = B / "disc_order.txt"
    order.write_text("".join(f"{p} {len(files) - i}\n" for i, p in enumerate(files)))
    run("genisoimage", "-quiet", "-sort", order, "-C", f"0,{lba}", "-V", "SASR", "-r", "-J", "-joliet-long", "-l", "-G", ip, "-o", out, tree)
    (tree / "1ST_READ.BIN").unlink()


def gdi(boot, ip, name="gdi"):
    d = B / name
    d.mkdir(exist_ok=True)
    # Tracks 1 and 2 are the short low-density area; the game never reads them.
    (d / "track01.iso").write_bytes(bytes(2048 * 600))
    (d / "track02.raw").write_bytes(bytes(2352 * 300))
    iso(d / "track03.iso", boot, ip, 45000)
    (d / "sasr.gdi").write_text("3\n1 0 4 2048 track01.iso 0\n2 600 0 2352 track02.raw 0\n3 45000 4 2048 track03.iso 0\n")
    return d / "sasr.gdi"


def make_cdi(raw, ip, name="sasr.cdi"):
    """For CD-R. The start-up program of the console unscrambles the first file of a CD."""
    boot, image, out = B / "1st_read.scrambled", B / "cdi.iso", B / name
    run(tool("scramble"), raw, boot)
    iso(image, boot, ip, cdi.START)
    with open(image, "ab") as f:        # empty sectors behind the data: drives read ahead
        f.write(bytes(2048 * 150))
    sectors = cdi.START + image.stat().st_size // 2048
    # The image that burning programs and consoles are known to accept comes from cdi4dc
    # (https://github.com/Kazade/img4dc). Emulators also take images whose session records are incomplete.
    run(os.environ.get("CDI4DC", "cdi4dc"), image, out)
    image.unlink()
    boot.unlink()
    size = sectors * 2048 / 1e6
    if sectors > 74 * 60 * 75:
        sys.exit(f"{out}: {sectors} sectors do not fit on a CD of 74 minutes")
    print(f"{out}: {sectors} sectors, {sectors // 75 // 60}:{sectors // 75 % 60:02} of 74:00 minutes ({size:.0f} MB)")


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
    pack = B / "disc/data/hires"
    shutil.rmtree(pack, ignore_errors=True)         # of a run that was stopped
    if "--hires" in sys.argv[1:]:
        files = sorted((B / "hires/pack").glob("*.hrp"))
        if not files:
            sys.exit("no enlarged textures: run upscale_textures.py and pack_textures.py first")
        pack.mkdir()
        try:
            for f in files:
                shutil.copy(f, pack)
            print(f"{len(files)} files with enlarged textures, {sum(f.stat().st_size for f in files) / 1e6:.1f} MB")
            if "--gdi" in sys.argv[1:]:
                print(gdi(raw, ip, "gdi-hires"))
            else:
                make_cdi(raw, ip, "sasr-hires.cdi")
        finally:
            shutil.rmtree(pack)
    elif "--cdi" in sys.argv[1:]:
        make_cdi(raw, ip)
    else:
        print(gdi(raw, ip))


if __name__ == "__main__":
    main()
