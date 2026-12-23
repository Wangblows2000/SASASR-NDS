#!/usr/bin/env python3
"""Run the game with breakpoints: break.py [--skip N] [--count N] SYMBOL|0xADDR ... -- STEP [STEP ...]
STEPs are those of play.py. --stack ADDR looks for return addresses from ADDR on instead of from r15. At each hit the registers and the call stack are printed. A breakpoint on
"start" catches jumps into the program's entry, on "arch_panic" or "OS_Terminate" fatal errors."""
import os
import re
import socket
import subprocess
import sys
import time
from pathlib import Path

import play

PORT = 20000 + os.getpid() % 20000


class Gdb:
    def __init__(self):
        for _ in range(100):
            try:
                self.s = socket.create_connection(("127.0.0.1", PORT), 5)
                break
            except OSError:
                time.sleep(0.1)
        self.buf = b""

    def send(self, t):
        self.s.sendall(b"$" + t.encode() + b"#%02x" % (sum(t.encode()) & 255))

    def recv(self, timeout):
        end = time.time() + timeout
        while True:
            m = re.search(rb"\$([^#]*)#..", self.buf)
            if m:
                self.buf = self.buf[m.end():]
                self.s.sendall(b"+")
                return re.sub(r"(.)\*(.)", lambda x: x[1] * (ord(x[2]) - 28), m[1].decode("latin-1"), flags=re.S)
            left = end - time.time()
            if left <= 0:
                return None
            self.s.settimeout(left)
            try:
                d = self.s.recv(65536)
            except TimeoutError:
                return None
            if not d:
                return None
            self.buf += d

    def cmd(self, t):
        self.send(t)
        return self.recv(10)

    def words(self, a, n):
        r = bytes.fromhex(self.cmd(f"m{a:x},{n * 4:x}") or "")
        return [int.from_bytes(r[i:i + 4], "little") for i in range(0, len(r), 4)]


def main():
    a = sys.argv[1:]
    k = a.index("--")
    opt, steps = a[:k], a[k + 1:]
    skip = count = 0
    if "--skip" in opt:
        i = opt.index("--skip"); skip = int(opt[i + 1]); del opt[i:i + 2]
    if "--count" in opt:
        i = opt.index("--count"); count = int(opt[i + 1]); del opt[i:i + 2]
    at = None
    if "--stack" in opt:
        i = opt.index("--stack"); at = int(opt[i + 1], 16); del opt[i:i + 2]
    sym = play.symbols()
    out = Path(os.environ.get("PLAY_OUT", play.B / "play"))
    p = subprocess.Popen([sys.executable, Path(__file__).with_name("play.py"), "--out", out, "--timeout", "100", *steps],
                         env=dict(os.environ, EMU_GDB=str(PORT)), stdout=subprocess.DEVNULL)
    time.sleep(2)
    g = Gdb()
    try:
        g.cmd("?")
        for b in opt:
            print(b, g.cmd(f"Z0,{int(b, 16) if b.startswith('0x') else sym[b]:x},2"))
        g.send("c")
        for hit in range(skip + (count or 1)):
            if g.recv(90) is None:
                print("not reached")
                break
            while g.recv(0.2) is not None:  # the emulator reports a hit more than once
                pass
            if hit >= skip:
                raw = bytes.fromhex(g.cmd("g"))
                r = [int.from_bytes(raw[i:i + 4], "little") for i in range(0, 23 * 4, 4)]
                sp = at or r[15]
                print(" ".join(f"r{i}={r[i]:08x}" for i in range(16)))
                txt = f"thread {'0' * 64} 2 0 {r[16]:x} {r[17]:x} {sp:x}\nstack " + " ".join(f"{w:08x}" for i in range(8) for w in g.words(sp + i * 256, 64))
                print("\n".join(play.stacks(txt).splitlines()[:60]), flush=True)
            pc = int.from_bytes(bytes.fromhex(g.cmd("p10")), "little")
            here = f"z0,{pc:x},2"
            g.cmd(here)
            g.cmd("s")
            g.cmd("Z" + here[1:])
            g.send("c")
    finally:
        p.terminate()  # play.py stops its emulator
        p.wait()


main()
