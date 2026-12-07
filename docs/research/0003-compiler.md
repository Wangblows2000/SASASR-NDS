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
