#!/usr/bin/env python3
"""Start every track, character and mission for a short time and report what goes wrong.

  sweep.py [--out DIR] [tracks] [missions] [split] [NAME ...]     default: tracks and missions
  NAME: t0-t26 one track, m1-m56 one mission, s0-s26 one track with two players

"split" runs all tracks with two players who both drive themselves, for 1500 frames with six pictures in one.
The lobby is opened once through the menus, which needs a memory card with a licence: --vmu FILE
(T0000_vmu_save_A1.bin of an earlier run). It ends at once when the lobby is not open, and a race with
only one view counts as a fault.

Tracks run 600 race frames with 6 racers and --auto, missions 200 frames. Every character drives at
least once as racer 0. One emulator at a time; all runs start from one emulator state, which is made
anew when the build has changed. Pictures go to DIR/NAME.png, the text of each run to DIR/NAME.txt.
Reported: crash, hang (the race does not reach the frame), wild jumps, unaligned accesses, a full heap,
other messages of the kernel, and black or empty pictures."""
import argparse
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

from PIL import Image, ImageStat

ROOT = Path(__file__).resolve().parents[2]
RACE = ROOT / "dreamcast/tools/race.py"
FAULTS = r"WILD JUMP.*|UNALIGNED.*|heap \S+ full.*|vertex list \d full.*|3D: no room for polygons.*|.*(?:panic|PANIC|[Uu]nhandled|[Aa]ssert|out of memory).*|stopped:.*|TIMEOUT.*|error .*"


def options(name):
    n = int(name[1:])
    if name[0] == "m":
        return ["--mission", str(n)], 200
    racers = 4 if name[0] == "s" else 6
    chars = ",".join(str((n + i * 3) % 20) for i in range(racers))
    if name[0] == "s":
        return ["--two", "--track", str(n), "--char", chars, "--racers", "4", "--type", "12" if n < 24 else "14"], 1500
    return ["--track", str(n), "--char", chars, "--racers", "6"], 600


LOBBY = "wait:1600 press:START wait:420 press:B wait:200 press:B wait:200 press:DOWN wait:20 press:B wait:200 press:B wait:240 shot:lobby peek:*data_027e018c+0x28 save:9"   # NetManager.link: a game with a friend is open


def open_lobby(work, vmu):
    """Leave state 9 in the lobby of the two-player game."""
    data = work / "emu/data/flycast"
    data.mkdir(parents=True, exist_ok=True)
    if vmu:
        shutil.copy(vmu, data / "T0000_vmu_save_A1.bin")
    r = subprocess.run([sys.executable, ROOT / "dreamcast/tools/play.py", "--out", work, "--timeout", "280", *LOBBY.split()],
                       capture_output=True, text=True)
    if (work / "lobby.png").exists():
        shutil.copy(work / "lobby.png", work.parent / "lobby.png")
    link = re.search(r"^peek \*data_027e018c\S* frame \d+: (\w+)", r.stdout, re.M)
    if "save 9" not in r.stdout or not link or not 0x8c000000 <= int(link[1], 16) < 0x8d000000:
        (work / "state_of").unlink(missing_ok=True)
        sys.exit(f"the lobby of the two-player game was not reached (see {work.parent / 'lobby.png'}); "
                 + (f"does {vmu} hold a licence?" if vmu else "it needs a card with a licence: --vmu FILE") + "\n" + r.stdout)


def sheet(files, to):
    """One picture, or all in three columns."""
    if len(files) == 1:
        shutil.move(files[0], to)
        return
    pics = [Image.open(f).convert("RGB") for f in files if f.exists()]
    all_ = Image.new("RGB", (3 * 640, (len(pics) + 2) // 3 * 480))
    for i, p in enumerate(pics):
        all_.paste(p, (i % 3 * 640, i // 3 * 480))
    all_.save(to)


def run(name, out, vmu=None):
    work = out / ("run2" if name[0] == "s" else "run")
    state = work / "state_of"
    build = str((ROOT / "build/dc/1st_read.bin").stat().st_mtime_ns)
    reuse = state.exists() and state.read_text() == build
    if name[0] == "s" and not reuse:
        open_lobby(work, vmu)
        state.write_text(build)
        reuse = True
    opt, frames = options(name)
    many = [f"{n}" for n in range(250, frames + 1, 250)] if name[0] == "s" else []
    drive = [x for n in many[:-1] for x in (f"atleast:*gRace+0x7a8:{n}:{frames * 3 + 600}", f"shot:at{n}")]
    cmd = [sys.executable, RACE, *opt, "--auto", "--out", work, "--timeout", "200", *(["--reuse"] if reuse else []), *drive,
           f"atleast:*gRace+0x7a8:{frames}:{frames * 3 + 600}", "shot:end", "peek:*gRace+0x7a8", "peek:dc_list_most:3"]
    if name[0] == "s":
        cmd += ["peek:dc_split", "peek:*dc_split"]
    start = time.time()
    r = subprocess.run(list(map(str, cmd)), capture_output=True, text=True)
    con = work / "console.txt"
    con = con.read_text(errors="replace") if con.exists() else ""
    text = r.stdout + r.stderr + "\n--- console\n" + con
    (out / f"{name}.txt").write_text(text)
    if not reuse and "save 9" in text:
        state.write_text(build)
    if re.search(r"^done", text, re.M):     # the emulator itself may crash while it is being closed
        text = re.sub(r"\n[^\n]*(?:SIGSEGV|Fatal error : segfault|on X server)[^\n]*", "", text)
    faults = list(dict.fromkeys(m[0].strip()[:150] for m in re.finditer(FAULTS, text)))
    if name[0] == "s":
        views = [int(v, 16) for v in re.findall(r"^peek \*?dc_split frame \d+: (\w+)", text, re.M)]
        if len(views) < 2 or not views[0] or not views[1] & 255:
            faults.append("not a race with two views")
    pic = work / "end.png"
    if not pic.exists():
        faults.append("no picture")
    else:
        s = ImageStat.Stat(Image.open(pic).convert("L"))
        if s.mean[0] < 12 or s.stddev[0] < 8:
            faults.append(f"black or empty picture (mean {s.mean[0]:.0f}, deviation {s.stddev[0]:.0f})")
        sheet([work / f"at{n}.png" for n in many[:-1]] + [pic], out / f"{name}.png")
    print(f"{name:4} {time.time() - start:4.0f} s ", "; ".join(faults) or "ok", flush=True)
    return not faults


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--out", default=str(ROOT / "build/dc/sweep"))
    p.add_argument("--vmu")
    p.add_argument("names", nargs="*", default=["tracks", "missions"])
    a = p.parse_args()
    out = Path(a.out).resolve()
    (out / "run").mkdir(parents=True, exist_ok=True)
    names = []
    for n in a.names:
        names += {"tracks": [f"t{i}" for i in range(27)], "missions": [f"m{i}" for i in range(1, 57)],
                  "split": [f"s{i}" for i in range(27)]}.get(n, [n])
    bad = [n for n in names if not run(n, out, a.vmu)]
    print(f"{len(names) - len(bad)} of {len(names)} without faults", *bad)
    sys.exit(bool(bad))


main()
