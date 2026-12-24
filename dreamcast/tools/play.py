#!/usr/bin/env python3
"""Scripted run of the Dreamcast build in Flycast (HLE BIOS, full framebuffer emulation).

  play.py [--image build/dc/gdi/sasr.gdi] [--out DIR] [--timeout SECONDS] STEP [STEP ...]
  play.py --file STEPS.txt

Steps run in order; frames are counted in Dreamcast vblanks:
  wait:N                 let N frames pass
  press:BTN[:N[:PLAYER]] hold a button (A B X Y START UP DOWN LEFT RIGHT L R, several with +) N frames
                         (default 4), then let go and wait 4 frames
  down:BTN[:PLAYER]      press and keep holding        up:BTN[:PLAYER]   let go
  stick:X:Y[:PLAYER]     analogue stick, -128..127
  shot:NAME              write NAME.png from the displayed framebuffer in video memory
  shots:NAME:COUNT:EVERY series of pictures
  peek:SYMBOL[+OFF][:N]  print N words of memory (name from the ELF, or 0x address)
                         *SYMBOL+OFF: OFF bytes into the object that the pointer SYMBOL points to (all steps);
                         **SYMBOL+OFF+OFF2: one pointer further
  until:SYMBOL[+OFF]:VALUE[:MAX]  wait until the word has this value, at most MAX frames (default 3600)
  pad:PORT:on|off        plug a controller into port 1..4 or pull it out
  slot:PORT:SLOT:WHAT    put vmu, rumble or none into slot 1 or 2 of a controller
  disc:open  disc:close  open the disc lid; put the same disc in again
  mash:BTN:EVERY:SYMBOL[+OFF]:VALUE[:MAX]  press the button for 4 of EVERY frames until the word has this value
  dump:SYMBOL[+OFF]:N:NAME  write N bytes of memory to NAME.bin
  atleast:SYMBOL[+OFF]:VALUE[:MAX]  the same for a counter that may step over the value
  poke:SYMBOL[+OFF]:VALUE    pokeb:SYMBOL[+OFF]:VALUE   write a word or a byte
  copy:TO:FROM           copy one word of memory
  drive:N                exchange the controller of racer N for the one that drives a human after the finish: the car
                         drives itself but stays that of a player; once more gives it back
  save:N  load:N         emulator state 0..9 in DIR/emu; only valid for the same build of the game
  threads                print every thread with its call stack (guessed from return addresses)
The serial console of the game goes to DIR/console.txt.
--audio records the sound output to DIR/audio.wav; frame F of steps.txt is at about F / 59.94 seconds
after the start; save and load begin a new recording. Blocks of silence that the recorder put in are cut out and counted."""
import argparse
import bisect
import os
import re
import signal
import subprocess
import sys
import time
import wave
import zlib
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
B = ROOT / os.environ.get("DC_BUILD", "build/dc")
BTN = dict(A=4, B=2, X=0x400, Y=0x200, START=8, UP=0x10, DOWN=0x20, LEFT=0x40, RIGHT=0x80)

LUA = r"""
local steps = STEPS
local out = "OUT/"
local mem, inp = flycast.memory, flycast.input
local i, waitn, frame, seq = 1, 0, 0, nil
local log = io.open(out .. "steps.txt", "w")
local function say(s) log:write(s, "\n") log:flush() end
-- Flycast keeps the axes in 16 bits and gives the pad the upper 8.
local function buttons(p, b, down)
  if b & 0x10000 ~= 0 then inp.setAxis(p, 5, down and 0xffff or 0) end
  if b & 0x20000 ~= 0 then inp.setAxis(p, 6, down and 0xffff or 0) end
  b = b & 0xffff
  if b ~= 0 then if down then inp.pressButtons(p, b) else inp.releaseButtons(p, b) end end
end
local function shot(name)
  local ctrl, sof, size = mem.read32(0xa05f8044), mem.read32(0xa05f8050), mem.read32(0xa05f805c)
  local depth = (ctrl >> 2) & 3
  local words, lines, mod = (size & 0x3ff) + 1, ((size >> 10) & 0x3ff) + 1, ((size >> 20) & 0x3ff)
  local f = io.open(out .. name .. ".raw", "wb")
  f:write(string.pack("<I4I4I4", depth, words, lines))
  local a, t = 0xa5000000 + (sof & 0x7ffffc), {}
  for y = 1, lines do
    for x = 1, words do t[x] = string.pack("<I4", mem.read32(a)) a = a + 4 end
    f:write(table.concat(t, "", 1, words))
    a = a + (mod - 1) * 4
  end
  f:close()
  say("shot " .. name .. " frame " .. frame)
end
-- An address is a number, or {pointer, offset}.
local function at(a)
  if type(a) == "table" then return mem.read32(at(a[1])) + a[2] end return a end
local function vblank()
  frame = frame + 1
  while true do
    if waitn > 0 then waitn = waitn - 1 return end
    if seq then
      if seq.n < seq.count then shot(string.format("%s_%03d", seq.name, seq.n)) seq.n = seq.n + 1 waitn = seq.every - 1
      else seq = nil end
    else
      local s = steps[i]
      if not s then return end
      local k = s[1]
      if k == "wait" then waitn = s[2] i = i + 1
      elseif k == "btn" then buttons(s[2], s[3], s[4]) i = i + 1
      elseif k == "stick" then inp.setAxis(s[2], 1, s[3] * 256) inp.setAxis(s[2], 2, s[4] * 256) i = i + 1
      elseif k == "shot" then shot(s[2]) i = i + 1
      elseif k == "shots" then seq = { name = s[2], count = s[3], every = s[4], n = 0 } i = i + 1
      elseif k == "peek" then
        local t, a = {}, at(s[3])
        for j = 0, s[4] - 1 do t[#t + 1] = string.format("%08x", mem.read32(a + j * 4)) end
        say(string.format("peek %s frame %d: %s", s[2], frame, table.concat(t, " "))) i = i + 1
      elseif k == "threads" then
        local t, n = mem.read32(s[2]), 0
        while t ~= 0 and n < 24 do
          local sp, w = mem.read32(t + 0xa0 + 60), {}
          for j = 0, 7 do w[#w + 1] = string.format("%08x", mem.read32(t + 0x150 + j * 4)) end
          say(string.format("thread %s %d %08x %08x %08x %08x", table.concat(w), mem.read32(t + 0x128), t, mem.read32(t), mem.read32(t + 4), sp))
          w = {}
          for j = 0, 511 do local a = sp + j * 4 if a >= 0x8c000000 and a < 0x8d000000 then w[#w + 1] = string.format("%08x", mem.read32(a)) end end
          say("stack " .. table.concat(w, " "))
          t, n = mem.read32(t + 0x100), n + 1
        end
        i = i + 1
      elseif k == "save" or k == "load" then
        i = i + 1 waitn = 2
        if k == "save" then flycast.emulator.saveState(s[2]) else flycast.emulator.loadState(s[2]) end
        say(k .. " " .. s[2] .. " frame " .. frame)
        return
      elseif k == "pad" then flycast.config.maple.setDeviceType(s[2], s[3]) say("pad " .. s[2] .. " " .. s[3] .. " frame " .. frame) i = i + 1
      elseif k == "slot" then flycast.config.maple.setSubDeviceType(s[2], s[3], s[4]) say("slot " .. s[2] .. " " .. s[3] .. " " .. s[4] .. " frame " .. frame) i = i + 1
      elseif k == "disc" then
        i = i + 1 waitn = 2
        if s[2] == "open" then flycast.emulator.openGdrom() else flycast.emulator.insertGdrom("IMAGE") end
        say("disc " .. s[2] .. " frame " .. frame)
        return
      elseif k == "dump" then
        local f = io.open(out .. s[4] .. ".bin", "wb")
        local b, n = at(s[2]), s[3]
        local words = b % 4 == 0 and n - n % 4 or 0
        for j = 0, words - 1, 4 do f:write(string.pack("<I4", mem.read32(b + j))) end
        for j = words, n - 1 do f:write(string.char(mem.read8(b + j))) end
        f:close() i = i + 1
      elseif k == "poke" then mem.write32(at(s[2]), s[3]) i = i + 1
      elseif k == "pokeb" then mem.write8(at(s[2]), s[3]) i = i + 1
      elseif k == "copy" then mem.write32(at(s[2]), mem.read32(at(s[3]))) i = i + 1
      elseif k == "drive" then
        local r = mem.read32(s[2])
        local a, b = mem.read32(r + 0x6a0), mem.read32(r + 0x6a4)
        mem.write32(r + 0x6a0, b) mem.write32(r + 0x6a4, a) i = i + 1
      elseif k == "mash" then
        s.n = (s.n or 0) + 1
        local t, v = s.n % s[4], mem.read32(at(s[6]))
        if v == s[7] or s.n > s[8] then
          buttons(1, s[3], false)
          say((v == s[7] and "reached " or "TIMEOUT ") .. s[5] .. " frame " .. frame) i = i + 1
        else
          if t == 0 then buttons(1, s[3], true) elseif t == 4 then buttons(1, s[3], false) end
          return
        end
      elseif k == "until" or k == "atleast" then
        s.n = (s.n or 0) + 1
        local v = mem.read32(at(s[3]))
        if v == s[4] or (k == "atleast" and v > s[4] and v < 0x80000000) then say("reached " .. s[2] .. " frame " .. frame) i = i + 1
        elseif s.n > s[5] then say("TIMEOUT " .. s[2] .. " frame " .. frame) i = i + 1
        else return end
      elseif k == "done" then say("done frame " .. frame) log:close() i = i + 1 return end
    end
  end
end
flycast_callbacks = { vblank = function()
  local ok, e = pcall(vblank)
  if not ok then say("error " .. tostring(e)) steps = {} end
end }
"""


def symbols():
    nm = next((p for p in (os.environ.get("KOS_NM"), "/opt/toolchains/dc/sh-elf/bin/sh-elf-nm") if p and os.path.exists(p)), "nm")
    t = subprocess.run([nm, B / "sasr.elf"], capture_output=True, text=True).stdout
    return {m[2].removeprefix("_"): int(m[1], 16) for m in re.finditer(r"^(\w+) \w (\S+)$", t, re.M)}


def stacks(text):
    """Turn the raw 'thread' and 'stack' lines into names."""
    elf = (B / "sasr.elf").read_bytes()
    sym = sorted((v, k) for k, v in symbols().items() if 0x8c010000 <= v < 0x8d000000)
    keys = [v for v, _ in sym]
    phoff, phn = struct.unpack_from("<I", elf, 28)[0], struct.unpack_from("<H", elf, 44)[0]
    seg = [struct.unpack_from("<8I", elf, phoff + i * 32) for i in range(phn)]
    end = symbols().get("etext", 0x8d000000)

    def code(a):
        for _, off, va, _, fs, _, _, _ in seg:
            if va <= a < va + fs - 1:
                return struct.unpack_from("<H", elf, off + a - va)[0]
        return 0

    def name(a):
        i = bisect.bisect_right(keys, a) - 1
        return f"{sym[i][1]}+{a - keys[i]:#x}" if i >= 0 else hex(a)

    out = []
    for ln in text.splitlines():
        w = ln.split()
        if ln.startswith("thread "):
            label = b"".join(struct.pack("<I", int(w[1][i:i + 8], 16)) for i in range(0, 64, 8)).split(b"\0")[0].decode("latin-1")
            out.append(f"thread {label} state {w[2]} pc {name(int(w[4], 16))} pr {name(int(w[5], 16))}")
        elif ln.startswith("stack "):
            for x in w[1:]:
                a = int(x, 16)
                if 0x8c010000 <= a < end and not a & 1 and (code(a - 4) & 0xf0ff == 0x400b or code(a - 4) & 0xf000 == 0xb000 or code(a - 4) & 0xf0ff == 0x0003):
                    out.append("    " + name(a))
        else:
            out.append(ln)
    return "\n".join(out)


def where(a):
    """Name of the function that holds a code address."""
    sym = sorted((v, k) for k, v in symbols().items() if 0x8c010000 <= v < 0x8d000000)
    i = bisect.bisect_right(sym, (a, "\x7f")) - 1
    return f"{sym[i][1]}+{a - sym[i][0]:#x}" if i >= 0 else hex(a)


def bits(names):
    v = 0
    for n in names.upper().split("+"):
        v |= {"L": 0x10000, "R": 0x20000}.get(n) or BTN[n]
    return v


def parse(steps):
    sym = None
    o = []

    def addr(e):
        nonlocal sym
        if e[0] == "*":
            name, _, off = e[1:].rpartition("+") if e[1] == "*" else e[1:].partition("+")
            return "{%s,%d}" % (addr(name), int(off or "0", 0))
        name, _, off = e.partition("+")
        if name.startswith("0x"):
            a = int(name, 16)
        else:
            sym = sym or symbols()
            a = sym[name]
        return a + int(off or "0", 0)

    q = lambda s: '"' + s + '"'
    for s in steps:
        k, *a = s.split(":")
        if k == "wait":
            o.append(["wait", a[0]])
        elif k == "press":
            p = a[2] if len(a) > 2 else "1"
            o += [["btn", p, bits(a[0]), "true"], ["wait", a[1] if len(a) > 1 else 4], ["btn", p, bits(a[0]), "false"], ["wait", 4]]
        elif k in ("down", "up"):
            o.append(["btn", a[1] if len(a) > 1 else 1, bits(a[0]), "true" if k == "down" else "false"])
        elif k == "stick":
            o.append(["stick", a[2] if len(a) > 2 else 1, a[0], a[1]])
        elif k == "shot":
            o.append(["shot", q(a[0])])
        elif k == "shots":
            o.append(["shots", q(a[0]), a[1], a[2]])
        elif k == "peek":
            o.append(["peek", q(a[0]), addr(a[0]), a[1] if len(a) > 1 else 1])
        elif k == "threads":
            o.append(["threads", addr("thd_list")])
        elif k in ("save", "load"):
            o.append([k, int(a[0])])
        elif k == "pad":
            o.append(["pad", a[0], 0 if a[1] == "on" else 10])
        elif k == "slot":
            o.append(["slot", a[0], a[1], {"vmu": 1, "rumble": 3, "none": 10}[a[2]]])
        elif k == "disc":
            o.append(["disc", q(a[0])])
        elif k == "dump":
            o.append(["dump", addr(a[0]), int(a[1], 0), q(a[2])])
        elif k in ("poke", "pokeb"):
            o.append([k, addr(a[0]), int(a[1], 0)])
        elif k == "copy":
            o.append([k, addr(a[0]), addr(a[1])])
        elif k == "drive":
            o.append([k, addr("gRacers") + 4 * int(a[0])])
        elif k == "mash":
            o.append([k, 1, bits(a[0]), int(a[1]), q(a[2]), addr(a[2]), int(a[3], 0), a[4] if len(a) > 4 else 3600])
        elif k in ("until", "atleast"):
            o.append([k, q(a[0]), addr(a[0]), int(a[1], 0), a[2] if len(a) > 2 else 3600])
        else:
            sys.exit("unknown step " + s)
    o.append(["done"])
    return "{" + ",".join("{" + ",".join([q(r[0]), *map(str, r[1:])]) + "}" for r in o) + "}"


def png(raw):
    b = raw.read_bytes()
    depth, words, lines = struct.unpack("<III", b[:12])
    d, w, rows = b[12:], 0, []
    for y in range(lines):
        r = d[y * words * 4:(y + 1) * words * 4]
        if depth in (0, 1):
            px = struct.unpack(f"<{words * 2}H", r)
            if depth == 1:
                row = b"".join(bytes(((p >> 8 & 0xf8) | p >> 13, (p >> 3 & 0xfc) | (p >> 9 & 3), (p << 3 & 0xf8) | (p >> 2 & 7))) for p in px)
            else:
                row = b"".join(bytes((p >> 7 & 0xf8, p >> 2 & 0xf8, p << 3 & 0xf8)) for p in px)
        elif depth == 2:
            row = b"".join(bytes((r[i + 2], r[i + 1], r[i])) for i in range(0, len(r) - 2, 3))
        else:
            row = b"".join(bytes((r[i + 2], r[i + 1], r[i])) for i in range(0, len(r), 4))
        w = len(row) // 3
        rows.append(b"\0" + row)
    c = lambda t, x: struct.pack(">I", len(x)) + t + x + struct.pack(">I", zlib.crc32(t + x))
    raw.with_suffix(".png").write_bytes(b"\x89PNG\r\n\x1a\n" + c(b"IHDR", struct.pack(">IIBBBBB", w, len(rows), 8, 2, 0, 0, 0))
                                        + c(b"IDAT", zlib.compress(b"".join(rows), 6)) + c(b"IEND", b""))
    raw.unlink()


def wav(raw):
    """Raw recording to WAV. A late emulator leaves whole blocks of zeros between two samples of running sound; a pause of
    the game does not end exactly at the edges of a block."""
    n, d = 4096, raw.read_bytes()
    blocks = [d[i:i + n] for i in range(0, len(d) - n + 1, n)]
    zero, keep, i = bytes(n), [], 0
    while i < len(blocks):
        j = i
        while j < len(blocks) and blocks[j] == zero:
            j += 1
        if j > i and (i == 0 or j == len(blocks) or blocks[i - 1][-16:] == zero[:16] or blocks[j][:16] == zero[:16]):
            keep += blocks[i:j]
        if j < len(blocks):
            keep.append(blocks[j])
        i = j + 1
    with wave.open(str(raw.with_suffix(".wav")), "wb") as w:
        w.setparams((2, 2, 44100, 0, "NONE", ""))
        w.writeframes(b"".join(keep))
    raw.unlink()
    print(f"audio: {len(keep) * n / 176400:.2f} s, {len(blocks) - len(keep)} blocks of the recorder removed")


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--image", default=str(B / "gdi/sasr.gdi"))
    p.add_argument("--out", default=str(B / "play"))
    p.add_argument("--timeout", type=int, default=120)
    p.add_argument("--file")
    p.add_argument("--audio", action="store_true")
    p.add_argument("steps", nargs="*")
    a = p.parse_args()
    steps = a.steps + (Path(a.file).read_text().split() if a.file else [])
    out = Path(a.out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    for f in [*out.glob("*.raw"), *out.glob("*.png"), out / "steps.txt"]:
        f.unlink(missing_ok=True)
    lua = out / "steps.lua"
    lua.write_text(LUA.replace("STEPS", parse(steps), 1).replace("OUT/", str(out) + "/", 1).replace("IMAGE", str(Path(a.image).resolve()), 1))
    env = dict(os.environ, EMU_HOME=str(out / "emu"))
    if a.audio:
        env["EMU_AUDIO"] = str(out / "audio.raw")
        (out / "audio.raw").unlink(missing_ok=True)
    with open(out / "console.txt", "wb") as con:
        e = subprocess.Popen([ROOT / "dreamcast/tools/emu.sh", a.image, lua], stdout=con, stderr=subprocess.STDOUT, env=env,
                             cwd=ROOT, start_new_session=True)
        signal.signal(signal.SIGTERM, lambda *_: (os.killpg(e.pid, signal.SIGKILL), sys.exit(1)))
        end = time.time() + a.timeout
        log = out / "steps.txt"
        while time.time() < end and e.poll() is None:
            time.sleep(0.3)
            if log.exists() and re.search(r"^(done|error)", log.read_text(), re.M):
                break
        else:
            print("stopped:", "emulator exited" if e.poll() is not None else "time limit")
        if e.poll() is None:
            os.killpg(e.pid, signal.SIGTERM)
            try:
                e.wait(5)
            except subprocess.TimeoutExpired:
                pass
        try:        # the wrapper script may be gone while the emulator hangs in its own shutdown
            os.killpg(e.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
    # The emulator's own messages are mixed into the serial output: keep them apart.
    con = (out / "console.txt").read_text(errors="replace")
    pat = r"\d\d:\d\d:\d{3} [\w./-]+:\d+ [A-Z]\[[^\n]*\n"
    (out / "emulator.txt").write_text("".join(re.findall(pat, con)))
    (out / "console.txt").write_text(re.sub(pat, "", con))
    # Reported by our emulator build (see docs): name the caller.
    for m in re.finditer(r"WILD JUMP to (\w+) pr (\w+) sp (\w+)\n(.*)\nstack(.*)", con):
        print(f"WILD JUMP to {m[1]}\n{m[4]}")
        print("\n".join(stacks(f"thread {'0' * 64} 2 0 {m[1]} {m[2]} 0\nstack {m[5]}").splitlines()[:30]))
    for m in re.finditer(r"UNALIGNED (\w+) (\w+) pc (\w+) pr (\w+)", con):
        print(m[0], "in", where(int(m[3], 16)), "from", where(int(m[4], 16)))
    if a.audio and (out / "audio.raw").exists():
        wav(out / "audio.raw")
    for r in out.glob("*.raw"):
        png(r)
    print(stacks(log.read_text()) if log.exists() else "no steps ran")


if __name__ == "__main__":
    main()
