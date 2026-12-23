#!/usr/bin/env python3
"""Make the streamed sound of the Dreamcast port from the user's own extracted ROM.

    convert_audio.py [--files extract/eur/files] [--out build/dc/disc/data/music] [--only seq01,sonic]
                     [--replace DIR [--map FILE]] [--wav DIR] [--jobs N] [--force]

Every sequence of Audio/ssr.sdat becomes seqNN.dcs: played offline at 44.1 kHz stereo by
audio_render.c (compiled with the host's C compiler) and stored as AICA 4-bit ADPCM. Every streamed
cue Audio/wav/**/X.dss becomes x.dcs with its original 8-bit samples. dreamcast/docs/MUSIC.md
describes the cues and how to use other recordings.

.dcs file, little-endian: "DCS1", u8 codec (0 ADPCM, 1 PCM8), u8 channels (2), u16 rate, u32
samples per channel, u32 loop start, u32 loop end (0: no loop), u32 gain (16.16), u32 data offset;
zeros up to 2048; then 32 bytes left, 32 bytes right, and so on. Loop points are multiples of 64
samples and the loop start lies on a disc sector.
"""
import argparse
import configparser
import ctypes as C
import json
import math
import multiprocessing as mp
import os
import struct
import subprocess
import sys
import wave
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
RATE = 44100
HEADER = 2048
GROUP = 32               # bytes per channel
SECTOR_SAMPLES = 2048    # samples in one 2 KB sector of ADPCM
WINDOW = 8192            # samples in which the encoder searches the seamless loop end
FADE = 4096              # blend from the real continuation to the exact repetition
PEAK = 0.89              # peak in the file; `gain` restores the level
MUSIC_VOICES = 0xFF      # the game leaves DS channels 0-7 to the music
AUDIO_EXT = (".wav", ".flac", ".ogg", ".opus", ".mp3", ".m4a", ".aif", ".aiff")


class RenderInfo(C.Structure):
    _fields_ = [(n, C.c_double) for n in ("loop_start", "loop_end", "end")] + [
        (n, C.c_int) for n in ("notes", "dropped", "stolen", "looping_tracks", "open_tracks", "uneven", "tempo")]


def build_library():
    src = Path(__file__).with_name("audio_render.c")
    out = ROOT / "build/dc/host/libaudio_render.so"
    if not out.exists() or out.stat().st_mtime < src.stat().st_mtime:
        out.parent.mkdir(parents=True, exist_ok=True)
        tmp = out.with_suffix(f".{os.getpid()}")
        subprocess.run([os.environ.get("CC", "cc"), "-O3", "-ffast-math", "-fPIC", "-shared", str(src), "-o", str(tmp), "-lm"],
                       check=True)
        tmp.replace(out)
    return str(out)


def load_library(path):
    lib = C.CDLL(path)
    p, u32 = C.c_char_p, C.c_uint32
    lib.dcs_render.restype = C.c_long
    lib.dcs_render.argtypes = [p, u32, p, u32, p, u32, C.c_double, u32, C.c_double, C.c_void_p, C.c_long,
                               C.POINTER(RenderInfo)]
    lib.dcs_encode.argtypes = [C.c_void_p, C.c_long, C.c_long, C.c_long, C.c_void_p]
    lib.dcs_decode.argtypes = [C.c_void_p, C.c_long, C.c_void_p]
    return lib


class Sdat:
    """The parts of a sound archive that are needed here."""
    SEQ, BANK, WAVEARC = 0, 2, 3

    def __init__(self, data):
        assert data[:4] == b"SDAT", "not a sound archive"
        self.d = data
        self.symb, _, self.info, _, self.fat = struct.unpack_from("<5I", data, 16)

    def record(self, kind, index):
        table = self.info + struct.unpack_from("<I", self.d, self.info + 8 + 4 * kind)[0]
        return self.info + struct.unpack_from("<I", self.d, table + 4 + 4 * index)[0]

    def count(self, kind):
        return struct.unpack_from("<I", self.d, self.info + struct.unpack_from("<I", self.d, self.info + 8 + 4 * kind)[0])[0]

    def name(self, kind, index):
        table = self.symb + struct.unpack_from("<I", self.d, self.symb + 8 + 4 * kind)[0]
        o = self.symb + struct.unpack_from("<I", self.d, table + 4 + 4 * index)[0]
        return self.d[o:self.d.index(0, o)].decode()

    def file(self, index):
        o, n = struct.unpack_from("<II", self.d, self.fat + 12 + 16 * index)
        return self.d[o:o + n]

    def sequence(self, index):
        """(SSEQ, SBNK, SWAR, volume)"""
        f, bank, vol = struct.unpack_from("<IHB", self.d, self.record(self.SEQ, index))
        bf, arc = struct.unpack_from("<IH", self.d, self.record(self.BANK, bank))
        wf = struct.unpack_from("<I", self.d, self.record(self.WAVEARC, arc))[0] & 0xFFFFFF
        return self.file(f), self.file(bf), self.file(wf), vol


# --- files -----------------------------------------------------------------------------------------

def write_dcs(path, codec, rate, left, right, samples, loop_start, loop_end, gain):
    """left, right: bytes per channel."""
    n = -(-len(left) // GROUP) * GROUP
    fill = b"\x80" if codec == 0 else b"\0"
    a = np.frombuffer(left.ljust(n, fill), np.uint8).reshape(-1, GROUP)
    b = np.frombuffer(right.ljust(n, fill), np.uint8).reshape(-1, GROUP)
    head = struct.pack("<4sBBHIIIII", b"DCS1", codec, 2, rate, samples, loop_start, loop_end,
                       round(gain * 65536), HEADER)
    tmp = path.with_suffix(".tmp")
    with open(tmp, "wb") as f:
        f.write(head.ljust(HEADER, b"\0"))
        f.write(np.concatenate([a, b], axis=1).tobytes())
    tmp.replace(path)


def write_wav(path, pcm, rate):
    with wave.open(str(path), "wb") as w:
        w.setnchannels(2)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(pcm.astype("<i2").tobytes())


# --- measuring ---------------------------------------------------------------------------------------

def loudness(x, rate=RATE):
    """Gated loudness in dB: K weighting applied to the spectrum of 400 ms blocks (ITU-R BS.1770)."""
    n = int(0.4 * rate)
    blocks = len(x) // n
    if blocks == 0:
        x, blocks = np.pad(x, ((0, n - len(x)), (0, 0))), 1
    f = np.maximum(np.fft.rfftfreq(n, 1 / rate), 1e-3)
    s = 1j * f
    high = (s / 38.1) ** 2 / ((s / 38.1) ** 2 + 2 * s / 38.1 + 1)                    # high-pass
    g = 10 ** (4 / 20)
    w = s / 1682.0
    shelf = (g * w * w + math.sqrt(2 * g) * w + 1) / (w * w + math.sqrt(2) * w + 1)  # +4 dB shelf
    weight = np.abs(high * shelf) ** 2 * 2 / (n * n)
    p = np.array([sum((np.abs(np.fft.rfft(x[i * n:(i + 1) * n, c])) ** 2 * weight).sum() for c in range(2))
                  for i in range(blocks)]) + 1e-12
    p = p[p > 10 ** (-70 / 10)] if (p > 1e-7).any() else p
    p = p[p > p.mean() * 0.1]
    return -0.691 + 10 * math.log10(p.mean())


# --- loop --------------------------------------------------------------------------------------------

def make_periodic(x, start, length):
    """Moves the loop later, to a sector, and makes the end repeat exactly. Returns (x, start, end)."""
    s = -(-(start + WINDOW + FADE) // SECTOR_SAMPLES) * SECTOR_SAMPLES
    e = s + length
    assert len(x) >= e and length >= WINDOW + FADE
    x = x[:e].copy()
    a = e - WINDOW - FADE
    ramp = (np.arange(FADE, dtype=np.float32) / FADE)[:, None]
    x[a:a + FADE] += (x[a - length:a - length + FADE] - x[a:a + FADE]) * ramp
    x[a + FADE:e] = x[a + FADE - length:e - length]
    return x, s, e


def encode(lib, x, loop_start, loop_end):
    """x float stereo within +-1. Returns (codes of both channels as bytes, decoded pcm, snr)."""
    pcm = np.clip(np.rint(x * 32767), -32768, 32767).astype(np.int16)
    n = len(pcm)
    if not loop_end:                              # room for a whole number of groups
        pcm = np.pad(pcm, ((0, -n % (2 * GROUP)), (0, 0)))
        n = len(pcm)
    out, dec = [], np.zeros_like(pcm)
    length = loop_end - loop_start if loop_end else 0
    for c in range(2):
        ch = np.ascontiguousarray(pcm[:, c])
        codes = np.zeros(n, np.uint8)
        for window in (WINDOW, WINDOW // 2):
            if lib.dcs_encode(ch.ctypes.data, n, length, window, codes.ctypes.data):
                break
        else:
            raise RuntimeError("no seamless loop end found")
        # Check with the decoder: the second pass of the loop must be the first one, bit for bit.
        extra = min(length, 4 * RATE)
        test = np.concatenate([codes, codes[loop_start:loop_start + extra]]) if length else codes
        res = np.zeros(len(test), np.int16)
        lib.dcs_decode(test.ctypes.data, len(test), res.ctypes.data)
        if length and not np.array_equal(res[n:], res[loop_start:loop_start + extra]):
            raise RuntimeError("loop is not seamless")
        dec[:, c] = res[:n]
        out.append((codes[0::2] | codes[1::2] << 4).tobytes())
    err = dec.astype(np.float32) - pcm
    snr = 10 * math.log10((pcm.astype(np.float64) ** 2).mean() / max((err.astype(np.float64) ** 2).mean(), 1e-9))
    return out, dec, snr


def later_passes_differ(x, start, length, rate):
    """Some sequences set a volume or pan late in the loop that is still in force when it begins again, so the first
    pass sounds different from all later ones."""
    n = int(rate / 2)
    k = length // n
    a, b = (np.sqrt((x[s:s + k * n].reshape(k, n, 2) ** 2).mean(axis=1)) + 1e-5 for s in (start, start + length))
    d = np.abs(20 * np.log10(b / a))[4:]           # the echo of the first pass is in the first seconds
    return len(d) > 0 and bool((d.max(axis=1) > 1).mean() > 0.02 or np.sqrt((d ** 2).mean()) > 0.25)


# --- original cues -------------------------------------------------------------------------------------

def render(lib, sdat, index, voices):
    """Returns (float stereo, rate, loop start, loop length, info), loop length 0 for a cue that ends."""
    seq, bank, swar, vol = sdat.sequence(index)
    args = (seq, len(seq), bank, len(bank), swar, len(swar))
    info = RenderInfo()
    limit = 900 * RATE
    n = lib.dcs_render(*args, RATE, voices, 1.0, None, limit, info)
    if n <= 0:
        raise RuntimeError("cannot play the sequence")
    rate, start, length = float(RATE), 0, 0
    frames = min(limit, int(info.end * RATE) + 8 * RATE)
    if info.loop_end > 0:
        # The exact loop must be a whole number of groups: render at a rate that is right for that and
        # play it at 44.1 kHz. The difference is below 1/10000.
        span = info.loop_end - info.loop_start
        length = max(1, round(span * RATE / 64)) * 64
        rate = length / span
        start = math.ceil(info.loop_start * rate)
        frames = start + 2 * length + WINDOW + FADE + SECTOR_SAMPLES
    out = np.zeros((frames, 2), np.float32)
    got = lib.dcs_render(*args, rate, voices, 4.0, out.ctypes.data, frames, info)
    out = out[:got] * (vol / 127.0)
    if not length:                                # cut the silence behind the last note
        loud = np.nonzero(np.abs(out).max(axis=1) > 2e-5)[0]
        out = out[:loud[-1] + 1 if len(loud) else 1]
    return out, rate, start, length, info


def read_dss(data):
    """(rate, int8 array [samples, 2]) of an archive with one 8-bit stereo stream."""
    data, o = Sdat(data).file(0), 0
    h = o + 16
    assert data[:4] == b"STRM" and data[h:h + 4] == b"HEAD"
    codec, _, ch, _, rate, _ = struct.unpack_from("<BBBBHH", data, h + 8)
    _, samples, first, blocks, blen, _, last_len, _ = struct.unpack_from("<8I", data, h + 16)
    assert codec == 0 and ch == 2, "unexpected stream format"
    out = np.zeros((samples, 2), np.int8)
    p, at = o + first, 0
    for b in range(blocks):
        n = last_len if b == blocks - 1 else blen
        for c in range(2):
            block = np.frombuffer(data, np.int8, n, p)
            out[at:at + n, c] = block[:samples - at]
            p += n
        at += n
    return rate, out


# --- replacement recordings -----------------------------------------------------------------------------

def decode_file(path):
    r = subprocess.run(["ffmpeg", "-v", "error", "-nostdin", "-i", str(path), "-map", "0:a:0", "-ac", "2", "-ar", str(RATE),
                        "-f", "f32le", "-"], stdout=subprocess.PIPE, check=True)
    return np.frombuffer(r.stdout, np.float32).reshape(-1, 2).copy()


def find_loop(x, start, length):
    """Best place, near start + length, where the recording is like it is at `start`. (length, similarity)"""
    mono = x.mean(axis=1)
    n = min(3 * RATE, length // 2, len(mono) - start)
    lo = max(start + n, start + int(length * 0.8))
    hi = min(len(mono) - n, start + int(length * 1.2))
    if hi <= lo or n < RATE // 4:
        return 0, 0.0
    key = mono[start:start + n]
    area = mono[lo:hi + n]
    size = 1 << (len(area) + n).bit_length()
    cc = np.fft.irfft(np.fft.rfft(area, size) * np.conj(np.fft.rfft(key, size)), size)[:len(area) - n + 1]
    power = np.concatenate([[0.0], np.cumsum(area.astype(np.float64) ** 2)])
    norm = np.sqrt((power[n:] - power[:-n]) * (key.astype(np.float64) ** 2).sum()) + 1e-9
    sim = cc / norm[:len(cc)]
    k = int(np.argmax(sim))
    return lo + k - start, float(sim[k])


def seconds(section, key):
    v = section.get(key) if section else None
    if v is None:
        return None
    t = 0.0
    for part in v.split(":"):
        t = t * 60 + float(part)
    return t


def replacement(path, section, orig_level, orig_start, orig_length, orig_total):
    """Fits a recording to a cue. Times in samples at 44.1 kHz. Returns (x, loop start, length, notes)."""
    x = decode_file(path)
    notes = []
    t0, t1 = seconds(section, "start"), seconds(section, "end")
    if t1 is not None:
        x = x[:int(t1 * RATE)]
    if t0 is None:                                 # begin 5 ms before the first sound
        loud = np.nonzero(np.abs(x).max(axis=1) > np.abs(x).max() * 1e-3)[0]
        t0 = max(0, (int(loud[0]) if len(loud) else 0) - 220) / RATE
    cut = int(t0 * RATE)
    x = x[cut:]
    l0, l1 = seconds(section, "loop_start"), seconds(section, "loop_end")
    start = length = 0
    if orig_length or l1 is not None:              # loop times count from the start of the file
        start = max(0, int(l0 * RATE) - cut) if l0 is not None else orig_start
        if start >= len(x) - RATE:
            start = 0
        if l1 is not None:
            length, sim = int(l1 * RATE) - cut - start, 1.0
        else:
            length, sim = find_loop(x, start, orig_length)
            notes.append(f"loop {(start + cut) / RATE:.3f}-{(start + length + cut) / RATE:.3f} s found, similarity {sim:.2f}")
        if length <= 0 or start + length > len(x):
            length, sim = len(x) - start, 0.0
            notes.append("no matching loop point: the whole recording repeats")
        if sim < 0.5:
            notes.append("check the loop by ear or give loop_start and loop_end")
        end = start + length
        length = max(4 * FADE // 64, round(length / 64)) * 64
        end = start + length
        tail = x[end:end + FADE]
        fade = np.linspace(0, 1, FADE, endpoint=False, dtype=np.float32)[:, None]
        up, down = (fade, 1 - fade) if sim > 0.7 else (np.sqrt(fade), np.sqrt(1 - fade))
        need = WINDOW + 2 * FADE + 2 * SECTOR_SAMPLES
        body = x[:end]
        body = np.pad(body, ((0, end - len(body)), (0, 0)))
        ext = body[start:start + need].copy()
        while len(ext) < need:
            ext = np.concatenate([ext, ext])[:need]
        if len(tail) == FADE:                      # let the old sound fade under the repetition
            ext[:FADE] = ext[:FADE] * up + tail * down
        x = np.concatenate([body, ext])
        start += FADE
    elif orig_total and t1 is None and len(x) > orig_total:
        x = x[:orig_total].copy()
        n = min(len(x), RATE // 2)
        x[-n:] *= np.linspace(1, 0, n, dtype=np.float32)[:, None]
        notes.append("cut to the length of the original")
    gain = 10 ** ((orig_level - loudness(x)) / 20)
    if section and section.get("gain_db"):
        gain *= 10 ** (float(section["gain_db"]) / 20)
    return x * gain, start, length, notes


def find_replacement(args, ids):
    """(path, section of the map) for the first of the names in `ids` that has one."""
    if not args.replace:
        return None, None
    folder = Path(args.replace)
    cp = configparser.ConfigParser(interpolation=None)
    if args.map:
        cp.read(args.map, encoding="utf-8")
    for i in ids:
        if cp.has_section(i):
            f = folder / cp[i].get("file", "")
            if not f.is_file():
                raise RuntimeError(f"[{i}]: {f} does not exist")
            return f, cp[i]
    for f in sorted(folder.iterdir()):
        if f.suffix.lower() in AUDIO_EXT and f.stem.lower() in ids:
            return f, None
    return None, None


# --- one cue ----------------------------------------------------------------------------------------------

def convert(job):
    args, kind, key, lib_path, out = job
    lib = load_library(lib_path)
    r = {"cue": out.stem}
    try:
        if kind == "seq":
            sdat = Sdat((Path(args.files) / "Audio/ssr.sdat").read_bytes())
            r["name"] = sdat.name(Sdat.SEQ, key)
            short = r["name"].lower().removeprefix("seq_")
            x, rate, start, length, info = render(lib, sdat, key, int(args.voices, 0))
            r.update(notes=info.notes, dropped=info.dropped, original_loop=[info.loop_start, info.loop_end],
                     peak=float(np.abs(x).max()), level=loudness(x), seconds=info.loop_end or len(x) / rate)
            path, section = find_replacement(args, [out.stem, short, r["name"].lower()])
        else:
            rate, pcm = read_dss(Path(key).read_bytes())
            r["name"] = str(Path(key).relative_to(Path(args.files) / "Audio/wav"))
            x, start, length = pcm.astype(np.float32) / 128, 0, 0
            r.update(peak=float(np.abs(x).max()), level=loudness(x, rate), seconds=len(x) / rate, original_loop=[0, 0])
            path, section = find_replacement(args, [out.stem])
            if not path:
                write_dcs(out, 1, rate, pcm[:, 0].tobytes(), pcm[:, 1].tobytes(), len(pcm), 0, 0, 1.0)
                r.update(source="ROM, original samples", rate=rate, loop=[0, 0], bytes=out.stat().st_size)
                return r
        r["source"] = "ROM, rendered"
        if kind == "seq" and not path and length and later_passes_differ(x, start, length, rate):
            start += length
            r["source"] += ", first pass kept apart"
        if path:
            scale = RATE / rate
            x, start, length, r["remarks"] = replacement(path, section, r["level"], round(start * scale),
                                                         round(length * scale), round(len(x) * scale))
            rate = RATE
            r["source"] = path.name
        loop_start = loop_end = 0
        if length:
            x, loop_start, loop_end = make_periodic(x, start, length)
        gain = max(float(np.abs(x).max()), 1e-6) / PEAK
        (left, right), dec, r["snr"] = encode(lib, x / gain, loop_start, loop_end)
        write_dcs(out, 0, RATE, left, right, len(dec), loop_start, loop_end, gain)
        if args.wav:
            Path(args.wav).mkdir(parents=True, exist_ok=True)
            again = dec[loop_start:loop_start + 10 * RATE] if loop_end else dec[:0]
            write_wav(Path(args.wav) / (out.stem + ".wav"), np.concatenate([dec, again]), round(rate))
        r.update(rate=rate, loop=[loop_start / rate, loop_end / rate], gain=gain, bytes=out.stat().st_size)
    except (RuntimeError, AssertionError, subprocess.CalledProcessError) as e:
        r["error"] = str(e) or type(e).__name__
    return r


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--files", default=str(ROOT / "extract/eur/files"), help="extracted files of the ROM")
    ap.add_argument("--out", default=str(ROOT / "build/dc/disc/data/music"))
    ap.add_argument("--only", help="comma-separated cues, for example seq07,credits")
    ap.add_argument("--replace", help="directory with own recordings")
    ap.add_argument("--map", help="INI file that assigns recordings to cues")
    ap.add_argument("--wav", help="also write what the Dreamcast will play, with 10 s of the second pass")
    ap.add_argument("--voices", default=hex(MUSIC_VOICES), help="mask of DS channels for the music")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--force", action="store_true", help="convert cues again that are up to date")
    args = ap.parse_args()

    files, out = Path(args.files), Path(args.out)
    archive = files / "Audio/ssr.sdat"
    if not archive.is_file():
        sys.exit(f"{archive} not found: extract your ROM first")
    out.mkdir(parents=True, exist_ok=True)
    lib_path = build_library()
    jobs = [(args, "seq", i, lib_path, out / f"seq{i:02}.dcs") for i in range(Sdat(archive.read_bytes()).count(Sdat.SEQ))]
    jobs += [(args, "dss", str(f), lib_path, out / f"{f.stem.lower()}.dcs") for f in sorted((files / "Audio/wav").rglob("*.dss"))]
    if args.only:
        want = {w.strip().lower() for w in args.only.split(",")}
        jobs = [j for j in jobs if j[4].stem in want]
        missing = want - {j[4].stem for j in jobs}
        if missing:
            sys.exit("unknown cues: " + ", ".join(sorted(missing)))
    elif not args.force and not args.replace:
        newest = max(Path(__file__).stat().st_mtime, Path(__file__).with_name("audio_render.c").stat().st_mtime)
        jobs = [j for j in jobs if not j[4].exists() or j[4].stat().st_mtime < newest]

    table_path = out.parent.parent / "music.json"
    table = json.loads(table_path.read_text()) if table_path.exists() else {}
    failed = 0
    with mp.get_context("spawn").Pool(max(1, args.jobs)) as pool:
        for r in pool.imap(convert, jobs):
            if "error" in r:
                failed += 1
                print(f"{r['cue']}: FAILED: {r['error']}", flush=True)
                continue
            table[r["cue"]] = r
            loop = f"loop {r['loop'][0]:.3f}-{r['loop'][1]:.3f}" if r["loop"][1] else "no loop"
            snr = f" snr {r['snr']:.1f} dB" if "snr" in r else ""
            print(f"{r['cue']:<10} {r['name']:<34} {r['seconds']:7.2f} s peak {r['peak']:.3f} level {r['level']:6.1f} dB "
                  f"{loop}{snr} {r['bytes'] >> 10} KB [{r['source']}]" + "".join("\n    " + n for n in r.get("remarks", [])), flush=True)
    table_path.write_text(json.dumps(table, indent=1, sort_keys=True))
    total = sum(f.stat().st_size for f in out.glob("*.dcs"))
    print(f"{len(jobs) - failed} converted, {failed} failed, {total / 1e6:.1f} MB in {out}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
