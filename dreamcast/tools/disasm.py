#!/usr/bin/env python3
"""Disassemble original ARM/Thumb functions from the user's ROM: disasm.py NAME [NAME ...]"""
import re
import sys
from pathlib import Path

import capstone

ROOT = Path(__file__).resolve().parents[2]
A9 = ROOT / "extract/eur/arm9"
sym, fn, rel = {}, {}, {}
for m, img, base in (("", "arm9.bin", 0x02000000), ("itcm", "itcm.bin", 0x01FF8000), ("dtcm", None, 0)):
    d = ROOT / "config/eur/arm9" / m
    for n, k, attr, a in re.findall(r"^(\S+) kind:(\w+)(\S*) addr:0x([0-9a-f]+)", (d / "symbols.txt").read_text(), re.M):
        sym.setdefault(int(a, 16), n)
        if k == "function":
            fn[n] = (int(a, 16), int(re.search(r"size=0x([0-9a-f]+)", attr)[1], 16), "thumb" in attr, img, base)
    for f, k, t in re.findall(r"^from:0x([0-9a-f]+) kind:(\w+) to:0x([0-9a-f]+)", (d / "relocs.txt").read_text(), re.M):
        rel[int(f, 16)] = (k, int(t, 16))
for n in sys.argv[1:]:
    a, size, th, img, base = fn[n]
    code = (A9 / img).read_bytes()[a - base:a - base + size]
    cs = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if th else capstone.CS_MODE_ARM)
    cs.skipdata = True
    print(f"{n}: {a:#x} size {size:#x} {'thumb' if th else 'arm'}")
    for i in cs.disasm(code, a):
        x = ""
        if i.address in rel:
            x = sym.get(rel[i.address][1] & ~1) or sym.get(rel[i.address][1]) or hex(rel[i.address][1])
        p = re.search(r"\[pc(?:, #(0x[0-9a-f]+|\d+))?\]", i.op_str)
        if p:
            l = ((i.address + (4 if th else 8)) & ~3) + int(p[1] or "0", 0)
            v = int.from_bytes(code[l - a:l - a + 4], "little")
            x = sym.get(rel[l][1] & ~1) or sym.get(rel[l][1], hex(rel[l][1])) if l in rel else hex(v)
        print(f"  {i.address:08x} {i.mnemonic:8} {i.op_str:32} {'; ' + x if x else ''}")
