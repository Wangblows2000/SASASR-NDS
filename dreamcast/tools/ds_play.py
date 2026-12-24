#!/usr/bin/env python3
"""Reference pictures: the DS original in DeSmuME (Python module py-desmume), driven by the same steps
as play.py, so that both versions can be compared.

  ds_play.py [--rom extract/baserom_sasr_eur.nds] [--out DIR] STEP [STEP ...]

Known steps: wait press down up shot shots peek until atleast mash poke pokeb copy drive save load (see play.py).
Buttons have their Dreamcast names and are translated (A is DS B, ...). Symbols come from
config/eur. A picture shows the upper screen above the lower one. save and load use DIR/N.dst.

--audio writes the sound to DIR/audio.wav (44.1 kHz; load begins a new recording) and every sound command
of the game with its frame to DIR/sound.txt."""
import argparse
import ctypes
import os
import re
import sys
from pathlib import Path

os.environ.setdefault("SDL_VIDEODRIVER", "dummy")
os.environ.setdefault("SDL_AUDIODRIVER", "dummy")
import desmume.emulator  # noqa: E402
from desmume.controls import Keys, keymask  # noqa: E402
from desmume.emulator import DeSmuME  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
BTN = dict(A="B", B="A", X="Y", Y="X", START="START", UP="UP", DOWN="DOWN", LEFT="LEFT", RIGHT="RIGHT", L="L", R="R")


def symbols():
    t = "".join(p.read_text() for p in (ROOT / "config/eur").rglob("symbols.txt"))
    return {m[1]: int(m[2], 16) for m in re.finditer(r"^(\S+) kind:\S+ .*?addr:0x(\w+)", t, re.M)}


def log_sound(e, sym, now, path):
    """Logs the calls of the sound functions with their arguments; a repeated value only once."""
    f, r, m, last = open(path, "w", buffering=1), e.memory.register_arm9, e.memory.unsigned, {}

    def word(i):
        return m.read_long(r.r13 + 4 * i)

    def setup(*_):
        d, n = r.r2, word(1)
        b = [m.read_long(d + 4 * i) for i in range(1, 5)]
        last.clear()
        f.write(f"{now()} SETUP ch {r.r0} fmt {r.r1} smp {b[0] * 3 + b[1] * 5 + b[2] * 7 + b[3] * 11 + n & 0xffffffff:08x} len {n}"
                f" loop {r.r3} vol {word(2) & 127} timer {word(4)} pan {word(5)}\n")

    def event(name, *args):
        return lambda *_: f.write(f"{now()} {name} {' '.join(f(r) for f in args)}\n")

    def value(name, key, get):
        def call(*_):
            k, v = name + (f" {r.r0:x}" if key == 0 else f" {r.r1}" if key == 1 else ""), get(r)
            if last.get(k) != v:
                last[k] = v
                f.write(f"{now()} {k} {v}\n")
        return call

    for name, call in dict(
            SND_SetupChannelPcm=setup, SND_StartTimer=event("START", lambda r: f"{r.r0:x}"), SND_StopTimer=event("STOP", lambda r: f"{r.r0:x}"),
            SND_SetChannelTimer=value("TIMER", 0, lambda r: r.r1), SND_SetChannelPan=value("PAN", 0, lambda r: r.r1),
            SND_SetChannelVolume=value("VOL", 0, lambda r: f"{r.r1 & 127}/{r.r2 & 3}"),
            NNS_SndArcPlayerStartSeq=event("SEQ", lambda r: str(r.r1)), NNS_SndPlayerStopSeq=event("SEQSTOP", lambda r: str(r.r1)),
            NNS_SndPlayerStopSeqAll=event("SEQSTOPALL", lambda r: str(r.r0)), NNS_SndPlayerSetVolume=value("SEQVOL", None, lambda r: r.r1),
            NNS_SndPlayerSetTempoRatio=value("TEMPO", None, lambda r: r.r1), NNS_SndArcInit=event("ARC", lambda r: "".join(map(chr, iter_string(m, r.r1)))),
            NNS_SndArcStrmStart=event("STRM", lambda r: str(r.r2)), NNS_SndArcStrmStop=event("STRMSTOP", lambda r: str(r.r1)),
            NNS_SndArcStrmSetChannelVolume=value("STRMVOL", 1, lambda r: r.r2)).items():
        e.memory.register_exec(sym[name], call)


def iter_string(m, a):
    while m.read_byte(a):
        yield m.read_byte(a)
        a += 1


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--rom", default=str(ROOT / "extract/baserom_sasr_eur.nds"))
    p.add_argument("--out", default=str(ROOT / "build/dc/ds"))
    p.add_argument("--audio", action="store_true")
    p.add_argument("steps", nargs="*")
    a = p.parse_args()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    e = DeSmuME()
    e.open(a.rom)
    e.volume_set(0)
    sym, mem, frame = symbols(), e.memory.unsigned, 0

    lib = ctypes.CDLL(str(Path(desmume.__file__).with_name("libdesmume.so")))

    def record():
        lib._Z7WAV_Endv()
        lib._Z9WAV_BeginPKc7WAVMode(str(out / "audio.wav").encode(), 0)

    if a.audio:
        record()
        log_sound(e, sym, lambda: frame, out / "sound.txt")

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
        elif k == "mash":
            for n in range(int(v[4]) if len(v) > 4 else 3600):
                if mem.read_long(addr(v[2])) == int(v[3], 0):
                    print("reached", v[2], "frame", frame, flush=True)
                    break
                if n % int(v[1]) in (0, 4):
                    keys(v[0], n % int(v[1]) == 0)
                run(1)
            else:
                print("TIMEOUT", v[2], "frame", frame, flush=True)
            keys(v[0], False)
        elif k == "drive":
            r = mem.read_long(sym["gRacers"] + 4 * int(v[0]))
            a_, b_ = mem.read_long(r + 0x6a0), mem.read_long(r + 0x6a4)
            e.memory.write_long(r + 0x6a0, b_)
            e.memory.write_long(r + 0x6a4, a_)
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
            if a.audio:
                record()
        else:
            sys.exit("unknown step " + s)
    if a.audio:
        lib._Z7WAV_Endv()
    print("done frame", frame)


main()
