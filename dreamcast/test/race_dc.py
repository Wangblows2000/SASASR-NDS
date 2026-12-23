#!/usr/bin/env python3
"""Run one race in the Dreamcast build made with DC_TEST=1 and collect its trace.
  race_dc.py --out DIR [--seed N] [--updates N] [--trace N] [--stop UPDATE] [--set NAME=VALUE ...] SPEC [STEP ...]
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
           endDelay=0x28, finished=0x34, setup=0x140)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--out", required=True)
    p.add_argument("--timeout", type=int, default=280)
    p.add_argument("--set", nargs="*", default=[])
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
    f = Path(a.out)
    f.mkdir(parents=True, exist_ok=True)
    (f / "in.txt").write_text("\n".join(st))
    sys.exit(subprocess.run([sys.executable, Path(__file__).resolve().parents[1] / "tools/play.py", "--out", a.out, "--timeout", str(a.timeout),
                             "--file", f / "in.txt"]).returncode)


main()
