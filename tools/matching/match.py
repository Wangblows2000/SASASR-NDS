#!/usr/bin/env python3
"""Compile one C file and compare every function it defines with the ROM.

    python tools/matching/match.py src/main/func_0201bf1c.c [--cc 1.2/sp3] [--flags "..."]
    python tools/matching/match.py scratch.c --promote   # add delinks TU entry on full match

Functions are looked up by name in config/<ver>/arm9/**/symbols.txt
(e.g. `func_0201bf1c`, `func_ov001_022c5c80`, or an already-renamed symbol).
Relocated fields are masked on both sides. On mismatch, prints an aligned
disassembly diff (capstone). Exit 0 only if every function matches.

`.s` sources are assembled like the build does (GNU as); besides each function,
their whole .text section must equal the ROM range the TU claims.

C++ TUs with dynamic initialisers get a compiler-generated `__sinit_<file>.cpp`
in .init and a pointer to it in .ctor. The function is checked like any other
(symbols.txt must use that name) and the .ctor word is checked too.
"""

from __future__ import annotations

import argparse
import re
import difflib
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

import capstone
import yaml
from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parents[2]
GAS_FLAGS = ["-mcpu=arm946e-s", "-meabi=gnu"]  # keep equal to the gas rule in tools/configure.py
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "matching"))
from project import modules, parse_symbols  # noqa: E402
from compiler_sweep import extract_symbol, module_bytes  # noqa: E402


def disasm(data: bytes, mask: bytes, addr: int, thumb: bool) -> list[str]:
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if thumb else capstone.CS_MODE_ARM)
    md.skipdata = True
    out = []
    for i in md.disasm(data, addr):
        off = i.address - addr
        m = mask[off:off + i.size]
        txt = f"{i.mnemonic} {i.op_str}"
        if any(b != 0xFF for b in m):
            txt = f"{i.mnemonic} <reloc>"
        out.append(f"{off:04x}: {txt}")
    return out


def module_sections(delinks: str) -> dict[str, tuple[int, int]]:
    """Section ranges from the header of a delinks.txt (the lines before the first TU)."""
    return {n: (int(a, 16), int(b, 16)) for n, a, b in
            re.findall(r"^    (\.\w+)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+) kind:", delinks, re.M)}


def ctor_entry(obj: Path) -> tuple[str, int, str] | None:
    """(symbol, section size, relocation target) of the object's .ctor section, if any."""
    with obj.open("rb") as fh:
        e = ELFFile(fh)
        secs = list(e.iter_sections())
        idx = next((i for i, s in enumerate(secs) if s.name == ".ctor" and s["sh_size"]), None)
        if idx is None:
            return None
        st = e.get_section_by_name(".symtab")
        name = next((s.name for s in st.iter_symbols()
                     if s["st_shndx"] == idx and s["st_info"]["type"] == "STT_OBJECT"), "")
        rel = [st.get_symbol(r["r_info_sym"]).name for s in secs
               if s["sh_type"] in ("SHT_REL", "SHT_RELA") and s["sh_info"] == idx
               for r in s.iter_relocations()]
        return name, secs[idx]["sh_size"], rel[0] if len(rel) == 1 else ""


def text_equal(obj: Path, module: tuple[int, bytes], addr: int) -> bool:
    """Whole .text section of an assembled object against the ROM at addr (relocations masked)."""
    with obj.open("rb") as fh:
        e = ELFFile(fh)
        idx = e.get_section_index(".text")
        data = bytearray(e.get_section(idx).data())
        want = bytearray(module[1][addr - module[0]:addr - module[0] + len(data)])
        for s in e.iter_sections():
            if s["sh_type"] in ("SHT_REL", "SHT_RELA") and s["sh_info"] == idx:
                for r in s.iter_relocations():
                    o = r["r_offset"]
                    keep = 3 if r["r_info_type"] == 1 else 4  # PC24: condition/opcode byte still counts
                    data[o:o + keep] = want[o:o + keep] = bytes(keep)
        return data == want


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("source", type=Path)
    ap.add_argument("--version", default="eur")
    ap.add_argument("--cc", help="compiler version dir under tools/mwccarm (default: compilers.yaml)")
    ap.add_argument("--flags")
    ap.add_argument("--promote", action="store_true", help="add a delinks.txt TU entry on full match")
    args = ap.parse_args()

    cc_cfg = yaml.safe_load((ROOT / f"config/{args.version}/compilers.yaml").read_text())
    cc = args.cc or cc_cfg["default"]["version"]
    flags = args.flags or " ".join(cc_cfg["default"]["flags"].split())
    head = args.source.read_text(errors="replace").splitlines()[:3]
    if not args.flags:
        for line in head:
            if line.startswith("// flags:"):
                flags = line[len("// flags:"):].strip()
    if not args.cc:  # per-file compiler: `// cc: <version dir>` within the first 3 lines
        for line in head:
            if line.startswith("// cc:"):
                cc = line[len("// cc:"):].split()[0]
    if "-Cpp_exceptions" not in flags:  # .exceptix tables do not exist in the original ROM
        flags += " -Cpp_exceptions off"
    exe = ROOT / "tools" / "mwccarm" / cc / "mwccarm.exe"
    wibo = shutil.which("wibo") or str(ROOT / "tools/bin/wibo")

    syms = {}
    for m in modules(args.version):
        for s in parse_symbols(m["symbols_path"]):
            if s["kind"] == "function":
                syms[s["name"]] = (m, s)
    mods = module_bytes(args.version)

    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "out.o"
        flist = [f for f in flags.split() if f != "-nolink"]
        is_asm = args.source.suffix == ".s"
        cmd = [wibo, str(exe), *flist, "-i", str(ROOT / "include"), "-nolink", "-c",
               str(args.source), "-o", str(obj)]
        if is_asm:
            cc = "GNU as"
            cmd = ["arm-none-eabi-as", *GAS_FLAGS, "-I", str(ROOT), str(args.source), "-o", str(obj)]
        r = subprocess.run(cmd, capture_output=True, text=True)
        msgs = "\n".join(l for l in (r.stdout + r.stderr).splitlines() if "MWCIncludes" not in l
                         and "Usage Warning" not in l)
        if r.returncode or not obj.exists():
            print(msgs)
            return 2
        with obj.open("rb") as fh:
            e = ELFFile(fh)
            in_section = {s.name: e.get_section(s["st_shndx"]).name
                          for s in e.get_section_by_name(".symtab").iter_symbols()
                          if s["st_info"]["type"] == "STT_FUNC" and isinstance(s["st_shndx"], int)
                          and not s.name.startswith("$")}
            defined = list(in_section)
        # Undefined references must name real symbols: a C++ TU calling a C
        # prototype without extern "C" (mangled name) or an unnamed runtime
        # helper still byte-matches (relocations are masked) but cannot link.
        known = set()
        for mm in modules(args.version):
            known |= {x["name"] for x in parse_symbols(mm["symbols_path"])}
        with obj.open("rb") as fh:
            undef = sorted({u.name for u in ELFFile(fh).get_section_by_name(".symtab").iter_symbols()
                            if u["st_shndx"] == "SHN_UNDEF" and u.name and not u.name.startswith("$")})
        bad_ext = [u for u in undef if u not in known and not u.startswith(("ARM9_", "__exception_table", "OVERLAY_"))]
        if bad_ext:
            print("UNDEF not in symbols.txt (missing extern \"C\"? unnamed runtime helper -> tools/analysis/name_intrinsics.py): "
                  + ", ".join(bad_ext))
        all_ok, matched = not bad_ext, []
        for name in defined:
            if name not in syms:
                print(f"?    {name}: not in symbols.txt")
                all_ok = False
                continue
            m, s = syms[name]
            base, blob = mods[m["name"]]
            want = blob[s["addr"] - base:s["addr"] - base + s["size"]]
            data, mask = extract_symbol(obj, name)
            wmask = bytearray(mask[:len(want)]) + bytearray(b"\xff" * max(0, len(want) - len(mask)))
            diff = sum(1 for i in range(min(len(data), len(want)))
                       if (data[i] & mask[i]) != (want[i] & mask[i]))
            ok = diff == 0 and len(data) == len(want)
            if ok:  # the object section must be the ROM section the address belongs to
                home = next((n for n, (a, b) in module_sections(m["delinks_path"].read_text()).items()
                             if a <= s["addr"] < b), None)
                if home != in_section[name]:
                    print(f"SECTION {name}: compiled into {in_section[name]}, 0x{s['addr']:08x} is in {home}")
                    ok = False
            all_ok &= ok
            print(f"{'OK  ' if ok else 'DIFF'} {name} ({m['name']} 0x{s['addr']:08x}, "
                  f"{len(data)}/{len(want)} bytes, {diff} differ) [{cc}]")
            if ok:
                matched.append((m, s))
            else:
                thumb = s["mode"] == "thumb"
                a = disasm(want, wmask, s["addr"], thumb)
                b = disasm(data, mask, s["addr"], thumb)
                for line in difflib.unified_diff(a, b, "target", "compiled", lineterm="", n=2):
                    print("   ", line)

        with obj.open("rb") as fh:  # unwind entries land in the linked image; the ROM's .exceptix is empty
            if any(s.name == ".exceptix" and s["sh_size"] for s in ELFFile(fh).iter_sections()):
                if any(line.startswith("// exception-table: not linked") for line in head):
                    print("NOTE .exceptix: the object has an exception table; the link drops it (tools/utilities/lcf_consts.py)")
                else:
                    print("DIFF .exceptix: the object adds an exception-table entry the ROM does not have")
                    all_ok = False
        ctor = None if is_asm else ctor_entry(obj)
        if ctor and matched:  # compiler-generated static initialiser: its .ctor pointer must be the ROM's
            cname, csize, target = ctor
            m, s = next(((m, s) for m, s in matched if s["name"] == target), (None, None))
            word = next((x for x in parse_symbols(m["symbols_path"]) if x["name"] == cname), None) if m else None
            got = None
            if word:
                base, blob = mods[m["name"]]
                got = int.from_bytes(blob[word["addr"] - base:word["addr"] - base + 4], "little")
            if csize != 4 or got is None or got != s["addr"] | (s["mode"] == "thumb"):
                print(f"DIFF .ctor {cname} -> {target}: does not match the ROM's constructor table")
                all_ok = False
            else:
                ctor = (m["name"], word["addr"])
                print(f"OK   {cname} (.ctor 0x{word['addr']:08x})")
        if is_asm and all_ok and matched:  # bytes outside the named functions are claimed too
            m, s = min(matched, key=lambda x: x[1]["addr"])
            with obj.open("rb") as fh:
                size = ELFFile(fh).get_section_by_name(".text")["sh_size"]
            asm_end = s["addr"] + size
            if not text_equal(obj, mods[m["name"]], s["addr"]):
                print(f"DIFF .text as a whole (0x{s['addr']:08x}-0x{asm_end:08x})")
                all_ok = False

    if args.promote and all_ok and matched:
        rel = args.source.resolve().relative_to(ROOT).as_posix()
        for m, s in matched:
            p = m["delinks_path"]
            t = p.read_text()
            if f"{rel}:" in t:
                print(f"already in {p.relative_to(ROOT)}")
                continue
            lo = min(x[1]["addr"] for x in matched if x[0]["name"] == m["name"])
            hi = max(x[1]["addr"] + x[1]["size"] for x in matched if x[0]["name"] == m["name"])
            if is_asm:
                hi = asm_end
            if m["name"] == "main" and lo < 0x02000800:
                print("secure area (0x02000000-0x02000800) is kept as original bytes")
                return 4
            home = {n for n, (a, b) in module_sections(t).items() if a <= lo and hi <= b}
            if len(home) != 1 or not home <= {".text", ".init"}:
                print(f"0x{lo:08x}-0x{hi:08x} is not inside one code section of {m['name']}, not promoted")
                return 4
            sec = home.pop()
            if lo % 4:
                print(f"unaligned: TU would start at 0x{lo:08x}; ALIGNALL(4) in the LCF would move it")
                return 4
            hi = (hi + 3) & ~3  # LCF uses ALIGNALL(4): TU must end on a word boundary (Thumb padding)
            import re as _re
            taken = [(int(a, 16), int(b, 16)) for a, b in
                     _re.findall(rf"^    \{sec}\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)\s*$", t, _re.M)]
            if any(a < hi and lo < b for a, b in taken):
                print(f"duplicate: 0x{lo:08x}-0x{hi:08x} already covered by another TU")
                return 3
            # `// bss: 0xA-0xB` / `// data: 0xA-0xB` in the first lines: the TU also
            # defines those objects (e.g. a global defined with `= 0`, which CW
            # references through a separate pool word from its uses).
            extra = f"    .ctor       start:0x{ctor[1]:08x} end:0x{ctor[1] + 4:08x}\n" if ctor else ""
            for line in head:
                mm = re.match(r"// (bss|data|rodata): 0x([0-9a-fA-F]+)-0x([0-9a-fA-F]+)", line)
                if mm:
                    extra += f"    .{mm.group(1):<10} start:0x{int(mm.group(2),16):08x} end:0x{int(mm.group(3),16):08x}\n"
            p.write_text(t.rstrip("\n") + f"\n\n{rel}:\n    complete\n"
                         f"    {sec:<11} start:0x{lo:08x} end:0x{hi:08x}\n" + extra)
            print(f"promoted to {p.relative_to(ROOT)}")
            break
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
