"""The race settings (RaceSetup, 0x13c bytes at gGameData+0xacc) used by race_dc.py and race_ds.py."""
import struct

FIELDS = dict(type=0x3c, racers=0x40, laps=0x44, ai=0x48, pickups=0x4c, traps=0x50, timeLimit=0x54, env=0xbc,
              track=0xc0, layer=0xc4, pickup=0xc8, mission=0xcc)
BYTES = dict(missionTraps=0xfe, hitTraps=0xff, noAllStar=0x101, demo=0x102, intro=0x103, infinite=0x108, index=0x10c)


def build(spec, address=None):
    """spec: "type=0,env=1,track=0,chars=0/1/2/3/4/5,..."; unnamed fields as GameData_ResetRaceSetup sets them."""
    b = bytearray(0x13c)
    w = lambda o, v: struct.pack_into("<i", b, o, v)
    kv = dict(x.split("=") for x in spec.split(",") if x)
    if "hex" in kv:     # a mission; "name" is the symbol of the track name
        b = bytearray.fromhex(kv["hex"])
        struct.pack_into("<I", b, 0xb8, address(kv["name"]))
        return bytes(b)
    n = int(kv.get("racers", 6))
    chars = [int(x) for x in kv.pop("chars", "5/1/0/3/4/6/7/8").split("/")]
    ctl = [int(x) for x in kv.pop("ctl", "0/1/1/1/1/1/1/1").split("/")]
    w(0x40, 6), w(0x44, 3), w(0x4c, 1), w(0x50, 1), w(0xbc, 1), w(0xc4, -1)
    for i in range(n):
        w(0x58 + 4 * i, ctl[i])
        w(0x78 + 4 * i, chars[i])
    for i in range(1, 11):
        w(0xd0 + 4 * i - 4 + 0, i * 10)
    for o in (0xfc, 0xfd, 0xfe, 0x109):
        b[o] = 1
    for k, v in kv.items():
        if k in FIELDS:
            w(FIELDS[k], int(v, 0))
        else:
            b[BYTES[k]] = int(v, 0)
    return bytes(b)
