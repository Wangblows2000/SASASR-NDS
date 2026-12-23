#!/usr/bin/env python3
"""Reference pictures: the DS original in DeSmuME (Python module py-desmume), driven by the same steps
as play.py, so that both versions can be compared.

  ds_play.py [--rom extract/baserom_sasr_eur.nds] [--out DIR] STEP [STEP ...]

Known steps: wait press down up shot shots peek until atleast poke pokeb copy save load (see play.py).
Buttons have their Dreamcast names and are translated (A is DS B, ...). Symbols come from
config/eur. A picture shows the upper screen above the lower one. save and load use DIR/N.dst."""
import argparse
import os
import re
import sys
from pathlib import Path

os.environ.setdefault("SDL_VIDEODRIVER", "dummy")
os.environ.setdefault("SDL_AUDIODRIVER", "dummy")
from desmume.controls import Keys, keymask  # noqa: E402
from desmume.emulator import DeSmuME  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
BTN = dict(A="B", B="A", X="Y", Y="X", START="START", UP="UP", DOWN="DOWN", LEFT="LEFT", RIGHT="RIGHT", L="L", R="R")


def symbols():
    t = "".join(p.read_text() for p in (ROOT / "config/eur").rglob("symbols.txt"))
    return {m[1]: int(m[2], 16) for m in re.finditer(r"^(\S+) kind:\S+ .*?addr:0x(\w+)", t, re.M)}


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--rom", default=str(ROOT / "extract/baserom_sasr_eur.nds"))
    p.add_argument("--out", default=str(ROOT / "build/dc/ds"))
    p.add_argument("steps", nargs="*")
    a = p.parse_args()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    e = DeSmuME()
    e.open(a.rom)
    e.volume_set(0)
    sym, mem, frame = symbols(), e.memory.unsigned, 0

    def addr(x):
        if x[0] == "*":
            name, _, off = x[1:].rpartition("+") if x[1] == "*" else x[1:].partition("+")
            return mem.read_long(addr(name)) + int(off or "0", 0)
        name, _, off = x.partition("+")
        return (int(name, 16) if name.startswith("0x") else sym[name]) + int(off or "0", 0)

    def run(n):
        nonlocal frame
        for _ in range(n):
            e.cycle(with_joystick=False)
            frame += 1

    def shot(name):
        e.screenshot().convert("RGB").save(out / f"{name}.png")
        print("shot", name, "frame", frame, flush=True)

    def keys(names, down):
        for n in names.upper().split("+"):
            (e.input.keypad_add_key if down else e.input.keypad_rm_key)(keymask(getattr(Keys, "KEY_" + BTN[n])))

    for s in a.steps:
        k, *v = s.split(":")
        if k == "wait":
            run(int(v[0]))
        elif k == "press":
            keys(v[0], True)
            run(int(v[1]) if len(v) > 1 else 4)
            keys(v[0], False)
            run(4)
        elif k in ("down", "up"):
            keys(v[0], k == "down")
        elif k == "shot":
            shot(v[0])
        elif k == "shots":
            for i in range(int(v[1])):
                shot(f"{v[0]}_{i:03d}")
                run(int(v[2]))
        elif k == "peek":
            at = addr(v[0])
            print("peek", v[0], "frame", f"{frame}:", *(f"{mem.read_long(at + i * 4):08x}" for i in range(int(v[1]) if len(v) > 1 else 1)), flush=True)
        elif k in ("until", "atleast"):
            want = int(v[1], 0)
            for _ in range(int(v[2]) if len(v) > 2 else 3600):
                x = mem.read_long(addr(v[0]))
                if x == want or k == "atleast" and want < x < 0x80000000:
                    print("reached", v[0], "frame", frame, flush=True)
                    break
                run(1)
            else:
                print("TIMEOUT", v[0], "frame", frame, flush=True)
        elif k == "poke":
            e.memory.write_long(addr(v[0]), int(v[1], 0))
        elif k == "pokeb":
            e.memory.write_byte(addr(v[0]), int(v[1], 0))
        elif k == "copy":
            e.memory.write_long(addr(v[0]), mem.read_long(addr(v[1])))
        elif k == "save":
            e.savestate.save_file(str(out / f"{v[0]}.dst"))
        elif k == "load":
            e.savestate.load_file(str(out / f"{v[0]}.dst"))
        else:
            sys.exit("unknown step " + s)
    print("done frame", frame)


main()
