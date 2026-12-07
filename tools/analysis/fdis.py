#!/usr/bin/env python3
"""Disassemble one function with relocation names (agent reading aid).

    python3 tools/analysis/fdis.py <symbol|0xADDR> [--version eur]

Prints mode/size, then each instruction; literal-pool words and call/branch
targets are annotated with the symbols.txt name from relocs.txt.
"""
from __future__ import annotations
import argparse, re, struct, sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM, CS_MODE_THUMB

ROOT = Path(__file__).resolve().parents[2]


def load(ver):
    cfg = ROOT / f"config/{ver}/arm9"
    mods = {"main": (cfg, 0x02000000, ROOT / f"extract/{ver}/arm9/arm9.bin"),
            "itcm": (cfg / "itcm", 0x01FF8000, ROOT / f"extract/{ver}/arm9/itcm.bin")}
    syms, byaddr, rel = {}, {}, {}
    for mod, (d, base, binp) in mods.items():
        for l in (d / "symbols.txt").read_text().splitlines():
            m = re.match(r"(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:(0x[0-9a-f]+)", l)
            if not m:
                continue
            a = int(m.group(4), 16)
            byaddr.setdefault(a, m.group(1))
            if m.group(2) == "function":
                mode, size = m.group(3).split(",")[:2]
                syms[m.group(1)] = (mod, a, mode, int(size.split("=")[1], 16))
        for l in (d / "relocs.txt").read_text().splitlines():
            m = re.match(r"from:(0x\w+) kind:(\S+) to:(0x\w+)(?: add:(\S+))?", l)
            if m:
                rel[int(m.group(1), 16)] = (m.group(2), int(m.group(3), 16), m.group(4))
    return mods, syms, byaddr, rel


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("fn")
    ap.add_argument("--version", default="eur")
    a = ap.parse_args()
    mods, syms, byaddr, rel = load(a.version)
    if a.fn.startswith("0x"):
        addr = int(a.fn, 16)
        name = next(n for n, s in syms.items() if s[1] == addr)
    else:
        name = a.fn
    mod, addr, mode, size = syms[name]
    _, base, binp = mods[mod]
    data = binp.read_bytes()[addr - base: addr - base + size]
    print(f"{name} {mod} 0x{addr:08x} {mode} size=0x{size:x}")

    def nm(t):
        n = byaddr.get(t) or byaddr.get(t & ~1)
        return n or f"0x{t:08x}"

    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB if mode == "thumb" else CS_MODE_ARM)
    pool = set()
    for ins in md.disasm(data, addr):
        if ins.mnemonic.startswith("ldr") and "pc" in ins.op_str and "[" in ins.op_str:
            m = re.search(r"#(-?0x[0-9a-f]+|-?\d+)", ins.op_str)
            off = int(m.group(1), 0) if m else 0
            pool.add(((ins.address + (4 if mode == "thumb" else 8)) & ~3) + off)
    off = 0
    while off < size:
        a2 = addr + off
        if a2 in pool:
            w = struct.unpack_from("<I", data, off)[0]
            r = rel.get(a2)
            note = f"  ; {r[0]} {nm(r[1])}{(' +' + r[2]) if r and r[2] else ''}" if r else ""
            print(f"  {a2:08x}: .word 0x{w:08x}{note}")
            off += 4
            continue
        step = 2 if mode == "thumb" else 4
        ins = next(md.disasm(data[off:off + 4], a2, 1), None)
        if ins is None:
            print(f"  {a2:08x}: .data {data[off:off+step].hex()}")
            off += step
            continue
        r = rel.get(a2)
        note = f"  ; {r[0]} -> {nm(r[1])}" if r else ""
        print(f"  {a2:08x}: {ins.mnemonic:8} {ins.op_str}{note}")
        off += ins.size


if __name__ == "__main__":
    main()
