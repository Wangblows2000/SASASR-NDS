# 0002 — dsd analysis fixes needed for a byte-identical link

dsd v0.12.1 (with the two Sonic Rush patches in `tools/patches/`) was run as

```sh
dsd init -r extract/eur/config.yaml -o config/eur -b build/eur --allow-unknown-function-calls
```

Without `--allow-unknown-function-calls`, init aborts: `Local function call
from 0x0204f35a ... to 0x02061370 leads to no function`. With it, dsd inserts
9 `func_*_unk` placeholders. Three groups of problems were fixed by hand in
`config/eur/arm9/symbols.txt`. A gap-only link then reproduces the ROM SHA-1,
and the GNU-ld relink matches every section.

## 1. Thumb functions that start with `push; b <loop>` (5 functions)

dsd started these functions 4 bytes late, after the `b`. The `push`/`b` pair
was left orphaned.

| Correct start | Old (wrong) start |
| ------------- | ----------------- |
| 0x02061370 | 0x02061374 |
| 0x020631D4 | 0x020631D8 |
| 0x020661F4 | 0x020661F8 |
| 0x0209CA08 | 0x0209CA0C |
| 0x020BFA58 | 0x020BFA5C |

Fix: each function starts 4 bytes earlier, its size grows by 4, and the `_unk`
placeholder is removed. A dsd-side fix in function analysis would avoid this
for future re-inits. Not done yet.

## 2. Hand-written Thumb routine at 0x020EA6DC (setjmp-like)

This routine saves r4–r11, sp and lr into a stack frame. It ends with a
no-return `bl 0x020ea1f0` followed by `0000` padding at 0x020EA712. dsd's
analyser runs past the `bl` and rejects the padding. Fix:
`func_020ea6dc kind:function(thumb,size=0x36,unknown)`. The `unknown` flag
skips analysis.

## 3. ARM code inside `.rodata` and unterminated `$a`

`.rodata` (0x020EC25C–0x02102FC8) contains ARM code blocks, measured by
the density of AL-condition words:

| Range (approx.) | Content |
| --------------- | ------- |
| 0x020EDA5C–0x020EE45C | ARM code |
| 0x020EE65C–0x020EF05C | ARM code |
| 0x020F3A5C–0x020F805C | ARM code |
| 0x020F825C–0x020FA45C | ARM code (mixed) |

ARM `.text` functions at 0x02060164, 0x020602A0 and 0x020602E4 `bl` straight
into these blocks (0x020F9F94, 0x020EDA8C, 0x020EE44C). The blocks are
probably hand-written or specially placed routines (open research: what they
are and how the original LCF placed them).

dsd made the three call targets `func_*_unk` ARM functions, and each one put
an `$a` mapping symbol into `.rodata`. Nothing ends those `$a` regions. mwld
therefore treated the rest of `.rodata` as ARM code and created 42 ARM→Thumb
interworking veneers (12 bytes each, 0x1F8 in total) for the 49 Thumb
function pointers in later `.rodata` vtables. That shifted `.ctor`, `.data`
and `.bss` by 0x1F8 or 0x200.

Fixes:

- The three targets are now `arm_020eda8c` / `arm_020ee44c` / `arm_020f9f94`,
  of kind `label(arm)`.
- `tools/configure.py` runs `dsd delink -M` (all mapping symbols). Every data
  symbol now gets a `$d`, which ends the `$a` regions.

How it was found: the built `arm9.bin` had 0x1F8 extra bytes between the end
of `.rodata` and `.ctor`. Each 12-byte entry was
`ldr ip,[pc]; bx ip; .word target|1`. The targets were exactly the Thumb
functions referenced from `.rodata`; `.data` pointers were unaffected. The
mwld version made no difference: 1.2/sp3, 2.0/base…sp2p3 and dsi/1.1/1.6sp2
all gave the same result.

## 4. GNU relink: BLX to a NOTYPE label

The Thumb BLX at 0x02080192 targets `.L_020e7f00`, a secondary entry point
inside ARM `func_020e7ef4`. GNU ld applies interworking only to STT_FUNC
symbols, so it kept a BL with a different offset. mwld matched. Fix in
`tools/matching/gnu_relink.py` (`type_arm_call_labels`, cross-object: callers are often compiled TUs): in the relink copy
only, an even ARM label that a `R_ARM_THM_CALL` targets is retyped to STT_FUNC.

## Remaining analysis warnings

The init log has 86 "goes to middle of function" warnings. These are calls into
secondary entry points, which dsd turns into external labels. Most belong to
a few functions (`func_02095110` 18, `func_0206b4d4` 16, `func_020aa2f4` 13,
`func_02051b28` 10). Each one is either a hand-written routine with several
entry points, or a boundary error where two functions were merged. Check each
before matching those functions.
