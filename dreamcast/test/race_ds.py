#!/usr/bin/env python3
"""Run the race of race_dc.py in the original game (py-desmume) and write the same trace.
  race_ds.py --out DIR [--rom FILE] [--seed N] [--updates MAX] [--dump UPDATE] [--shots N] SPEC"""
import argparse
import os
import re
import sys
import time
from pathlib import Path

os.environ["SDL_VIDEODRIVER"] = os.environ["SDL_AUDIODRIVER"] = "dummy"
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import race_setup
from desmume.emulator import DeSmuME

SYM = {m[1]: int(m[2], 16) for m in re.finditer(r"^(\S+) kind:\S+ addr:(0x\w+)", "".join((ROOT / "config/eur/arm9" / x).read_text() for x in ("symbols.txt", "dtcm/symbols.txt", "itcm/symbols.txt")), re.M)}


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--rom", default=str(ROOT / "extract/baserom_sasr_eur.nds"))
    p.add_argument("--out", required=True)
    p.add_argument("--seed", type=int, default=12345)
    p.add_argument("--updates", type=int, default=12000)
    p.add_argument("--dump", type=int, default=0)
    p.add_argument("--shots", type=int, default=0, help="a picture every N updates")
    p.add_argument("--autopilot", type=int, default=1)
    p.add_argument("--star", type=int, default=0, help="each racer in turn has full all-star energy for N updates")
    p.add_argument("--statics", type=int, default=0, help="write all global data to statics.bin at this update")
    p.add_argument("spec")
    a = p.parse_args()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    e = DeSmuME()
    e.open(a.rom)
    e.volume_set(0)
    m = e.memory
    rd = lambda x: m.unsigned.read_long(x)
    rb = lambda x: m.unsigned.read_byte(x)

    def seed(r):
        for i, v in enumerate((a.seed, 0, 0x6c078965, 0x5d588b65, 0x269ec3, 0)):
            m.write_long(r + 4 * i, v)

    log = open(out / "trace.txt", "w")
    st = dict(tick=-1, over=0, shot=False)

    def init(*_):
        if st["tick"] >= 0:
            return
        seed(SYM["gRandom"])
        seed(SYM["data_0211514c"])
        st["tick"] = 0
        log.write("T init\n")

    def update(*_):
        t = st["tick"]
        if t < 0:
            return
        race = rd(SYM["gRace"])
        n = rd(race + 0x774)
        rs = [rd(SYM["gRacers"] + 4 * i) for i in range(n)]
        if t == 0 and a.autopilot == 1:
            for r in rs:
                if rd(r + 0x834) == 0 and rd(r + 0x6a4):
                    c, f = rd(r + 0x6a0), rd(r + 0x6a4)
                    m.write_long(r + 0x6a0, f)
                    m.write_long(r + 0x6a4, c)
        cam = rd(race + 0x48)
        line = [f"T{t} {rd(race + 0x77c)} {rd(SYM['gRandom']):08x} {rd(SYM['data_0211514c']):08x} "
                + " ".join(f"{rd(cam + o):x}" for o in (0x28, 0x2c, 0x30))]
        for r in rs:
            h = 2166136261
            for v in m.unsigned[r + 0x9dc:r + 0x9dc + 0xc0:4]:
                h = (h ^ v) * 16777619 & 0xffffffff
            line.append(" ".join(f"{rd(r + o):x}" for o in (0x44, 4, 8, 12, 0x8c4, 0xb50, 0x938)) + f" {h:08x}")
        log.write(" ".join(line) + "\n")
        if a.dump and a.dump <= t < a.dump + 2:
            with open(out / f"dump{t - a.dump}.bin", "wb") as f:
                for i in range(8):
                    if i < n:
                        r = rs[i]
                        c = rd(r + (0x6a0 if rd(r + 0x834) else 0x6a4))
                        an, mo = rd(r + 0x764), rd(r + (0x4c + 0xc00 if m.unsigned[r + 0xc50] else 0x40))
                        mo = rd(mo + 0x10) if mo else 0
                        d = (bytes(m.unsigned[r:r + 0xc74]) + bytes(m.unsigned[c:c + 0xb4]) + bytes(m.unsigned[an:an + 0x120])
                             + (bytes(m.unsigned[mo:mo + 0xb0]) if mo else b""))
                    elif i == 7:        # the camera manager and its current camera
                        c = rd(race + 0x48)
                        d = bytes(m.unsigned[c:c + 0x100]) + bytes(m.unsigned[rd(c + 0x1c):rd(c + 0x1c) + 0x100])
                    else:
                        d = b""
                    f.write(d.ljust(0x1000, b"\0"))
        if a.statics and t == a.statics:
            with open(out / "statics.bin", "wb") as f:
                f.write(bytes(m.unsigned[0x02000000:0x02130000]))
                f.write(bytes(m.unsigned[0x01ff8000:0x02000000]))
                f.write(bytes(m.unsigned[0x027e0000:0x027e1000]))
        st["tick"] = t + 1
        if rd(race + 0x77c) == 3:
            st["over"] += 1
            if st["over"] == 60:
                with open(out / "final.bin", "wb") as f:
                    for s, k in (("gGameData", 0x1490), ("gRaceResults", 0x368), ("gMissionResult", 0x14)):
                        x = rd(SYM[s])
                        f.write(bytes(m.unsigned[x:x + k]))
        if a.shots and t % a.shots == 0:
            st["shot"] = True
        # always one update per drawn frame
        m.write_long(SYM["sLastFrameTime"], 0)
        m.write_byte(SYM["gMainLoop"], 0)

    pad = dict(fuzz=0, keys=0)
    held = [0] * 12

    def entities(*_):
        t = st["tick"]
        if t < 0:
            return
        # Effects use the same random numbers while drawing: start each update from a known state.
        x = (a.seed + t * 0x9e3779b9) & 0xffffffff
        m.write_long(SYM["gRandom"], x)
        m.write_long(SYM["gRandom"] + 4, x ^ 0x5bd1e995)
        n = rd(rd(SYM["gRace"]) + 0x774)
        if a.star and n:
            m.write_long(rd(SYM["gRacers"] + 4 * (t // a.star % n)) + 0x928, 10000)
        if a.autopilot == 1 and rd(rd(SYM["gRace"]) + 0x77c) == 1:     # closes the text before a mission
            m.write_long(rd(SYM["gPad"]), 0 if t % 32 else 1)
        if a.autopilot != 2:
            return
        if t == 0:
            pad.update(fuzz=a.seed, keys=0)
        if t % 16 == 0:
            r = pad["fuzz"] = (pad["fuzz"] * 1103515245 + 12345) & 0xffffffff
            r >>= 8
            k = pad["keys"] & 0x30 | (1 if r & 15 else 2)
            if r >> 4 & 3 != 3:
                k = k & ~0x30 | (r >> 4 & 3) << 4
            for s, w, b in ((6, 3, 0x100), (8, 3, 0x800), (10, 7, 0x400), (13, 7, 0x200), (16, 7, 0x40)):
                if r >> s & w == 0:
                    k |= b
            if r >> 16 & 7 == 1:
                k |= 0x80
            pad["keys"] = k
        g = rd(SYM["gPad"])
        for i, o in enumerate((0x00, 0x04, 0x14, 0x10, 0x28, 0x24, 0x2c, 0x30, 0x08, 0x0c, 0x18, 0x1c)):
            held[i] = held[i] + 1 if pad["keys"] >> i & 1 else 0
            m.write_long(g + o, held[i])
        if t < 170:
            m.write_long(g, t % 16 + 1)

    m.register_exec(SYM["EntityManager_Update"], entities)
    m.register_exec(SYM["Race_Init"], init)
    m.register_exec(SYM["Race_Update"], update)
    f = 0
    ready = 0
    t0 = time.time()
    while st["tick"] <= a.updates and st["over"] < 62:
        e.cycle(with_joystick=False)
        f += 1
        if not ready:
            if rd(SYM["gMainLoop"] + 0xc) == 2 and f > 200:
                ready = f
            elif f % 40 == 0:
                e.input.keypad_add_key(8)
            elif f % 40 == 4:
                e.input.keypad_rm_key(8)
        elif f == ready + 120:
            e.input.keypad_rm_key(8)
            g = rd(SYM["gGameData"]) + 0xacc
            b = race_setup.build(a.spec, SYM.get)
            for i in range(0, len(b), 4):
                m.write_long(g + i, int.from_bytes(b[i:i + 4], "little"))
            m.write_long(SYM["gMainLoop"] + 0x10, 3)
            m.write_byte(SYM["gMainLoop"] + 2, 1)
            e.screenshot().save(out / "title.png")
        if st["shot"]:
            st["shot"] = False
            e.screenshot().save(out / f"u{st['tick']:05d}.png")
        if ready and f > ready + 2000 and st["tick"] < 0:
            print("race did not start")
            break
    log.close()
    print(f"{f} frames, {st['tick']} updates in {time.time() - t0:.0f} s, over {st['over']}")


main()
