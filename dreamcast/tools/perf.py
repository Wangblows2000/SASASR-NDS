#!/usr/bin/env python3
"""Cycles, cache misses and drawing work of each picture, from a model of the SH-4 and the PowerVR in Flycast.

  FLYCAST=.../flycast perf.py OUT STATES SLOT [--frames N] [--skip N] [--top N] [STEP ...]
  perf.py --report OUT [--top N]

STATES is the --out directory of a play.py or race.py run of this very build with a save:SLOT step. OUT gets
pm.txt (raw numbers) and console.txt; a table per function is printed. STEPs of play.py run after loading.

The emulator must have tools/flycast-timing.patch applied (keep a separate copy of it: with PM_OUT set it runs
the interpreter, about 0.1 to 0.5 pictures per second). The patch adds to Flycast what it lacks for this: 8 KB
instruction cache and 16 KB data cache with their real mapping, pairing and latencies of the instructions,
SDRAM rows and write-back buffer, store queues, DMA on the bus, and an estimate of the drawing time from the
visible triangles, their texture words and the overdraw. It is a model: no real console has confirmed it.
More switches of the patch, all in the environment:
  PM_WATCH=name=hexaddr,...  inclusive cycles of functions (perf.py fills it from --watch)
  PM_TL=1                    time line of the watched functions, vertical blanks, lists and drawing on the console
  PM_TRACE=FILE              the cache lines used, 32-bit words, bit 31 = data: input for ordering hot_functions.txt
  PM_WW=hexaddr              report each write to this word"""
import argparse
import bisect
import collections
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import play

VBLANK = 200e6 / 60
WATCH = "MainLoop_RunFrame EntityManager_Update Race_Update AudioManager_Update LocalSplit_Draw ScreenManager_Draw Display_EndFrame"


def run(a, elf):
    nm = subprocess.run([os.environ.get("KOS_NM", "/opt/toolchains/dc/sh-elf/bin/sh-elf-nm"), elf], capture_output=True, text=True, check=True).stdout
    sym = {m[2][1:] if m[2][0] == "_" else m[2]: m[1] for m in re.finditer(r"^(\w+) \w (\S+)$", nm, re.M)}
    names = [w for w in a.watch.split() if w in sym]
    data = a.out / "emu/data/flycast"
    data.mkdir(parents=True, exist_ok=True)
    for f in (a.states / "emu/data/flycast").glob("*"):
        if f.is_file():
            (data / f.name).unlink(missing_ok=True)
            os.link(f, data / f.name)
    env = dict(os.environ, PM_OUT=str(a.out / "pm.txt"), PM_FRAMES=str(a.frames), PM_SKIP=str(a.skip), PM_MARK=sym[names[0]],
               PM_WATCH=",".join(f"{w}={sym[w]}" for w in names), EMU_HOME=str(a.out / "emu"))
    lua = a.out / "steps.lua"
    steps = play.parse(["wait:2", f"load:{a.slot}", "wait:4", *a.steps, "wait:1000000"])
    lua.write_text(play.LUA.replace("STEPS", steps, 1).replace("OUT/", str(a.out) + "/", 1))
    with open(a.out / "console.txt", "wb") as con:
        subprocess.run(["timeout", str(a.timeout), str(play.ROOT / "dreamcast/tools/emu.sh"), a.image, str(lua)], stdout=con, stderr=subprocess.STDOUT, env=env, cwd=play.ROOT)
    (a.out / "elf.txt").write_text(str(elf))


def report(out, top):
    elf = (out / "elf.txt").read_text()
    nm = subprocess.run([os.environ.get("KOS_NM", "/opt/toolchains/dc/sh-elf/bin/sh-elf-nm"), elf], capture_output=True, text=True, check=True).stdout
    sym = sorted((int(m[1], 16) & 0x1fffffff, m[2][1:] if m[2][0] == "_" else m[2]) for m in re.finditer(r"^(\w+) [tTwW] (\S+)$", nm, re.M))
    start = [x for x, _ in sym]
    frames, pcs, draw = [], [], []
    for x in (out / "pm.txt").read_text().splitlines():
        {"F": frames, "P": pcs, "R": draw}.get(x[:2].strip(), []).append(x.split())
    if not frames:
        sys.exit("no picture was measured: see " + str(out / "console.txt"))
    n = len(frames)
    num = lambda f, k: int(f[f.index(k) + 1].split("/")[0])
    print(f"{n} pictures; cycles at 200 MHz, in percent of one vertical blank ({VBLANK:.0f})")
    for k in frames[0][2::2]:
        v = [num(f, k) for f in frames]
        print(f"{k:24} average {sum(v) / n:10.0f}  largest {max(v):10d}  {sum(v) / n / VBLANK * 100:6.1f} %")
    if draw:
        print("last drawing:", " ".join(draw[-1][1:]), " (isp, tsp, cyc: PowerVR cycles at 100 MHz; px, verts, tris, hdrs: opaque/punch-through/translucent)")
    per = collections.defaultdict(lambda: [0] * 5)
    for p in pcs:
        e = per[sym[bisect.bisect_right(start, int(p[1], 16)) - 1][1]]
        for i in range(5):
            e[i] += int(p[2 + i])
    print(f"{'function':40} {'cycles':>9} {'% vbl':>6} {'stall%':>6} {'insns':>8} {'I miss':>7} {'D miss':>7}")
    for s, e in sorted(per.items(), key=lambda x: -x[1][0])[:top]:
        print(f"{s[:40]:40} {e[0] / n:9.0f} {e[0] / n / VBLANK * 100:6.2f} {100 * e[1] / max(1, e[0]):6.0f} {e[2] / n:8.0f} {e[3] / n:7.0f} {e[4] / n:7.0f}")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--report", action="store_true")
    p.add_argument("--frames", type=int, default=3)
    p.add_argument("--skip", type=int, default=6, help="pictures after loading that fill the caches")
    p.add_argument("--top", type=int, default=50)
    p.add_argument("--timeout", type=int, default=280)
    p.add_argument("--watch", default=WATCH, help="functions; the first one marks the beginning of a picture")
    p.add_argument("--image", default=str(play.B / "gdi/sasr.gdi"))
    p.add_argument("out", type=Path)
    p.add_argument("states", type=Path, nargs="?")
    p.add_argument("slot", nargs="?", default="0")
    p.add_argument("steps", nargs="*")
    a = p.parse_args()
    a.out = a.out.resolve()
    if not a.report:
        if not a.states:
            p.error("STATES is missing")
        a.out.mkdir(parents=True, exist_ok=True)
        run(a, play.B / "sasr.elf")
    report(a.out, a.top)


if __name__ == "__main__":
    main()
