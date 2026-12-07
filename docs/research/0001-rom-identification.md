# 0001 — ROM identification and binary layout

Measured from the base ROM with `tools/ndslib`, `dsd rom extract` and the ARM9
module parameters. Nothing here is assumed from Sonic Rush.

## Identity

| Field | Value |
| ----- | ----- |
| Title (header) | `SEGA RACING` |
| Game code / maker | `CS3P` / `8P` (Sega), Europe |
| ROM version | 0 |
| Unit code | 0 (NDS; not DSi-enhanced) |
| Size | 67,108,864 bytes (used: 0x03E9C620) |
| SHA-1 | `8e89863a57e67aedb4cdfa637bc703adfae170ea` |
| SHA-256 | `32471cfb50d4d8c536f3fefe884662401468e902e6dac5434b9a77da3319a01b` |
| Header CRC (0x15E) | 0xE4D2 |
| Secure-area CRC (0x6C) | 0xFB8C (restored by `fix_header.py`, see config/versions.yaml) |

The secure area is decrypted. `dsd rom extract` → `dsd rom build` reproduces
the SHA-1 (`project.py verify eur`, "ROM round-trip from extract").

## ARM9

| Item | Value |
| ---- | ----- |
| ROM offset / size | 0x4000 / 0x11C158 |
| Load / entry | 0x02000000 / 0x02000800 |
| Autoload callback | 0x02000A74 |
| Module params (build info) | arm9 + 0xB88 |
| Compressed | no |
| NitroSDK build version | 0x05037533 (NitroSDK 5.x era, 2010) |
| Overlay table | **empty — no ARM9 or ARM7 overlays** |

Module parameters: autoload list 0x0211C140–0x0211C158, autoload start
0x021141C0, BSS 0x021141C0–0x0212CE60.

Main-module sections (`config/eur/arm9/delinks.txt`, from `dsd init`):

| Section | Range | Notes |
| ------- | ----- | ----- |
| `.text` | 0x02000000–0x020EA714 | ~97 % Thumb by function count |
| `.exceptix` | 0x020EA714 (empty) | CW C++ exception index |
| `.init` | 0x020EA714–0x020EC25C | `__sinit_*` static initialisers (C++) |
| `.rodata` | 0x020EC25C–0x02102FC8 | contains ARM code blocks, see 0002 |
| `.ctor` | 0x02102FC8–0x021030CC | 65 static-constructor pointers |
| `.data` | 0x021030E0–0x021141C0 | |
| `.bss` | 0x021141C0–0x0212CE60 | |

Autoloads: ITCM 0x01FF8000 (0x7F10 bytes, 27 functions: 20 ARM, 7 Thumb),
DTCM 0x027E0000 (0x60 bytes data).

The game is (at least partly) C++: `.ctor`, `.init`/`__sinit_*`,
`__FindExceptionTable` and vtables of Thumb function pointers in `.rodata`.

## ARM7

ROM offset 0x120200, size 0x23708, load/entry 0x02380000. Not configured in
dsd; the build copies it verbatim.

## Function inventory (dsd init, after 0002 fixes)

| Module | Functions | Code bytes |
| ------ | --------- | ---------- |
| main | 8,466 (≈265 ARM, ≈8,200 Thumb) | 951,448 |
| itcm | 27 | 32,504 |
| total | 8,493 | 983,952 |

Live numbers: `python3 tools/project.py progress`.
