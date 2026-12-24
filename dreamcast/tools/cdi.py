#!/usr/bin/env python3
"""Write a DiscJuggler image (version 2) of a two-session CD that a Dreamcast starts from.

Session 1: one audio track of 4 seconds of silence. Session 2: the game, one CD-ROM XA track (mode 2
form 1). The ISO file system has to be made for sector 11702 (START), the first sector after the
fixed gap between the first two sessions."""
import struct
import sys

import numpy as np

AUDIO = 302                     # sectors, the shortest legal track with its last two for the run-out
START = AUDIO + 11400           # lead-out of session 1, lead-in and pregap of session 2
PREGAP = 150
RUN_OUT = 150                   # empty sectors behind the data: drives read ahead
CHUNK = 4096                    # sectors


def _edc_table():
    t = np.arange(256, dtype=np.uint32)
    for _ in range(8):
        t = np.where(t & 1, (t >> 1) ^ np.uint32(0xD8018001), t >> 1).astype(np.uint32)
    return t


def _ecc_tables():
    f = np.arange(256, dtype=np.uint32)
    f = ((f << 1) ^ np.where(f & 0x80, 0x11D, 0)).astype(np.uint8)
    b = np.zeros(256, np.uint8)
    b[np.arange(256) ^ f] = np.arange(256, dtype=np.uint8)
    return f, b


EDC = _edc_table()
ECC_F, ECC_B = _ecc_tables()


def _ecc(s, major, minor, step, inc, out):
    """s: sectors x bytes from the header on (ECMA-130 annex A)."""
    size = major * minor
    for m in range(major):
        i = (m >> 1) * step + (m & 1)
        a = np.zeros(len(s), np.uint8)
        b = np.zeros(len(s), np.uint8)
        for _ in range(minor):
            v = s[:, i]
            i += inc
            if i >= size:
                i -= size
            a = ECC_F[a ^ v]
            b = b ^ v
        a = ECC_B[ECC_F[a] ^ b]
        s[:, out + m] = a
        s[:, out + major + m] = a ^ b


def xa_sectors(data, submode=8):
    """Sectors of 2048 bytes -> 2336 bytes: subheader twice, data, checksum, error correction."""
    n = len(data) // 2048
    s = np.zeros((n, 4 + 2336), np.uint8)       # the header counts as zero in mode 2
    s[:, 6] = s[:, 10] = submode
    s[:, 12:2060] = np.frombuffer(data, np.uint8).reshape(n, 2048)
    edc = np.zeros(n, np.uint32)
    for i in range(4, 2060):
        edc = EDC[(edc ^ s[:, i]) & 0xFF] ^ (edc >> 8)
    for i in range(4):
        s[:, 2060 + i] = edc >> (8 * i) & 0xFF
    _ecc(s, 86, 24, 2, 86, 2064)
    _ecc(s, 52, 43, 86, 88, 2064 + 172)
    return s[:, 4:].tobytes()


def _head(name=b"track"):
    mark = bytes([0, 0, 1, 0, 0, 0, 255, 255, 255, 255])
    return b"".join((bytes(4), mark, mark, bytes([0, 0xAB, 0, 0x10]), bytes([len(name)]), name, bytes(11),
                     struct.pack("<III", 2, 0, 0)))


def _disc(sectors, volume=b"SASR"):
    """The record of the whole disc behind the last session: burning programs read it, emulators do not."""
    return _head() + struct.pack("<IB", sectors, len(volume)) + volume + bytes(9 + 13 + 4 + 4 + 12)


def _track(session, number, mode, start, length, kind):
    return b"".join((
        _head(), struct.pack("<HII", 2, PREGAP, length), bytes(6),
        struct.pack("<I", mode), bytes(4), struct.pack("<IIII", session, number, start, PREGAP + length),
        bytes(16), struct.pack("<II", kind, 4 if mode else 0), bytes(25)))


def write(iso, out):
    """iso: path of a file system made for sector START. Returns the sectors of the whole disc."""
    with open(iso, "rb") as src, open(out, "wb") as dst:
        dst.write(bytes(2352 * (PREGAP + AUDIO)))
        dst.write(xa_sectors(bytes(2048 * PREGAP)))
        length = 0
        while data := src.read(2048 * CHUNK):
            data += bytes(-len(data) % 2048)
            dst.write(xa_sectors(data))
            length += len(data) // 2048
        dst.write(xa_sectors(bytes(2048 * RUN_OUT)))
        length += RUN_OUT
        header = dst.tell()
        dst.write(struct.pack("<H", 2))
        dst.write(struct.pack("<H", 1) + _track(0, 0, 0, 0, AUDIO, 2) + bytes(12))
        dst.write(struct.pack("<H", 1) + _track(1, 0, 2, START, length, 1) + bytes(12))
        dst.write(struct.pack("<H", 0) + bytes(12) + _disc(START + length))
        dst.write(struct.pack("<II", 0x80000004, header))
    return START + length


if __name__ == "__main__":
    print(write(sys.argv[1], sys.argv[2]), "sectors")
