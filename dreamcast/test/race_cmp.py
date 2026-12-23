#!/usr/bin/env python3
"""Compare two traces (console.txt of race_dc.py, trace.txt of race_ds.py): first difference per racer and field.
  race_cmp.py TRACE_A TRACE_B
  race_cmp.py --final A B    words of GameData, RaceResults and MissionResult that differ after the race"""
import re
import sys

F = ["id", "x", "y", "z", "speed", "node", "item", "rot"]


def final(p, q):
    a, b = open(p, "rb").read(), open(q, "rb").read()
    for i in range(0, 0x180c, 4):
        x, y = int.from_bytes(a[i:i + 4], "little"), int.from_bytes(b[i:i + 4], "little")
        ptr = lambda v: 0x8c000000 <= v < 0x8d000000 or 0x2000000 <= v < 0x2400000
        if x != y and not (ptr(x) and ptr(y)):
            n, o = ("GameData", i) if i < 0x1490 else ("RaceResults", i - 0x1490) if i < 0x17f8 else ("MissionResult", i - 0x17f8)
            print(f"{n}+{o:03x}: {x:08x} / {y:08x}")
    sys.exit()


if sys.argv[1] == "--final":
    sys.argv[1:] = sys.argv[2:]
    FINAL = True
else:
    FINAL = False


def load(p):
    d = {}
    for ln in open(p, errors="replace"):
        m = re.match(r"T(\d+) (\d) (\w{8}) (\w{8} \w+ \w+ \w+)((?: \w+)*)\s*$", ln)
        if m:
            d[int(m[1])] = (m[2], m[3], m[5].split(), m[4].split())
    return d


if FINAL:
    final(sys.argv[1], sys.argv[2])
a, b = load(sys.argv[1]), load(sys.argv[2])
c = sorted(set(a) & set(b))
print(len(a), len(b), "updates,", len(c), "in both, last", c[-1] if c else "-")
seen = {}
for t in c:
    if a[t][0] != b[t][0]:
        seen.setdefault("state", (t, a[t][0], b[t][0]))
    if a[t][1] != b[t][1]:
        seen.setdefault("random", (t, a[t][1], b[t][1]))
    for i, k in enumerate(("random 2", "camera x", "camera y", "camera z")):
        if a[t][3][i] != b[t][3][i]:
            seen.setdefault(k, (t, a[t][3][i], b[t][3][i]))
    for i in range(0, min(len(a[t][2]), len(b[t][2]))):
        if i % 8 and a[t][2][i] != b[t][2][i]:
            seen.setdefault(f"racer {i // 8} {F[i % 8]}", (t, a[t][2][i], b[t][2][i]))
for k, v in sorted(seen.items(), key=lambda x: x[1][0]):
    print(f"{k}: update {v[0]}: {v[1]} / {v[2]}")
if not seen:
    print("equal")
