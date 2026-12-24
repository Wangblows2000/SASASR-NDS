#!/usr/bin/env python3
"""Visit all pages of the menus, keep a picture and the draw list of each and check the arrangement.

  ui_check.py run [--out DIR] [--vmu FILE] [--language N] TOUR ...     needs a build with DC_TEST=1
  ui_check.py check [--out DIR] [-v] [NAME ...]                        reads the draw lists again
  ui_check.py list [--out DIR] NAME                                    prints one draw list

Tours: see TOURS. --vmu is a memory card with a licence (T0000_vmu_save_A1.bin of an earlier run); the tour "first"
begins with an empty one. ui_trace.c records the lists. The file with the picture of page P is DIR/P.png,
its draw list DIR/P.ui. Reported for each page:
  cut      a sprite reaches over the edge of the picture (the menus have no other edge that cuts)
  shape    a sprite is wider or higher than in its scene
  margin   something to read or a frame outside the margins (24 pixels left and right, 20 above and below)
  over     a text outside of the frame that it stands in, or less than 5 pixels from it
  overlap  texts on one another
"""
import argparse
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "dreamcast/tools"))
MARGIN_X, MARGIN_Y = 24, 20

D, U, R, L = ("press:%s wait:25 " % b for b in ("DOWN", "UP", "RIGHT", "LEFT"))
B, A, X, Y = ("press:%s wait:200 " % b for b in "BAXY")
MENU = "load:0 wait:20 "         # main menu, first entry
MOVE = lambda name, button: "press:%s:3 " % button + "".join("wait:%d s:%s_%d " % (n, name, i) for i, n in enumerate((2, 5, 5, 5, 5, 8, 8, 12)))
RESULT = lambda n: ("poke:gFrontEndEntryPoint:%d poke:gFrontEndEntryOption:0 poke:gMainLoop+16:2 pokeb:gMainLoop+2:1 wait:420 " % n)


def race_result(rank, name, at=0x24):
    """A finished race of six racers, at 1ac the standings of a cup."""
    pts = [10, 8, 6, 4, 2, 1]
    order = [1, 2, 3, 4, 5]
    order.insert(rank, 0)
    o = ["poke:*gRaceResults+%#x:6" % at]
    for i in range(6):
        k = order.index(i)
        e = struct.pack("<iIIIB11si", i, 6000 + k * 123, k, pts[k], 1, name.encode()[:10].ljust(11, b"\0"), -1)
        o += ["poke:*gRaceResults+%#x:%d" % (at + 4 + i * 32 + j * 4, v) for j, v in enumerate(struct.unpack("<8I", e))]
    return " ".join(o) + " "


TOURS = {
    "boot": "wait:420 s:boot_logos wait:240 s:boot2 wait:120 s:boot3 wait:120 s:boot4 wait:120 s:boot5 wait:580 press:START wait:420 s:title press:B wait:300 "
            "s:licence_choice press:X wait:90 s:delete_licence press:A wait:90 " + D + "press:B wait:250 s:name_entry press:A wait:250 "
            + U * 2 + MOVE("t_choice", "B") + "wait:300 save:0 s:main1 " + "".join(D + "s:main%d " % i for i in range(2, 6)) + MOVE("t_options", "B")
            + "wait:150 s:options1 " + "".join(D + "s:options%d " % i for i in range(2, 5)) + B + "wait:200 s:credits1 wait:500 s:credits2 wait:900 s:credits3",
    "options": MENU + D * 4 + B + B + "s:rules1 " + D * 2 + "s:rules2 " + A + D + "press:B wait:250 s:controls1 press:X wait:60 s:controls2 "
               + R + "s:controls3 " + R + "s:controls4 press:A wait:250 " + D + "press:B wait:250 s:audio",
    "licence": MENU + D * 3 + B + "s:licence1 " + "".join(D + "s:licence%d " % i for i in range(2, 5)) + U + B + "s:edit1 " + D + "s:edit2 press:B wait:250 s:edit_portrait "
               + "press:A wait:250 press:A wait:250 " + U + U + "press:B wait:250 s:challenges1 " + R + D + "s:challenges2 press:A wait:250 " + D + "press:B wait:250 "
               + "".join("s:records%d press:B wait:60 " % i for i in range(1, 9)),
    "shop": MENU + D * 2 + B + "s:shop1 " + D + "s:shop2 " + D + "s:shop3 " + U + U + "press:B wait:300 s:shop_racers1 " + D + R * 3 + "s:shop_racers2 "
            "press:B wait:150 s:shop_racers3 press:A wait:250 press:A wait:250 " + MENU + D * 2 + B + D + "press:B wait:300 s:shop_tracks1 " + R * 3 + "s:shop_tracks2 "
            + MENU + D * 2 + B + D * 2 + "press:B wait:300 s:shop_music1 " + D + "s:shop_music2",
    "solo": MENU + B + "s:solo1 " + "".join(D + "s:solo%d " % i for i in range(2, 5)) + "press:B wait:300 s:missions1 " + R + "s:missions2 " + U + "s:missions3 press:B wait:300 s:mission_sheet "
            + MENU + B + B + "s:racers_cup press:B wait:250 s:grade1 " + D + "s:grade2 " + D + "s:grade3 press:B wait:250 s:cups1 " + D + "s:cups2 " + U + "press:B wait:300 s:cup_sheet press:B wait:300 s:cup_sheet2",
    "single": MENU + B + D + "press:B wait:250 s:racers1 " + R + D + "s:racers2 press:X wait:90 s:racers_x press:X wait:90 " + MOVE("t_racers", "B") + "wait:250 s:tracks1 press:X wait:90 s:tracks_x press:A wait:250 press:Y wait:120 s:tracks_y "
              "press:Y wait:120 " + R * 3 + "s:tracks2 press:B wait:250 s:race_sheet press:B " + "".join("wait:40 s:loading%d " % i for i in range(1, 7)),
    "trial": MENU + B + D * 2 + "press:B wait:250 press:B wait:250 s:trial_tracks press:B wait:250 s:trial_sheet",
    "two": MENU + D + "press:B wait:250 s:lobby1 press:B wait:250 s:lobby2 press:B:4:2 wait:250 s:lobby3 press:B wait:250 s:lobby4 press:B:4:2 wait:250 s:lobby5 press:B wait:250 s:lobby6 press:B wait:250 s:lobby7",
    "results": MENU + B + D + "press:B wait:250 press:B wait:250 press:B wait:250 save:1 " + race_result(5, "WWWWWWWWWW") + RESULT(5) + "s:result1 press:B wait:220 s:result2 press:B wait:220 s:result3 "
               "load:1 poke:*gRaceResults+0x33c:3 " + race_result(5, "WWWWWWWWWW") + RESULT(5) + "s:cup_result1 press:B wait:220 s:cup_result2 press:B wait:220 s:cup_result3",
    "cup_end": MENU + B * 5 + "wait:200 press:B until:gMainLoop+12:3:3000 wait:120 poke:*gRaceResults+0x33c:3 " + race_result(0, "WWWWWWWWWW") + race_result(0, "WWWWWWWWWW", 0x1ac)
               + race_result(0, "WWWWWWWWWW", 0x270) + RESULT(5) + "".join("s:cup_end%d press:B wait:220 " % i for i in range(1, 11)),
    "missions": MENU + B + D * 3 + "press:B wait:300 press:B wait:250 save:2 " + RESULT(6) + "s:mission_lost load:2 poke:*gMissionResult+0:5 poke:*gMissionResult+8:900000 poke:*gMissionResult+12:10 "
                "poke:*gMissionResult+16:0 " + RESULT(6) + "s:mission_won1 press:B wait:250 s:mission_won2 press:B wait:250 s:mission_won3 press:B wait:220 s:mission_won4 press:B wait:220 s:mission_won5",
    "first": "wait:1600 press:START wait:420 press:B wait:300 s:first1 press:START wait:200 s:first2 press:B wait:250 s:first3 press:START wait:60 press:B wait:250 s:first4 press:B wait:250 s:first5 press:B wait:250 s:first6",
    "arena": MENU + D + "press:B wait:250 press:B wait:250 press:B:4:2 wait:250 press:B wait:250 press:B:4:2 wait:250 " + D + "s:battle1 press:B wait:250 s:battle2 press:B wait:250 s:battle3 press:A wait:250 "
             + "press:A wait:250 " + D + "s:battle4",
}


class Quad:
    def __init__(self, b):
        v = struct.unpack("<IIhBB4h4h4h", b)
        self.key, self.root, self.layer, self.kind, self.list = v[:5]
        self.src = [x / 16 for x in v[5:9]]
        self.out = [x / 8 for x in v[9:13]]
        self.uv = [x / 16 for x in v[13:17]]


def quads(path):
    b = path.read_bytes()
    half = 4 + 36 * 1500                # struct Frame in ui_trace.c
    done = struct.unpack_from("<I", b, len(b) - 4)[0]
    f = b[done * half:(done + 1) * half]
    return [Quad(f[4 + 36 * i:40 + 36 * i]) for i in range(struct.unpack_from("<i", f)[0])]


def run(a):
    play = ROOT / "dreamcast/tools/play.py"
    a.out.mkdir(parents=True, exist_ok=True)
    work = a.out / "run"
    for t in a.names or list(TOURS):
        data = work / "emu/data/flycast"
        data.mkdir(parents=True, exist_ok=True)
        card = data / "T0000_vmu_save_A1.bin"
        if t == "first":
            card.unlink(missing_ok=True)
        elif a.vmu:
            shutil.copy(a.vmu, card)
        steps = re.sub(r"(?<!\S)s:(\S+)", r"shot:\1 dump:dc_ui_trace:108008:\1 dump:dc_ui_trace_done:4:\1_d", TOURS[t]).split()
        import os
        r = subprocess.run([sys.executable, play, "--image", a.image, "--out", work, "--timeout", str(a.timeout), *steps], text=True, capture_output=True,
                           env=dict(os.environ, EMU_LANGUAGE=str(a.language)))
        for ln in (r.stdout + r.stderr[-600:]).splitlines():
            if not re.match(r"(shot|save|load|done) ", ln) and ln:
                print(t, ln)
        for p in work.glob("*.png"):
            u, d = work / (p.stem + ".bin"), work / (p.stem + "_d.bin")
            if u.exists() and d.exists():
                (a.out / (p.stem + ".ui")).write_bytes(u.read_bytes() + d.read_bytes())
                u.unlink()
                d.unlink()
            shutil.move(p, a.out / p.name)


# Pages that are pictures to the edge, not the blue background with frames on it.
PICTURES = ("title", "credits", "loading", "boot", "t_")
KEYBOARD = 0x67a354f9               # each of its keys is a frame
COLUMNS = ((24, 312), (328, 616), (97, 543))    # card, list; message box or a list without a card


def ink(q):
    """A glyph without the empty rim of its cell."""
    s = (q.out[2] - q.out[0]) / (q.src[2] - q.src[0]) * 2 if q.src[2] > q.src[0] else 0
    return [q.out[0] + s, q.out[1] + s * 2, q.out[2] - s, q.out[3] - s * 2]


def texts(qs):
    """{object: (place, glyphs)}: objects of several quads that are as large as letters, on one line at least"""
    r = {}
    for q in qs:
        w, h = q.src[2] - q.src[0], q.src[3] - q.src[1]
        if q.layer < 240 and 3 <= w <= 20 and 6 <= h <= 17:
            r.setdefault((q.key, q.root, q.list), []).append(q)
    return {k: v for k, v in r.items() if len(v) > 1}


def check(a, name):
    qs, r = quads(a.out / (name + ".ui")), []
    for q in qs:
        w, h = q.src[2] - q.src[0], q.src[3] - q.src[1]
        if q.layer >= 240 or w <= 0 or h <= 0 or (w >= 240 and h > 120):
            continue
        if not name.startswith(("t_", "credits")) and (q.out[0] < 0 or q.out[1] < 0 or q.out[2] > 640 or q.out[3] > 480):
            r.append("cut %08x of %08x at the edge of the picture: %s" % (q.key, q.root, [round(v) for v in q.out]))
        sx, sy = (q.out[2] - q.out[0]) / w, (q.out[3] - q.out[1]) / h
        if not name.startswith("t_") and not 0.93 < sx / sy < 1.07:
            r.append("shape %08x of %08x is stretched: %.2f x %.2f" % (q.key, q.root, sx, sy))
    t = {k: [min(ink(q)[0] for q in v), min(ink(q)[1] for q in v), max(ink(q)[2] for q in v), max(ink(q)[3] for q in v)] for k, v in texts(qs).items()}
    if not name.startswith(PICTURES):
        for (key, root, _), b in t.items():
            if 115 < b[1] < 385 and root != KEYBOARD and not any(c[0] + 5 <= b[0] and b[2] <= c[1] - 5 for c in COLUMNS):
                r.append("over text %08x of %08x leaves its frame: %s" % (key, root, [round(v) for v in b]))
        ks = list(t)
        for i, k in enumerate(ks):
            for m in ks[i + 1:]:
                hit = [(p, q) for p in texts(qs)[k] for q in texts(qs)[m] if ink(p)[0] < ink(q)[2] - 1 and ink(q)[0] < ink(p)[2] - 1
                       and ink(p)[1] < ink(q)[3] - 1 and ink(q)[1] < ink(p)[3] - 1]
                if hit and max(q.layer for q in (hit[0])) >= 100 and not any(q.layer < 100 for q in qs):
                    r.append("overlap texts %08x and %08x at %s" % (k[0], m[0], [round(v) for v in hit[0][0].out]))
        # What is seen outside the margins: the background is dark blue, everything else brighter.
        from PIL import Image
        im = Image.open(a.out / (name + ".png")).convert("RGB")
        w, h = im.size
        px, bad = im.load(), []
        for y in range(h):
            for x in range(w) if y < MARGIN_Y or y >= h - MARGIN_Y else [*range(MARGIN_X), *range(w - MARGIN_X, w)]:
                if max(px[x, y][:2]) > 100:
                    bad.append((x, y))
        if bad:
            r.append("margin %d bright pixels, x %d..%d, y %d..%d" % (len(bad), min(b[0] for b in bad), max(b[0] for b in bad),
                                                                     min(b[1] for b in bad), max(b[1] for b in bad)))
    return r


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", choices=("run", "check", "list"))
    p.add_argument("--out", type=Path, default=ROOT / "build/dc/ui")
    p.add_argument("--vmu", type=Path)
    p.add_argument("--image", type=Path, default=ROOT / "build/dc/gdi/sasr.gdi", help="the disc with enlarged textures: build/dc/gdi-hires/sasr.gdi")
    p.add_argument("--language", type=int, default=1)
    p.add_argument("--timeout", type=int, default=280)
    p.add_argument("-v", action="store_true")
    p.add_argument("names", nargs="*")
    a = p.parse_args()
    a.out = a.out.resolve()
    if a.what == "run":
        run(a)
    elif a.what == "check":
        names = a.names or sorted(p.stem for p in a.out.glob("*.ui"))
        found = 0
        for n in names:
            r = check(a, n)
            found += len(r)
            for ln in r if r or a.v else ["fine"]:
                print(n, ln)
        print("%d pages, %d findings" % (len(names), found))
    elif a.what == "list":
        for q in quads(a.out / (a.names[0] + ".ui")):
            print("%08x %08x L%3d %s%d in %s out %s" % (q.key, q.root, q.layer, "qt"[q.kind], q.list, " ".join("%6.1f" % v for v in q.src), " ".join("%6.1f" % v for v in q.out)))


if __name__ == "__main__":
    main()
