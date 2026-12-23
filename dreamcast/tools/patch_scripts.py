#!/usr/bin/env python3
"""Change the menu scripts of the game for the Dreamcast version.

Reads FrontEnd/FrontEndScripts.sbn of the user's extracted files and writes the changed file to the
disc tree. Only the changes are stored here.

    patch_scripts.py [--src DIR] [--out DIR]

What changes: the network entries of the main menu, the options and the licence menu go, "multiplayer"
opens the lobby of the two-player game at once (the menu between them had only network choices), and
every script that returned to that menu returns to the main menu.

File: header "smospkg2", number of scripts at +c, table at 8 + [+8] of 32-byte entries; the name and the
program of an entry are offsets counted from the field itself. Program: "smosbinL", code offset +c, code
size +10, constants +18 (all from its start). Constants: count, then value and type; bit 7 of the type
marks an offset counted from the entry. An array is count, capacity, 9, ffff and then its entries.
Code: one byte per operation, operands little-endian. Changed code keeps its length, so no jump moves.
"""
import argparse
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
FILE = "FrontEnd/FrontEndScripts.sbn"
SHA1 = "617c4e6e1d5dfaa092d5b0f48cdf712fcb43e63f"

# operations used here
PUSH_U32, PUSH_INT32, PUSH_STR, CALL, JUMP, POP, NEW, PUSH_INT8, SET_GLOBAL = 2, 1, 4, 18, 21, 24, 34, 81, 45
TYPE_ARRAY = 8
# functions: library << 8 | index
HIDE_OBJECT, NET_STOP, NET_RESET = 0x11, 0x710, 0x711

# script and text keys (hashes of their names)
# (the lobby key is that of the Wi-Fi connection; LocalSession_RedirectScript opens the lobby for it)
MAIN_MENU, GROUP_MENU, TWO_PLAYER_LOBBY = 0x5E20E9D3, 0xFF0ADAD5, 0xCD26588D
TEXT_SPLIT, TEXT_SHOPPING, TEXT_LICENSE, TEXT_OPTIONS = 0xA129793F, 0x18154CB3, 0x2855513B, 0xD6C8C543
TEXT_FRIENDS, TEXT_TEST_TRACK = 0x29C279CB, 0x2C24B18A
GAME_TYPE, GAME_NETWORK = 0xF06BDD7F, 6     # script variable and its value
NEVER = 99              # no list has this entry


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def key(v):
    return bytes([PUSH_U32]) + struct.pack("<I", v)


def call(function, args):
    return bytes([CALL, args]) + struct.pack("<H", function) + bytes([POP])


class Script:
    def __init__(self, data, name):
        self.d, self.name = data, name
        base = 8 + u32(data, 8)
        for e in range(base, base + 32 * u32(data, 12), 32):
            n = e + 20 + struct.unpack_from("<i", data, e + 20)[0]
            if data[n:data.index(0, n)] == name.encode():
                self.start = e + 28 + struct.unpack_from("<i", data, e + 28)[0]
                self.code = self.start + u32(data, self.start + 12)
                self.size = u32(data, self.start + 16)
                return
        sys.exit("no script " + name)

    def fail(self, at, what):
        sys.exit("patch_scripts: %s %#x: %s" % (self.name, at, what))

    def write(self, at, end, new):
        """New code for at..end; the rest is jumped over."""
        rest = end - at - len(new)
        if rest < 0 or 0 < rest < 3:
            self.fail(at, "new code does not fit")
        if rest:
            new += bytes([JUMP]) + struct.pack("<h", rest - 3) + bytes(rest - 3)
        self.d[self.code + at:self.code + end] = new

    def number(self, at, old, new):
        """An operand: a byte (after its operation) or a 32-bit number."""
        o = self.code + at + 1
        size = 1 if self.d[o - 1] == PUSH_INT8 else 4
        if int.from_bytes(self.d[o:o + size], "little") != old:
            self.fail(at, "unexpected number")
        self.d[o:o + size] = new.to_bytes(size, "little")

    def array_code(self, at, drop):
        """An array made by code: without entry `drop`."""
        d, o, parts = self.d, self.code + at, []
        while d[o] != NEW:
            n = 5 if d[o] in (PUSH_U32, PUSH_INT32) else d.index(0, o) + 1 - o if d[o] == PUSH_STR else self.fail(at, "not an array")
            parts.append(bytes(d[o:o + n]))
            o += n
        if d[o + 1] != TYPE_ARRAY or u32(d, o + 3) != len(parts):
            self.fail(at, "not an array")
        head = bytes(d[o:o + 3])
        del parts[drop]
        self.write(at, o + 7 - self.code, b"".join(parts) + head + struct.pack("<I", len(parts)))

    def array_constant(self, index, count, first, drop=None):
        """A constant array, checked by its length and first value: without entry `drop`, or shorter."""
        d = self.d
        o = self.start + u32(d, self.start + 24) + 4 + 8 * index
        if d[o + 4] != 0x80 | TYPE_ARRAY:
            self.fail(index, "constant is not an array")
        o += u32(d, o)
        at = o + 16
        if u32(d, o) != count or first is not None and u32(d, at) != first:
            self.fail(index, "unexpected array")
        if drop is not None:
            entries = [bytes(d[at + 8 * i:at + 8 * i + 8]) for i in range(count)]
            if any(e[4] not in (0x80, 0x82, 0x83) for e in entries):
                self.fail(index, "the entries cannot move")    # offsets count from their place
            entries.append(entries.pop(drop))
            d[at:at + 8 * count] = b"".join(entries)
        struct.pack_into("<I", d, o, count - 1)


def main_menu(s):
    # by position: objects that react to the touch screen, places of the highlight
    s.array_code(0x1E8, 5)
    s.array_code(0x210, 5)
    # by meaning: descriptions, pictures, scripts; the network entry is the third
    for at in (0x238, 0x260, 0x2A0):
        s.array_code(at, 2)
    s.number(0x2A0 + 5, GROUP_MENU, TWO_PLAYER_LOBBY)
    # the menu that was left out ended a network game
    s.write(0x2DC, 0x2F2, call(NET_STOP, 0) + call(NET_RESET, 0))
    # labels
    s.number(0x44E, TEXT_SPLIT, TEXT_SHOPPING)
    s.number(0x462, TEXT_SHOPPING, TEXT_LICENSE)
    s.number(0x476, TEXT_LICENSE, TEXT_OPTIONS)
    s.write(0x484, 0x498, key(0x93F8B82C) + call(HIDE_OBJECT, 1)       # sixth entry
            + key(0x776E4739) + call(HIDE_OBJECT, 1))                  # picture on the third
    # When "multiplayer", the second entry, is chosen: the game type, which the menu that was left out
    # set. Without it the race is set up for one player. This was the code for the network entry.
    s.number(0x947, 2, 1)
    s.write(0x94D, 0x962, bytes([PUSH_INT8, GAME_NETWORK, SET_GLOBAL]) + struct.pack("<I", GAME_TYPE))
    s.number(0x9E6, 4, 3)           # the licence entry shows the licence in place of a picture


def options_menu(s):
    # The entry for the network settings was the fourth; patch_ui.py changes the labels.
    s.array_constant(1, 5, None)
    s.array_constant(2, 5, 0x994540EF)
    s.array_constant(3, 5, 0x566D6D64, 3)
    s.array_constant(4, 5, 0x5DDABBBF, 3)
    s.number(0x6B7, 3, NEVER)
    s.number(0x757, 4, 3)           # the credits fade the screen


def licence_menu(s):
    # the friend roster was the fourth entry
    s.array_constant(3, 5, None)
    s.array_constant(4, 5, 0x994540EF)
    s.array_constant(5, 5, 0xEC5A2D31, 3)
    s.array_constant(6, 5, 0xD66DE4DB, 3)
    s.number(0x349, TEXT_FRIENDS, TEXT_TEST_TRACK)
    s.write(0x357, 0x36B, key(0xF8BCAD85) + call(HIDE_OBJECT, 1))      # fifth entry
    s.number(0x6CD, 4, 3)           # the test track starts a race


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--src", type=Path, default=ROOT / "extract/eur/files")
    ap.add_argument("--out", type=Path, default=ROOT / "build/dc/disc/data")
    a = ap.parse_args()
    data = bytearray((a.src / FILE).read_bytes())
    if hashlib.sha1(data).hexdigest() != SHA1:
        sys.exit("patch_scripts: %s is not the expected file" % FILE)
    main_menu(Script(data, "FE_main_menu"))
    options_menu(Script(data, "FE_options_menu"))
    licence_menu(Script(data, "FE_Licence_menu"))
    n, p = 0, data.find(key(GROUP_MENU))
    while p >= 0:
        data[p:p + 5] = key(MAIN_MENU)
        n, p = n + 1, data.find(key(GROUP_MENU), p)
    (a.out / FILE).parent.mkdir(parents=True, exist_ok=True)
    (a.out / FILE).write_bytes(data)
    print("%s: 3 menus changed, %d ways back lead to the main menu" % (FILE, n))


if __name__ == "__main__":
    main()
