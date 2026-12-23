#!/usr/bin/env python3
"""Run one race in the Dreamcast build made with DC_TEST=1 and collect its trace.
  race_dc.py --out DIR [--trace UPDATES] [--set NAME=VALUE ...] SPEC [STEP ...]
SPEC: see race_setup.py. STEPs (of play.py) run after the start; default is to wait for the end."""
import argparse
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(1, str(Path(__file__).resolve().parents[1] / "tools"))
import play
import race_setup

OFF = dict(cmd=0, seed=4, updates=8, trace=0xc, dump=0x10, autopilot=0x14, tick=0x18, races=0x1c, stop=0x20, repeat=0x24,
           endDelay=0x28, finished=0x34, vary=0x38, star=0x3c, setup=0x140)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--out", required=True)
    p.add_argument("--timeout", type=int, default=280)
    p.add_argument("--set", nargs="*", default=[])
    p.add_argument("--trace", type=int, default=12000, help="updates to keep in DIR/trace.txt")
    p.add_argument("--load", action="store_true", help="start from emulator state 1 (made by a first run)")
    p.add_argument("spec")
    p.add_argument("steps", nargs="*")
    a = p.parse_args()
    v = dict(seed=12345, updates=8, trace=1, autopilot=1)
    v.update((k, int(x, 0)) for k, x in (s.split("=") for s in a.set))
    st = [] if a.load else ["until:gMainLoop+12:2", "wait:240", "save:1"]
    if a.load:
        st = ["wait:30", "load:1", "wait:10"]
    if a.spec.startswith("missionload="):
        st.append(f"poke:dc_test+{0x140 + 0xcc}:{a.spec[12:]}")
        cmd = 2
    else:
        for i, w in enumerate(struct.unpack("<79I", race_setup.build(a.spec, lambda n: play.symbols()[n]))):
            st.append(f"poke:dc_test+{0x140 + 4 * i}:{w}")
        cmd = 1
    for k, x in v.items():
        st.append(f"poke:dc_test+{OFF[k]}:{x & 0xffffffff}")
    st.append(f"poke:dc_test:{cmd}")
    st += a.steps or ["until:gMainLoop+12:3", "atleast:dc_test+52:60:20000", "shot:end"]
    if v["trace"]:
        st.append(f"dump:dc_test_trace:{a.trace * 280}:trace.bin")
    f = Path(a.out)
    f.mkdir(parents=True, exist_ok=True)
    for x in ("trace.bin", "trace.txt", "final.bin", "dump.bin"):
        (f / x).unlink(missing_ok=True)
    (f / "in.txt").write_text("\n".join(st))
    r = subprocess.run([sys.executable, Path(__file__).resolve().parents[1] / "tools/play.py", "--out", a.out, "--timeout", str(a.timeout),
                        "--file", f / "in.txt"]).returncode
    if v["trace"] and (f / "trace.bin").exists():
        w = struct.iter_unpack("<70I", (f / "trace.bin").read_bytes())
        with open(f / "trace.txt", "w") as o:
            for t, k in enumerate(w):
                n = k[0] >> 8
                if n == 0:
                    break
                o.write(f"T{t} {k[0] & 255} {k[1]:08x} {k[2]:08x} {k[3]:x} {k[4]:x} {k[5]:x} "
                        + " ".join(" ".join(f"{x:x}" for x in k[6 + 8 * i:13 + 8 * i]) + f" {k[13 + 8 * i]:08x}" for i in range(n)) + "\n")
    sys.exit(r)


main()
