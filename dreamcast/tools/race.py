#!/usr/bin/env python3
"""Start any track with any character at once, in the Dreamcast build or in the DS original.

  race.py [options] [STEP ...]      steps of play.py that run after the race has been loaded
  --track NAME     folder of extract/.../Tracks without regard to case (SSH_easy, ...), or a number:
                   0-23 in game order, 24-26 the battle arenas. --list prints them
  --char N[,N...]  characters of all racers, the player first (0 Sonic ... 19, see CharacterId)
  --racers N       number of racers, default 6
  --type N         RaceType (0 race, 1 time trial, 16 tutorial, ...)
  --laps N  --pickup N (only this item kind)  --difficulty N  --traps 0|1
  --items 0|1      item boxes; without items both versions run the same race frame by frame for long
  --auto           racer 0 drives itself, so a whole lap can be watched
  --intro          with the flight over the track before the start
  --seed N         start of the random numbers: the same race every time
  --ds             run the original (needs py-desmume, see ds_play.py)
  --reuse          start from the emulator state that the last run left in DIR (same build only)
  --print          only print the steps, for use in other scripts
  --out DIR  --timeout SECONDS

Useful in steps: atleast:*gRace+0x7a8:N waits for frame N of the race; the countdown takes 180
frames. Without steps a picture is taken every 300 frames until 3000."""
import argparse
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
TRACKS = [(n, t, d) for t, names in (
    (0, "SSH_medium:1 SSH_Hard:2 SSH_easy:0"), (4, "CP_Medium:1 CP_easy:0 CP_Hard:2"),
    (5, "ff_easy:0 FF_medium:1 FF_hard:2"), (2, "SMB_easy:0 SMB_medium:1 SMB_hard:2"),
    (1, "BH_easy:0 BH_medium:1 BH_Hard:2"), (7, "SDA_easy:0 SDA_medium:1 SDA_hard:2"),
    (6, "HOTD_Easy:0 HOTD_Medium:1 HOTD_hard:2"), (3, "JSRF_easy:0 JSRF_medium:1 JSRF_hard:2"),
    (8, "Monkey_Arena:0"), (10, "HOTD_arena:0"), (9, "SeasideHill_arena:0"))
    for n, d in ((x.split(":")[0], int(x.split(":")[1])) for x in names.split())]


def steps(a):
    if a.track.isdigit():
        _, theme, diff = TRACKS[int(a.track)]
    else:
        theme, diff = next((t, d) for n, t, d in TRACKS if n.lower() == a.track.lower())
    g = lambda off, v: f"poke:*gGameData+{off:#x}:{v}"
    chars = [int(c) for c in a.char.split(",")]
    n = max(a.racers, len(chars))
    for c in range(20):
        if len(chars) < n and c not in chars:
            chars.append(c)
    s = ["load:9"] if a.reuse else ["until:gMainLoop+12:2", "wait:60", "save:9"]
    s += [g(0xb08, a.type), g(0xb0c, n), g(0xb10, a.laps), g(0xb14, a.difficulty), g(0xb18, a.items), g(0xb1c, a.traps),
          g(0xb20, 0), g(0xb84, 0), g(0xb88, theme), g(0xb8c, diff), g(0xb90, 0xffffffff), g(0xb94, a.pickup)]
    for i in range(n):
        s += [g(0xb24 + i * 4, 1 if i or a.auto else 0), g(0xb44 + i * 4, chars[i]), g(0xb64 + i * 4, 0)]
    s += [f"pokeb:*gGameData+0xbcf:{int(a.intro)}", f"pokeb:*gGameData+0xbd0:0"]
    s += [f"poke:gRandom:{a.seed}", "poke:gRandom+4:0"]
    s += ["poke:gMainLoop+16:3", "pokeb:gMainLoop+2:1", "until:gMainLoop+12:3", "atleast:*gRace+0x7a8:1"]
    default = [x for k in range(300, 3001, 300) for x in (f"atleast:*gRace+0x7a8:{k}", f"shot:{k:04d}")]
    return s + (a.steps or default)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--track", default="0")
    p.add_argument("--char", default="0")
    for name, value in (("racers", 6), ("type", 0), ("laps", 3), ("pickup", 0), ("difficulty", 0), ("traps", 1), ("items", 1), ("seed", 1), ("timeout", 280)):
        p.add_argument("--" + name, type=int, default=value)
    for name in ("auto", "intro", "ds", "reuse", "print", "list"):
        p.add_argument("--" + name, action="store_true")
    p.add_argument("--out", default=str(HERE.parents[1] / "build/dc/race"))
    p.add_argument("steps", nargs="*")
    a = p.parse_args()
    if a.list:
        for i, (n, t, d) in enumerate(TRACKS):
            print(i, n, "theme", t, "difficulty", d)
        return
    s = steps(a)
    if a.print:
        print(" ".join(s))
        return
    tool = [HERE / "ds_play.py", "--out", a.out] if a.ds else [HERE / "play.py", "--out", a.out, "--timeout", str(a.timeout)]
    sys.exit(subprocess.run([sys.executable, *tool, *s]).returncode)


main()
