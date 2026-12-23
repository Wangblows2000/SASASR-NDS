#!/usr/bin/env python3
"""Count the functions and code bytes that delinks.txt registers to a source file.

objdiff scores some functions below 100 % although the linked ROM is identical, so the report
undercounts. This counts registration instead; it says nothing about bytes, which the ROM SHA-1
check covers. Lists every function that has no source file, including symbols flagged `unknown`.
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2] / "config/eur/arm9"


def main() -> None:
    total: dict[str, list[int]] = {}
    missing = []
    for mod, d in (("main", ROOT), ("itcm", ROOT / "itcm")):
        ranges = []
        for tu, body in re.findall(r"^(src/\S+):\n((?:    .*\n?)*)", (d / "delinks.txt").read_text(), re.M):
            kind = "asm_fallback" if "/asm_fallback/" in tu else "asm" if "/asm/" in tu else "C"
            for a, b in re.findall(r"\.(?:text|init)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)", body):
                ranges.append((int(a, 16), int(b, 16), kind))
        for size, addr, name in (
            (int(m[2], 16), int(m[3], 16), m[1])
            for m in re.finditer(r"^(\S+) kind:function\(\w+,size=0x([0-9a-f]+)[^)]*\) addr:0x([0-9a-f]+)",
                                 (d / "symbols.txt").read_text(), re.M)
        ):
            kind = next((k for a, b, k in ranges if a <= addr < b), None)
            if kind is None:
                missing.append((mod, addr, size, name))
            for key in ("total", kind or "no source"):
                t = total.setdefault(key, [0, 0])
                t[0] += 1
                t[1] += size
    for key, (n, size) in total.items():
        print(f"{key:13} {n:6} functions {size:8} bytes")
    for mod, addr, size, name in missing:
        print(f"  no source: {mod} 0x{addr:08x} {size:6} {name}")


if __name__ == "__main__":
    main()
