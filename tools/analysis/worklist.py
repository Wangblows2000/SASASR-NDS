#!/usr/bin/env python3
"""Write per-worker lists of unmatched functions (lead tool).

    python3 tools/analysis/worklist.py --workers w1,w2,w3 --min 0x20 --max 0x100 --per 60
Unmatched = not 100 % in build/eur/report.json and no file under src/ defining it.
Functions are taken smallest-first, then dealt round-robin in address blocks so
workers never share a function. Lists go to build/agents/<worker>.todo.
"""
import argparse, json, re
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--workers", required=True)
    ap.add_argument("--min", type=lambda x: int(x, 0), default=0)
    ap.add_argument("--max", type=lambda x: int(x, 0), default=0x100)
    ap.add_argument("--per", type=int, default=60)
    ap.add_argument("--mode", choices=["any", "thumb", "arm"], default="any")
    a = ap.parse_args()
    rep = json.loads((ROOT / "build/eur/report.json").read_text())
    done = {f["name"] for u in rep.get("units", []) for f in (u.get("functions") or [])
            if f.get("fuzzy_match_percent", 0) >= 100}
    have = {p.stem for p in (ROOT / "src").rglob("*.c")}
    taken = set()
    for t in (ROOT / "build/agents").glob("*.todo"):
        taken |= set(t.read_text().split())
    fs = []
    for cfg in (ROOT / "config/eur/arm9").rglob("symbols.txt"):
        for l in cfg.read_text().splitlines():
            m = re.match(r"(\S+) kind:function\((\w+),size=(0x\w+)\) addr:(0x\w+)", l)
            if not m:
                continue
            n, mode, sz = m.group(1), m.group(2), int(m.group(3), 16)
            if n in done or n in have or n in taken or not (a.min <= sz <= a.max):
                continue
            if a.mode != "any" and mode != a.mode:
                continue
            fs.append((int(m.group(4), 16), n))
    fs.sort()
    ws = a.workers.split(",")
    need = a.per * len(ws)
    fs = fs[:need] if len(fs) > need else fs
    chunk = max(1, len(fs) // len(ws))
    out = ROOT / "build/agents"
    out.mkdir(parents=True, exist_ok=True)
    for i, w in enumerate(ws):
        part = fs[i * chunk:(i + 1) * chunk] if i < len(ws) - 1 else fs[i * chunk:]
        (out / f"{w}.todo").write_text("\n".join(n for _, n in part) + "\n")
        print(w, len(part), part[0][1] if part else "-", part[-1][1] if part else "-")


if __name__ == "__main__":
    main()
