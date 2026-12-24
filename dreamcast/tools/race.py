#!/usr/bin/env python3
"""Start any track with any character at once, in the Dreamcast build or in the DS original.

  race.py [options] [STEP ...]      steps of play.py that run after the race has been loaded
  --track NAME     folder of extract/.../Tracks without regard to case (SSH_easy, ...), or a number:
                   0-23 in game order, 24-26 the battle arenas. --list prints them
  --char N[,N...]  characters of all racers, the player first (0 Sonic ... 19, see CharacterId)
  --racers N       number of racers, default 6
  --type N         RaceType (0 race, 1 time trial, 16 tutorial, ...)
  --mission N      mission 1-56 with the settings of the game's own table (track, racers, stars, ...)
  --missions       list them
  --laps N  --pickup N (only this item kind)  --difficulty N  --traps 0|1
  --items 0|1      item boxes; without items both versions run the same race frame by frame for long
  --auto           racer 0 drives itself, so a whole lap can be watched
  --two            split screen, racers 0 and 1 human, with --auto both drive themselves; at most 4 racers;
                   needs --reuse and a state 9 that was saved in the lobby of the two-player game
  --intro          with the flight over the track before the start
  --seed N         start of the random numbers: the same race every time
  --ds             run the original (needs py-desmume, see ds_play.py)
  --reuse          start from the emulator state that the last run left in DIR (same build only)
  --audio          record the sound (see play.py and ds_play.py)
  --print          only print the steps, for use in other scripts
  --out DIR  --timeout SECONDS

Useful in steps: atleast:*gRace+0x7a8:N waits for frame N of the race; the countdown takes 180
frames. Without steps a picture is taken every 300 frames until 3000."""
import argparse
import re
import struct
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


M32 = 0xffffffff


def name_hash(text):
    """Hash_Lookup2 of the game."""
    a = b = 0x9e3779b9
    c = 0x04c11db7
    k = text.encode()
    n = len(k)
    k += bytes(-n % 12 or 12) if n % 12 or not n else bytes(12)
    for i in range(0, n // 12 * 12 + 12, 12):
        x, y, z = struct.unpack_from("<3I", k, i)
        if i + 12 > n:
            z = (z << 8 & M32) + n
        a, b, c = a + x & M32, b + y & M32, c + z & M32
        for r1, r2, r3 in ((13, 8, 13), (12, 16, 5), (3, 10, 15)):
            a = (a - b - c & M32) ^ c >> r1
            b = (b - c - a & M32) ^ (a << r2 & M32)
            c = (c - a - b & M32) ^ b >> r3
    return c


class Missions:
    """FrontEndMissionParams.dat, read as RaceSetup_LoadMission does it."""
    def __init__(self):
        eur = HERE.parents[1] / "extract/eur"
        self.b = (eur / "files/FrontEnd/FrontEndMissionParams.dat").read_bytes()
        self.arm = (eur / "arm9/arm9.bin").read_bytes()
        t = (HERE.parents[1] / "config/eur/arm9/symbols.txt").read_text()
        self.sym = {m[1]: int(m[2], 16) - 0x2000000 for m in re.finditer(r"^(k\w+Keys) kind:.*addr:0x(\w+)", t, re.M)}
        self.count = struct.unpack_from("<I", self.b, 0x34)[0]

    def table(self, name):
        at, r = self.sym[name], {}
        while struct.unpack_from("<I", self.arm, at)[0]:
            k, v = struct.unpack_from("<2I", self.arm, at)
            r[k] = (v, name + f"+{at + 4 - self.sym[name]}")
            at += 8
        return r

    def row(self, n):
        at = struct.unpack_from("<I", self.b, 0x38 + (n - 1) * 4)[0]
        d = {k: v for k, _, v in struct.iter_unpack("<3I", self.b[at + 0x28:at + 0x28 + struct.unpack_from("<I", self.b, at)[0] * 12])}
        r = lambda key, default=0: d.get(key, default)
        tracks, chars = self.table("kTrackKeys"), self.table("kCharacterKeys")
        pick = r(0xdb4e6bfc, 0x942f0586)
        m = dict(type=self.table("kMissionModeKeys")[r(0x8df048f0)][0], racers=min(r(0xb9e634e1, 5), 5) + 1, laps=r(0x75257f66, 3),
                 time=r(0xf97be137) * 60, layer=r(0x912f5679), traps=int(r(0x0719a231, 0x80c03ffe) != 0x80c03ffe),
                 difficulty={0xd482b029: 1, 0x95c8e3a9: 2}.get(r(0x14cc8b74), 0), stars=[r(name_hash(f"Rank{i}")) for i in range(1, 11)],
                 endless=int(pick == 0x2ccac0ed), items=int(pick != 0x80c03ffe))
        if pick == 0x2ccac0ed:
            pick = 0xe2e7313c
        m["pickup"] = self.table("kPickupKeys").get(pick, (0,))[0]
        rivals = struct.unpack_from("<5I", self.arm, self.sym["kRivalColumnKeys"])
        m["chars"] = [chars[k][0] for k in (r(0x6fdbbe8e), *(r(k) for k in rivals)) if k in chars]
        v, m["track"] = tracks[r(0xac3cafb3)]
        m["name"] = self.arm[v - 0x2000000:self.arm.index(0, v - 0x2000000)].decode()
        return m


def steps(a):
    extra = []
    if a.mission:
        m = Missions().row(a.mission)
        a.type, a.racers, a.laps, a.difficulty, a.items, a.pickup = (m[k] for k in ("type", "racers", "laps", "difficulty", "items", "pickup"))
        a.char = ",".join(map(str, m["chars"][:a.racers]))
        a.track = m["name"]
        o = "*gGameData+"
        extra = [f"poke:{o}0xb20:{m['time']}", f"poke:{o}0xb90:{m['layer']}", f"poke:{o}0xb98:{a.mission - 1}",
                 *(f"poke:{o}{0xb9c + i * 4:#x}:{v}" for i, v in enumerate(m["stars"])), f"pokeb:{o}0xbca:{m['traps']}",
                 f"pokeb:{o}0xbd4:{m['endless']}", f"copy:{o}0xb84:{m['track']}"]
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
        s += [g(0xb24 + i * 4, 1 if i > a.two or a.auto and not a.two else 0), g(0xb44 + i * 4, chars[i]), g(0xb64 + i * 4, i if a.two else 0)]
    s += [f"pokeb:*gGameData+0xbcf:{int(a.intro)}", f"pokeb:*gGameData+0xbd0:0"]
    s += extra
    # the second generator only decides on looks (a racer's gesture, some traps, the sound of a pickup)
    s += [x for g in ("gRandom", "data_0211514c") for x in (f"poke:{g}:{a.seed}", f"poke:{g}+4:0")]
    s += ["poke:gMainLoop+16:3", "pokeb:gMainLoop+2:1", "until:gMainLoop+12:3", "atleast:*gRace+0x7a8:1"]
    if a.two and a.auto:
        s += ["drive:0", "drive:1"]
    default = [x for k in range(300, 3001, 300) for x in (f"atleast:*gRace+0x7a8:{k}", f"shot:{k:04d}")]
    return s + (a.steps or default)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--track", default="0")
    p.add_argument("--char", default="0")
    for name, value in (("racers", 6), ("type", 0), ("laps", 3), ("pickup", 0), ("difficulty", 0), ("traps", 1), ("items", 1), ("seed", 1), ("timeout", 280), ("mission", 0)):
        p.add_argument("--" + name, type=int, default=value)
    for name in ("auto", "two", "intro", "ds", "reuse", "audio", "print", "list", "missions"):
        p.add_argument("--" + name, action="store_true")
    p.add_argument("--out", default=str(HERE.parents[1] / "build/dc/race"))
    p.add_argument("steps", nargs="*")
    a = p.parse_args()
    if a.list:
        for i, (n, t, d) in enumerate(TRACKS):
            print(i, n, "theme", t, "difficulty", d)
        return
    if a.missions:
        t = Missions()
        for i in range(1, t.count + 1):
            print(i, *(f"{k}={v}" for k, v in t.row(i).items()))
        return
    s = steps(a)
    if a.print:
        print(" ".join(s))
        return
    tool = [HERE / "ds_play.py", "--out", a.out] if a.ds else [HERE / "play.py", "--out", a.out, "--timeout", str(a.timeout)]
    sys.exit(subprocess.run([sys.executable, *tool, *(["--audio"] if a.audio else []), *s]).returncode)


main()
