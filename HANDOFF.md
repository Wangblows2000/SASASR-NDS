# HANDOFF.md — current state and next actions

Branch: `claude/sasr-phase-b` (first branch in the repo; nothing on `main`).

## State

- Phase A done. Phase B infrastructure in place (PLAN.md).
- ROM rebuild identical (SHA-1 `8e89863a…`). GNU relink identical.
- Matched: 7,767 functions / 65.94 % code bytes (STATUS.md; commit 9acc7d5).
- Halted cleanly 2026-12-21. The tail workflow (chunks w240–w336, todo files
  in build/agents/) was stopped part-way. Every uncommitted src file was re-run
  through match.py and poolchk2: 39 passed and 9 failing drafts were moved out
  of src/. The 18 that integrate.py accepted are committed.
- Passing but not integrated: 18 BIOS SWI wrappers (src/asm/Halt.c, Sqrt.c,
  CpuSet.c, …; symbols at 0x02000080+) and 3 `__sinit_*` files (src/w105,
  src/w106). integrate.py does not register them yet; look at why next session.
  They are untracked.
- symbols.txt: func_0202399c (4-byte dead epilogue) was merged into
  func_02023614 (size 0x38c). Sources: generated tiers
  (`src/auto/`, `src/clones/`), agent workers `src/w1`..`src/w154`, `src/d1`,
  `src/r1`, hand asm in `src/asm/` and `src/asm_fallback/`.
- Session ended on a usage limit with workers w51–w53 stopped mid-list. Their
  matched files are integrated; unfinished drafts are in
  `build/agents/rejected/` (not committed).
- The compiler is the CW 2.0/DSi family; 1.2 is ruled out (research 0003).
  The default is `2.0/sp2p3`.

## Environment notes

- Tools are built locally into `tools/bin` (dsd 0.12.1 + patches, objdiff
  3.8.3, wibo 1.2.0). The Metrowerks bundle is in `tools/mwccarm` (gitignored,
  fetched by `bootstrap_session.sh`).
- The ROM symlink is `extract/baserom_sasr_eur.nds`. After a fresh clone, run
  `python3 tools/project.py extract eur` (part of bootstrap).
- `dsd init` must **not** be re-run blindly. It loses the manual fixes in
  docs/research/0002. If a re-init is ever needed, re-apply those fixes.

## Next actions

0. Agent loop (what produced most progress): make a worklist with
   `python3 tools/analysis/worklist.py --workers wN --min 0xc0 --max 0x180 --per 30`
   The 0xc0–0x180 and thumb 0x180–0x400 bands are exhausted. Remaining sources:
   (a) near-miss polish: `python3 tools/matching/nearmiss.py list` (sorted by diff);
       ~150 unmatched entries remain; the first ~180 smallest-diff entries were
       already given one polish pass (w109–w127). Best yield came from signature
       fixes (hidden extra args, narrow u16/u8 params, wrong constants).
   (b) larger thumb functions: `--min 0x400 --max 0x800 --per 8 --mode thumb`
       (~50 % yield, slow).
   (c) ARM `--mode arm`: mostly hand-written asm; convert with an `asm` function
       (CW syntax: condition before `s`, `streqh`, `ldmia`); a converter that
       emits matching CW asm from fdis output is worth adding to tools/.
   Leftover unattempted functions are listed in each build/agents/wN.txt. Give
   each worker docs/agents/AGENT_BRIEF.md, and integrate with step 1. Integrating
   means the ROM SHA-1 and the relink must both be rebuilt this run; never trust
   a stale `sha1.ok`, and never pipe the build through `tail` before deciding to
   commit (that once hid a link failure; fixed in f1d9989).
   A source file must never define a global at file scope unless a `// bss:` or
   `// data:` header in its first 3 lines covers it (link collides otherwise).
   Open items: `main` (CW emits undefined `__main`/`_main`); the sizes of the
   ARM memcpy/memmove symbols func_020d5368/func_020d5658; helper 0x020e8c7c
   (`_fdiv`?) and 0x020e7668 (int->double, `_dflt`?) unnamed; `_dadd`/`_dsub`
   branch into each other plus 24 unnamed bytes at 0x020e6e34; func_020e7d34
   and `_u32_div_f` match as asm but contain inner entry points (`_ll_sdiv`,
   `.L_020e8170`) other code calls, so they stay delinked; func_020d0f70 (SHA-1)
   asm reads its K constants pc-relative from unnamed bytes 0x020d0f60..6f;
   three matching `__sinit_*` files (src/w105, src/w106) are in `.init` and
   match.py cannot promote them until a C++ static-initialiser TU path exists.

1. After any new generated/agent output, integrate:
   ```sh
   export PATH=$PWD/tools/bin:$PATH
   python3 tools/matching/integrate.py && ninja && ninja verify && ninja report
   python3 tools/project.py progress
   ```
   Then commit. If the SHA-1 fails, use `python3 tools/matching/rom_diff.py`.
   It misses pool-constant addend errors, so also diff `build/eur/build/arm9.bin`
   against `extract/eur/arm9/arm9.bin` directly.
2. Done: templates up to 0x80. Next: re-run `clone_dups.py` + `paramclone.py` on the larger matched corpus; try `templates.py --max 0x100`.
3. Make `tools/ghidra/*` work for a module without overlays, then generate drafts.
4. Start agent work on the `main-sdk` task (NitroSDK 5.x, low `.text`) and the
   `main-rt` task (CW runtime/MSL near 0x020D0000–0x020EA714). Workers follow
   docs/agents/AGENT_BRIEF.md.
5. Research tasks on the board: `rodata-arm`, `midcalls`, `dsd-pushb`.

## Known pitfalls

- `match.py` masks relocated words, so a wrong symbol or addend still byte-matches.
  Only the ROM SHA-1 catches it (example: `data_0211395c` vs `data_0211395d`).
- `__sinit_*` functions are in `.init`. `match.py --promote` refuses them; they
  need C++ static-initialiser TUs.
- Byte-exact but blocked: func_02089994 needs one TU with func_02089a94/func_02089abc (shared
  defined global data_02120374); func_020159d0 is a C++ ctor that matches only under its mangled
  name; func_0201ac04 and func_020c2e50 match bytes but not literal-pool order. Drafts are kept
  out of src.
- Near-miss queue: rebuild from `python3 tools/matching/nearmiss.py list` (closest first),
  excluding functions registered in delinks.txt.

## Known non-shiftable asm (fix before any shiftable build)
- src/asm/_fadd.c, _fsub.c, _dadd.c, _dsub.c: each has one branch into the middle of
  its partner routine, encoded as a raw `dcd` word because CW inline asm cannot name
  another function's internal label. Bytes are exact (ROM SHA-1 + relink pass), but
  the words are position-dependent. Fix: add label symbols at the branch targets or
  emit the pair as one TU. Same blocker: _ll_sdiv (inside func_020e7d34) and _ll_udiv.
- Exception-runtime helpers func_020ea43c/474/508/574 match only with
  `-Cpp_exceptions on`; blocked on naming __end__catch (func_020ea288) /
  __rethrow (func_020ea6dc) and on the extra .exceptix sections.
