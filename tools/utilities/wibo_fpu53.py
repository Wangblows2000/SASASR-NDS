#!/usr/bin/env python3
"""Make wibo start with the x87 precision Windows uses (Linux only, idempotent).

mwccarm decides with an x87 comparison (`density >= 0.4`) whether a group of switch
cases becomes a jump table. Windows starts processes with 53-bit x87 precision, Linux
with 64-bit, so at a density of exactly 0.4 (e.g. 12/30) mwccarm under plain wibo splits
a table that the original build kept whole. This moves tools/bin/wibo to
tools/bin/wibo-bin and puts a wrapper in its place that preloads a one-line library
setting the x87 control word to the Windows default (0x027f). Needs a C compiler.
"""
import os
import shutil
import subprocess
import sys
from pathlib import Path

BIN = Path(__file__).resolve().parents[2] / "tools" / "bin"
SOURCE = ("__attribute__((constructor)) static void fpu53(void)"
          "{ unsigned short cw = 0x027f; __asm__ volatile(\"fldcw %0\" : : \"m\"(cw)); }\n")
WRAPPER = '#!/bin/sh\nd=$(dirname "$(readlink -f "$0")")\nLD_PRELOAD="$d/fpu53.so" exec "$d/wibo-bin" "$@"\n'


def install() -> bool:
    wibo, real, lib = BIN / "wibo", BIN / "wibo-bin", BIN / "fpu53.so"
    if sys.platform != "linux" or not wibo.exists():
        return False
    if wibo.read_bytes()[:4] == b"\x7fELF":
        cc = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")
        if not cc:
            print("warning: no C compiler; wibo keeps 64-bit x87 precision and one switch "
                  "table (func_020e2334) will not match", file=sys.stderr)
            return False
        subprocess.run([cc, "-shared", "-fPIC", "-O2", "-x", "c", "-", "-o", str(lib)],
                       input=SOURCE, text=True, check=True)
        shutil.copy2(wibo, real)
        tmp = BIN / "wibo.tmp"
        tmp.write_text(WRAPPER)
        tmp.chmod(0o755)
        os.replace(tmp, wibo)
    return True


if __name__ == "__main__":
    sys.exit(0 if install() else 1)
