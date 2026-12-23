#!/usr/bin/env python3
"""Convert the movies of the user's own extracted ROM for the Dreamcast port.

    convert_movie.py [--files extract/eur/files] [--out build/dc/disc/data/Movie] [--jobs 2]
                     [--frames N] [--wav FILE] [--png DIR:FRAME,FRAME] [--force]

Every Movie/X.mods becomes X.dcm. The original decoder (ARM code in the ROM) runs here, on the build
machine, in the Python package unicorn, so picture and sound are those of the original to the bit.
ffmpeg's decoder is no replacement: it does not know the sound and shows the wrong colours, because
it takes the chroma planes (Co and Cg) for Cb and Cr.

Picture: six tiles of 128 x 64, each a VQ texture (movie_vq.c) with 8-bit YUV colours that the PVR
shows without any work for the CPU. Sound: 16-bit PCM before the clamping at the end of the original
decoder, scaled to fit, so the loudest parts are not clipped.

.dcm file, little-endian. Sector 0: "DCM1", u16 width, u16 height, u32 frames, u32 rate_num, u32
rate_den (frames per second), u32 sample rate, u32 samples, u32 gain (16.16, level of a full-scale
sample in the original output), u32 bytes per picture; zeros up to 2048. Then for each frame n the
sound sectors S(n)..S(n+1)-1 with S(n) = ceil(n * bytes of sound per frame / 2048), and the picture:
six times 2 KB code book and 2 KB indices, left to right and top to bottom.
"""
import argparse
import ctypes as C
import os
import struct
import subprocess
import sys
import tempfile
import time
import wave
import zlib
from concurrent.futures import ThreadPoolExecutor
from fractions import Fraction
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
SECTOR = 2048
TILE_W, TILE_H = 128, 64
TILE_BYTES = 2048 + TILE_W * TILE_H // 4
CHROMA_WEIGHT = 1.2         # against one luma value, for each of U and V
FLAT_WEIGHT = 0.05          # how much smooth blocks count more than others
ROUNDS = 10


# --- the original decoder ----------------------------------------------------------------------------

BASE, HEAP, STACK, RETURN = 0x02000000, 0x03000000, 0x031F0000, 0x031FF000
PICTURE, AUDIO, PCM, SOURCE, LUMA, CHROMA = (HEAP + x for x in (0, 0x1000, 0x3000, 0x10000, 0x80000, 0x100000))
AUDIO_CODE = 0x020EDA8C     # arm_020eda8c; the other names are in symbols.txt
PICTURES = 6                # the picture and the five before it


def symbols(*names):
    t = dict(line.split(" ", 1) for line in (ROOT / "config/eur/arm9/symbols.txt").read_text().splitlines() if " " in line)
    return [int(t[n].split("addr:")[1].split()[0], 16) for n in names]


class Mods:
    """A Mobiclip DS movie. frames() gives (luma, chroma, samples) for each picture."""

    def __init__(self, data):
        self.d = data
        if data[:5] != b"MODSN" or struct.unpack_from("<H", data, 6)[0] != 10:
            raise ValueError("not a movie of the known kind")
        (self.count, self.w, self.h, rate, codec, channels, self.sample_rate, _, self.codebook,
         _, _) = struct.unpack_from("<IIIIHHIIIII", data, 8)
        if codec != 1 or channels != 1:
            raise ValueError(f"sound codec {codec} with {channels} channels is not supported")
        self.rate = Fraction(rate, 1 << 24)
        self.n3 = data[5:6] == b"3"
        self.start = 0x30
        while self.n3:      # chunks up to the end mark
            tag, size = struct.unpack_from("<2sH", data, self.start)
            self.start += 4 + size * 4
            if tag == b"HE":
                break

    def frames(self):
        try:
            from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM
            from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_R0, UC_ARM_REG_SP
        except ImportError:
            sys.exit("convert_movie.py needs the Python package unicorn: pip install unicorn")
        code, coeff_a, coeff_b, clamp = symbols("kModsFrameDecoderCode", "kModsCoeffTableA", "kModsCoeffTableB",
                                                "kModsPixelClampTable")
        mu = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        mu.mem_map(BASE, 0x400000)
        mu.mem_write(BASE, (ROOT / "extract/eur/arm9/arm9.bin").read_bytes())
        mu.mem_map(HEAP, 0x200000)
        # As ModsDecoder_Init sets up the picture and the sound channel.
        mu.mem_write(PICTURE, struct.pack("<III", 0, self.w, self.h))
        mu.mem_write(PICTURE + 0x3C, struct.pack("<III", coeff_a, coeff_b, clamp + 0x40))
        ysize, csize = self.h * 256, self.h * 128
        for i in range(PICTURES):
            mu.mem_write(CHROMA + i * csize, b"\x80" * csize)
        mu.mem_write(AUDIO + 0x8C0, self.d[self.codebook:self.codebook + 0xC34])
        mu.mem_write(AUDIO + 0x14F4, struct.pack("<I", 2))

        def call(f, arg):
            mu.reg_write(UC_ARM_REG_R0, arg)
            mu.reg_write(UC_ARM_REG_SP, STACK)
            mu.reg_write(UC_ARM_REG_LR, RETURN)
            mu.emu_start(f, RETURN)
            return mu.reg_read(UC_ARM_REG_R0)

        refs = [0] + [PICTURES - i for i in range(1, PICTURES)]
        pos = self.start
        for n in range(self.count):
            word = struct.unpack_from("<I", self.d, pos)[0]
            size, blocks = word >> 14, word & 0x3FFF
            packet = self.d[pos + 4:pos + 4 + size]
            pos += 4 + size
            mu.mem_write(SOURCE, packet + bytes(16))
            mu.mem_write(PICTURE, struct.pack("<I", SOURCE))
            mu.mem_write(PICTURE + 12, struct.pack("<12I", *[LUMA + r * ysize for r in refs], *[CHROMA + r * csize for r in refs]))
            at = call(code, PICTURE)
            if self.n3 and packet[1] & 0x80:
                at += 4
            y = np.frombuffer(bytes(mu.mem_read(LUMA + refs[0] * ysize, ysize)), np.uint8).reshape(self.h, 256)[:, :self.w]
            c = np.frombuffer(bytes(mu.mem_read(CHROMA + refs[0] * csize, csize)), np.uint8).reshape(self.h // 2, 256)
            sound = []
            for _ in range(blocks):
                mu.mem_write(AUDIO, struct.pack("<II", SOURCE + at, PCM))
                at += call(AUDIO_CODE, AUDIO)
                out = np.frombuffer(bytes(mu.mem_read(PCM, 256)), "<i2")
                half = struct.unpack("<I", mu.mem_read(AUDIO + 0x6C, 4))[0]     # the block before the clamping
                raw = np.frombuffer(bytes(mu.mem_read(AUDIO + 0xC0 + half * 0x400, 512)), "<i4")
                if not np.array_equal(np.clip(raw, -32768, 32767), out):
                    raise RuntimeError("the sound decoder does not work as expected")
                sound.append(raw)
            if not 0 <= size - at < 4:      # the sound must end where the packet ends
                raise RuntimeError(f"frame {n}: {at} of {size} bytes used")
            yield y, (c[:, :self.w // 2], c[:, 128:128 + self.w // 2]), sound
            refs = [(r + 1) % PICTURES for r in refs]


# --- pictures ------------------------------------------------------------------------------------------

def to_yuv(y, co, cg):
    """Original planes to the PVR's YUV: R = Y + 11/8 V, G = Y - 11/32 U - 11/16 V, B = Y + 55/32 U.
    The original is R = y + co - cg, G = y + cg, B = y - co - cg with one co and cg for 2x2 dots."""
    co, cg = co.astype(np.float32) - 128, cg.astype(np.float32) - 128
    r, b = co - cg, -co - cg
    d = (cg + 0.2 * b + 0.5 * r) / 1.7
    uv = np.stack([(b - d) * (32 / 55), (r - d) * (8 / 11)], -1) + 128
    return np.clip(y + d.repeat(2, -2).repeat(2, -1), 0, 255).astype(np.float32), np.clip(uv, 0, 255).astype(np.float32)


def to_rgb(y, uv):
    uv = uv.astype(np.float32).repeat(2, -3).repeat(2, -2) - 128
    u, v, y = uv[..., 0], uv[..., 1], y.astype(np.float32)
    return np.clip(np.stack([y + 1.375 * v, y - 0.34375 * u - 0.6875 * v, y + 1.71875 * u], -1), 0, 255)


def encode_pictures(y, uv, jobs):
    src = ROOT / "dreamcast/tools/movie_vq.c"
    n, h, w = y.shape
    tiles = [(x, t) for t in range(0, h, TILE_H) for x in range(0, w, TILE_W)]
    size = len(tiles) * TILE_BYTES
    out, yd, uvd = np.zeros((n, size), np.uint8), np.zeros((n, h, w), np.uint8), np.zeros((n, h // 2, w // 2, 2), np.uint8)
    with tempfile.TemporaryDirectory() as tmp:
        so = Path(tmp) / "movie_vq.so"
        subprocess.run([os.environ.get("CC", "cc"), "-O3", "-march=native", "-ffast-math", "-fPIC", "-shared", str(src), "-o", str(so),
                        "-lm"], check=True)
        lib = C.CDLL(str(so))
        p, f, i, lng = lambda a: C.c_void_p(a.ctypes.data), C.c_float, C.c_int, C.c_long

        def one(k):
            lib.encode_tile(p(y), p(uv), i(n), i(w), i(h), i(tiles[k][0]), i(tiles[k][1]), i(TILE_W), i(TILE_H), f(CHROMA_WEIGHT),
                            f(CHROMA_WEIGHT), f(FLAT_WEIGHT), i(ROUNDS), p(out), lng(size), lng(k * TILE_BYTES), p(yd), p(uvd))
        with ThreadPoolExecutor(jobs) as pool:
            list(pool.map(one, range(len(tiles))))
    return out, yd, uvd


def psnr(a, b):
    e = ((a.astype(np.float32) - b) ** 2).reshape(len(a), -1).mean(1)
    return 10 * np.log10(255 ** 2 / np.maximum(e, 1e-2))


def write_png(path, rgb):
    h, w, _ = rgb.shape
    rows = np.concatenate([np.zeros((h, 1), np.uint8), np.rint(rgb).astype(np.uint8).reshape(h, -1)], 1).tobytes()
    c = lambda t, x: struct.pack(">I", len(x)) + t + x + struct.pack(">I", zlib.crc32(t + x))
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + c(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
                     + c(b"IDAT", zlib.compress(rows)) + c(b"IEND", b""))


# --- file ------------------------------------------------------------------------------------------------

def convert(src, dst, args):
    t = time.time()
    m = Mods(src.read_bytes())
    if m.w % TILE_W or m.h % TILE_H:
        raise ValueError(f"{m.w} x {m.h} is not made of {TILE_W} x {TILE_H} tiles")
    n = min(m.count, args.frames or m.count)
    planes, sound = [], []
    for k, (y, c, s) in zip(range(n), m.frames()):
        planes.append(to_yuv(y, *c))
        sound += s
    y, uv = (np.stack(a) for a in zip(*planes))
    raw = np.concatenate(sound)
    print(f"{src.name}: {m.w}x{m.h}, {n} pictures at {float(m.rate):g}/s = {float(n / m.rate):.2f} s, "
          f"sound {len(raw) / m.sample_rate:.2f} s at {m.sample_rate} Hz; decoded in {time.time() - t:.0f} s", flush=True)

    peak = max(int(np.abs(raw).max()), 1)
    gain = max(peak / 32767, 1.0)
    pcm = np.rint(raw / gain).astype("<i2")
    print(f"  sound: peak {peak / 32768:.2f} of full scale, {np.mean(np.abs(raw) > 32767) * 100:.2f} % would be clipped, gain {gain:.3f}")
    if args.wav:
        with wave.open(args.wav, "wb") as f:
            f.setparams((1, 2, m.sample_rate, 0, "NONE", ""))
            f.writeframes(pcm.tobytes())

    t = time.time()
    pictures, yd, uvd = encode_pictures(y, uv, args.jobs)
    q = np.concatenate([psnr(to_rgb(yd[i:i + 32], uvd[i:i + 32]), to_rgb(y[i:i + 32], uv[i:i + 32])) for i in range(0, n, 32)])
    ql = psnr(yd, y)
    print(f"  picture: PSNR RGB {q.mean():.1f} dB (worst {q.min():.1f} at {q.argmin()}), luma {ql.mean():.1f} dB; "
          f"encoded in {time.time() - t:.0f} s")
    if args.png:
        folder, frames = args.png.split(":")
        Path(folder).mkdir(parents=True, exist_ok=True)
        for i in map(int, frames.split(",")):
            write_png(Path(folder) / f"{src.stem}_{i:04}.png", np.concatenate([to_rgb(y[i], uv[i]), to_rgb(yd[i], uvd[i])], 1))

    num, den = m.rate.numerator, m.rate.denominator
    sectors = lambda k: -(-k * m.sample_rate * 2 * den // (num * SECTOR))
    data = pcm.tobytes().ljust(sectors(n) * SECTOR, b"\0")
    dst.parent.mkdir(parents=True, exist_ok=True)
    tmp = dst.with_suffix(".tmp")
    with open(tmp, "wb") as f:
        f.write(struct.pack("<4sHH7I", b"DCM1", m.w, m.h, n, num, den, m.sample_rate, len(pcm), round(gain * 65536),
                            pictures.shape[1]).ljust(SECTOR, b"\0"))
        for k in range(n):
            f.write(data[sectors(k) * SECTOR:sectors(k + 1) * SECTOR])
            f.write(pictures[k].tobytes())
    tmp.replace(dst)
    size = dst.stat().st_size
    print(f"  {dst}: {size / 1e6:.1f} MB, {size / float(n / m.rate) / 1000:.0f} KB/s")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--files", default=str(ROOT / "extract/eur/files"))
    p.add_argument("--out", default=str(ROOT / "build/dc/disc/data/Movie"))
    p.add_argument("--jobs", type=int, default=2)
    p.add_argument("--frames", type=int, help="only the first N pictures")
    p.add_argument("--wav", help="also write the decoded sound")
    p.add_argument("--png", help="also write pictures, original left and converted right")
    p.add_argument("--force", action="store_true", help="convert again when the output is up to date")
    a = p.parse_args()
    tools = [Path(__file__), ROOT / "dreamcast/tools/movie_vq.c"]
    for src in sorted((Path(a.files) / "Movie").glob("*.mods")):
        dst = Path(a.out) / (src.stem + ".dcm")
        if not a.force and dst.exists() and dst.stat().st_mtime > max(f.stat().st_mtime for f in [src, *tools]):
            continue
        convert(src, dst, a)


if __name__ == "__main__":
    main()
