# 0003 — Compiler identification

Method: `tools/matching/cc_discriminate.py` re-runs `match.py` with every
installed compiler on a sample of matched non-leaf TUs. The sample is 40
random `src/auto/` files that make calls, so they have prologues, epilogues
and argument set-up.

| Compiler | Pass |
| -------- | ---- |
| 1.2/b56 | 5/40 |
| 1.2/base, sp2, sp2p3 | 6/40 |
| 1.2/sp3, sp4 | 13/40 |
| 2.0/base … 2.0/sp2p4 (10 builds) | 40/40 |
| dsi/1.1 … dsi/1.6sp2 (9 builds) | 40/40 |

Conclusions:
- CodeWarrior 1.2 is ruled out. This fits NitroSDK 5.x (0x05037533).
- Small functions do not separate the 2.0 and DSi builds. The default stays at
  `2.0/sp2p3`; the full-ROM SHA-1 is identical with it.
- Next discriminators: larger functions with switch tables, long Thumb
  branches, 64-bit maths, inlined memcpy and C++ constructors. Re-run with
  `--glob` on agent-matched files once they exist.

The linker is `2.0/sp2p3`. The gap link is identical with every mwld version
tested (1.2/sp3, 2.0/base, sp1p5, sp2, sp2p3, dsi/1.1, dsi/1.6sp2), so
linking does not discriminate either.

## Update — agents' larger functions decide it

Workers w1–w3 matched 133 functions with control flow (0x20–0xA0 bytes).
Most of them match only with **dsi/1.1**, and every DSi build tested (1.1, 1.2,
1.3, 1.6sp1, 1.6sp2) behaves the same. CW 2.0 differs in several ways:

- it strength-reduces indexed loops into pointer increments;
- it reloads repeated pool constants instead of keeping them in callee-saved
  registers;
- it uses `sub sp` where the ROM reuses the pushed r3 slot;
- it does no tail-merging.

`recheck.py --cc dsi/1.1` over the 3,190 TUs already registered:
3,163 match. The other 27 match **only** with 2.0/sp2p3 (dsi/1.x: 3/27). They
fall into address clusters:
- 0x020601E4–0x02060438 (ARM, the functions that call the ARM blocks in
  `.rodata`);
- 0x0206C5D4–0x0206C600;
- 0x02076684–0x0208159C;
- 0x0208D320;
- 0x020B4F60, 0x020BB42C, 0x020CC6E8, 0x020D076C.

These are most likely prebuilt middleware or library objects built with
CW 2.0.

Decisions:
- The default compiler is now `dsi/1.1`.
- Files can set their compiler with a `// cc: <version>` line in their first
  three lines, which both `match.py` and `configure.py` read. The 27 files
  carry `// cc: 2.0/sp2p3`.
- If more 2.0-only functions turn up in those clusters, they confirm the
  library boundary. Record them here, then add a `rules:` glob once they move
  to `src/libs/...`.

C++ evidence:
- Virtual calls match only when written as a real `virtual` call in
  `-lang c++` (`// flags: … -lang c++`, with `extern "C"` on the function and
  its callees). Plain C puts the vtable load in the wrong order.
- 4-byte handle/hash structs are passed by value.
- Guarded static locals use `flag & 1` / `flag |= 1`.

Checked claim: one worker said `match.py` cannot mask a Thumb `bl`→`blx`
conversion. That is false. `extract_symbol` masks the H/X bit for
`R_ARM_THM_CALL`, and the remaining diff in func_0200cc04 was register order.

## Size-optimised module (measured, worker w20)

The C++ module at about 0x02063xxx–0x02065xxx matches only with `-O4,s` (a `// flags:` line per file). Under `-O4,p`, frames used `push {r3,r4,lr}; sub sp,#4` instead of `push {r2,r3,r4,lr}`, and bitfield stores lacked `bics`+`orr`. Under `-O4,s`, `static inline` helpers are emitted out of line and 8-byte struct copies call a helper. Other modules may also be `,s`; if a frame push includes dummy low registers, try `-O4,s`.

## Soft-float helper names (confirmed from byte-matched callers)

_fgr 0x020e7a30, _fls 0x020e7af4, _fleq 0x020e7a8c, _fgeq 0x020e79d4, _feq 0x020e7b50, _fneq 0x020e7bb8, _ffix 0x020e834c, _ffltu 0x020e7cec, _fmul 0x020e85e8 (evidence in config/eur/symbol_evidence.yaml). Still unnamed: 0x020e8c7c (likely _fdiv), 0x020e8380 (likely _ffixu); name them only once a matched caller confirms them.

## Duplicate literal-pool entries = global defined in the same TU (measured)

When a function loads `&data_X` from two pool words, the original TU defined data_X. With `extern T *data_X;` (or a tentative definition) dsi/1.1 shares one pool word. With a real definition (`T *data_X = 0;`, placed in .bss) the uses and the address-taken argument get separate words. Verified on func_02089abc: TU with `.bss start:0x02120374 end:0x02120378` builds a byte-identical ROM and passes the GNU relink check. `match.py --promote` reads `// bss|data|rodata: 0xA-0xB` header lines into the TU's delinks entry.
