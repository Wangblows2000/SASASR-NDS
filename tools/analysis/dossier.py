#!/usr/bin/env python3
"""Write one reading file per code segment: every function with its context and source.

    python3 tools/analysis/dossier.py [--per 130] [--out build/eur/dossier]

A segment is a run of neighbouring functions. Cuts go where the fewest calls and shared data
references cross, because the linker kept each original object file in one piece. For every
function the file gives: address, size, mode, source path, callers, callees, globals and strings
used, vtable or table slots that point at it, and hardware registers in its literal pool.
`index.json` lists the segments. Output holds game data (strings), so it stays in build/.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import json
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CFG = ROOT / "config/eur/arm9"
EX = ROOT / "extract/eur/arm9"
SYM = re.compile(r"^(\S+) kind:(\w+)(?:\((\w+)(?:,size=0x([0-9a-f]+))?[^)]*\))? addr:0x([0-9a-f]+)")
MODS = (("itcm", CFG / "itcm", EX / "itcm.bin", 0x01FF8000), ("main", CFG, EX / "arm9.bin", 0x02000000))


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--per", type=int, default=130)
    ap.add_argument("--out", type=Path, default=ROOT / "build/eur/dossier")
    args = ap.parse_args()

    funcs, datas, src, mem = [], [], {}, []
    for mod, d, binf, base in (*MODS, ("dtcm", CFG / "dtcm", EX / "dtcm.bin", 0x027E0000)):
        if not (d / "symbols.txt").exists():
            continue
        if binf.exists():
            mem.append((base, binf.read_bytes()))
        for line in (d / "symbols.txt").read_text().splitlines():
            m = SYM.match(line)
            if not m:
                continue
            a = int(m[5], 16)
            if m[2] == "function":
                funcs.append((a, int(m[4] or "0", 16), m[1], m[3], mod))
            elif m[2] in ("data", "bss"):
                datas.append((a, m[1], m[2]))
        if not (d / "delinks.txt").exists():
            continue
        for tu, body in re.findall(r"^(src/\S+):\n((?:    .*\n?)*)", (d / "delinks.txt").read_text(), re.M):
            for a, b in re.findall(r"\.(?:text|init)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)", body):
                src[int(a, 16)] = (int(b, 16), tu)
    funcs.sort()
    datas.sort()
    fstart, dstart, sstart = [f[0] for f in funcs], [x[0] for x in datas], sorted(src)

    def at(a: int, table: list, starts: list, size: bool):
        i = bisect.bisect_right(starts, a) - 1
        if i < 0 or (size and a >= table[i][0] + table[i][1]):
            return None
        return i

    def word(a: int):
        for base, blob in mem:
            if base <= a < base + len(blob) - 3:
                return struct.unpack_from("<I", blob, a - base)[0]
        return None

    def cstr(a: int):
        for base, blob in mem:
            if base <= a < base + len(blob):
                e = blob.find(b"\0", a - base)
                s = blob[a - base:e]
                if 3 <= len(s) < 160 and all(32 <= c < 127 for c in s):
                    return s.decode()
        return None

    calls, called = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter)
    uses, used, slots, fptr = (collections.defaultdict(collections.Counter) for _ in range(4))
    for mod, d, *_ in (*MODS, ("dtcm", CFG / "dtcm")):
        if not (d / "relocs.txt").exists():
            continue
        for m in re.finditer(r"^from:0x([0-9a-f]+) kind:(\S+) to:0x([0-9a-f]+)", (d / "relocs.txt").read_text(), re.M):
            fr, to = int(m[1], 16), int(m[3], 16)
            i, j = at(fr, funcs, fstart, True), at(to & ~1, funcs, fstart, True)
            if m[2] == "load":
                if j is not None:
                    if i is not None:
                        fptr[i][j] += 1
                    else:
                        k = at(fr, datas, dstart, False)
                        slots[j][f"{datas[k][1]}+0x{fr - datas[k][0]:x}" if k is not None else hex(fr)] += 1
                elif i is not None:
                    k = at(to, datas, dstart, False)
                    if k is not None:
                        uses[i][(k, to - datas[k][0])] += 1
                        used[k][i] += 1
            elif i is not None and j is not None:
                calls[i][j] += 1
                called[j][i] += 1

    # cut points: count references that cross each boundary, near ones weigh more
    n = len(funcs)
    cross = [0.0] * (n + 1)

    def span(a: int, b: int, w: float):
        lo, hi = min(a, b), max(a, b)
        if 0 < hi - lo <= 150:
            for p in range(lo + 1, hi + 1):
                cross[p] += w / (hi - lo)
    for i, c in calls.items():
        for j in c:
            span(i, j, 1)
    for k, c in used.items():
        o = sorted(c)
        if len(o) <= 40:
            for a, b in zip(o, o[1:]):
                span(a, b, 3)
    cuts, p = [0], 0
    while p < n:
        lo, hi = p + args.per * 7 // 10, p + args.per * 13 // 10
        if hi >= n:
            p = n
        else:
            force = [q for q in range(lo, hi) if funcs[q][4] != funcs[q - 1][4]]
            p = force[0] if force else min(range(lo, hi), key=lambda q: cross[q])
        cuts.append(p)

    seg_of = {}
    for s, (a, b) in enumerate(zip(cuts, cuts[1:])):
        for i in range(a, b):
            seg_of[i] = s
    args.out.mkdir(parents=True, exist_ok=True)
    for old in args.out.glob("seg*.txt"):
        old.unlink()
    index = []
    for s, (a, b) in enumerate(zip(cuts, cuts[1:])):
        out, strings, tus = [], collections.Counter(), []
        for i in range(a, b):
            ad, sz, name, mode, mod = funcs[i]
            h = [f"### {name}  {mod} 0x{ad:08x} size=0x{sz:x} {mode}"]
            k = bisect.bisect_right(sstart, ad) - 1
            tu = src[sstart[k]][1] if k >= 0 and ad < src[sstart[k]][0] else None
            h[0] += f"  {tu or 'NO SOURCE'}"

            def lst(c, tag, lim):
                items = [f"{funcs[j][2]}{'' if seg_of[j] == s else '@%d' % seg_of[j]}" + (f"x{q}" if q > 1 else "")
                         for j, q in c.most_common(lim)]
                if items:
                    h.append(f"{tag}({len(c)}): " + " ".join(items) + (" ..." if len(c) > lim else ""))
            lst(called[i], "callers", 14)
            lst(calls[i], "calls", 40)
            lst(fptr[i], "takes address of", 12)
            if slots[i]:
                h.append("in tables: " + " ".join(list(slots[i])[:8]))
            st, gl = [], []
            for (k2, off), _ in uses[i].items():
                t = cstr(datas[k2][0] + off)
                if t and datas[k2][2] == "data":
                    st.append(json.dumps(t))
                    strings[t] += 1
                else:
                    gl.append(datas[k2][1] + (f"+0x{off:x}" if off else "") + f"({len(used[k2])} users)")
            if gl:
                h.append("globals: " + " ".join(gl[:24]))
            if st:
                h.append("strings: " + " ".join(st[:30]))
            io = set()
            for q in range(ad & ~3, ad + sz, 4):
                w = word(q)
                if w and (0x04000000 <= w < 0x04001100 or 0x027FF000 <= w < 0x02800000 or 0x02FFF000 <= w < 0x03000000):
                    io.add(w)
            if io:
                h.append("hw: " + " ".join(hex(x) for x in sorted(io)))
            out.append("\n".join(h))
            if tu and tu not in tus:
                tus.append(tu)
                t = (ROOT / tu).read_text(errors="replace")
                t = re.sub(r"^// flags:.*\n", "// (has custom flags line)\n", t, flags=re.M)
                t = re.sub(r"^#include <nitro/types.h>\n|^#pragma thumb (?:on|reset)\n|^/\* templates.py.*\*/\n", "", t, flags=re.M)
                out.append("```c\n" + re.sub(r"\n{2,}", "\n", t).strip() + "\n```")
        f = args.out / f"seg{s:02d}.txt"
        f.write_text("\n".join(out) + "\n")
        index.append({"seg": s, "start": hex(funcs[a][0]), "end": hex(funcs[b - 1][0] + funcs[b - 1][1]), "functions": b - a,
                      "bytes": sum(x[1] for x in funcs[a:b]), "chars": f.stat().st_size, "strings": [t for t, _ in strings.most_common(12)]})
    (args.out / "index.json").write_text(json.dumps(index, indent=1))
    for e in index:
        print(e["seg"], e["start"], e["end"], e["functions"], e["bytes"], e["chars"], " | ".join(x[:24] for x in e["strings"][:5]))


if __name__ == "__main__":
    main()
