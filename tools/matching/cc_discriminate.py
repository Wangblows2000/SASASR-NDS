#!/usr/bin/env python3
"""Compiler identification from matched TUs.

Re-runs match.py on a sample of already-matching source files with every
installed compiler version and reports how many pass under each. A version
that fails files the default passes is ruled out for that code.

    python3 tools/matching/cc_discriminate.py [--glob 'src/auto/*.c'] [--n 60] [-j 4]
Writes build/eur/reports/cc_discriminate.json.
"""
from __future__ import annotations
import argparse, json, random, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def versions() -> list[str]:
    base = ROOT / "tools/mwccarm"
    return sorted(str(p.parent.relative_to(base)) for p in base.glob("*/*/mwccarm.exe"))


def ok(f: Path, cc: str) -> bool:
    r = subprocess.run([sys.executable, str(ROOT / "tools/matching/match.py"), str(f), "--cc", cc],
                       capture_output=True, text=True)
    return r.returncode == 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--glob", default="src/auto/*.c")
    ap.add_argument("--n", type=int, default=60)
    ap.add_argument("-j", type=int, default=4)
    ap.add_argument("--only-nonleaf", action="store_true", default=True)
    a = ap.parse_args()
    files = sorted(ROOT.glob(a.glob))
    if a.only_nonleaf:  # calls make prologue/epilogue and scheduling differ between versions
        files = [f for f in files if "(" in f.read_text().split("{", 1)[-1]]
    random.Random(0).shuffle(files)
    files = files[: a.n]
    res = {}
    with ThreadPoolExecutor(a.j) as ex:
        for cc in versions():
            res[cc] = sum(ex.map(lambda f: ok(f, cc), files))
            print(f"{cc:12} {res[cc]}/{len(files)}", flush=True)
    out = ROOT / "build/eur/reports/cc_discriminate.json"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps({"files": [str(f.relative_to(ROOT)) for f in files], "pass": res}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
