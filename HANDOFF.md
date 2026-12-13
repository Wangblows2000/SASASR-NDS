# HANDOFF.md — current state and next actions

Branch: `claude/sasr-phase-b` (first branch in the repo; nothing on `main`).

## State

- Phase A done. Phase B infrastructure in place (PLAN.md).
- ROM rebuild identical (SHA-1 `8e89863a…`). GNU relink identical.
- Matched: 6,828 functions / 51.61 % (STATUS.md). Sources: generated tiers
  (`src/auto/`, `src/clones/`), agent workers `src/w1`..`src/w103`, `src/d1`,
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
   The 0xc0–0x180 band is exhausted; use --min 0x180 --max 0x400 --per 10.
   Leftover unattempted functions are listed in each build/agents/wN.txt.
   (w51–w53 lists cover func_0200a1d0..func_02036e98 and were only partly done;
   rerun worklist.py, it skips matched functions), give each worker
   docs/agents/AGENT_BRIEF.md, and integrate with step 1. Integrating means the
   ROM SHA-1 and the relink must both be rebuilt this run; never trust a stale
   `sha1.ok`.
   Open items: `main` (CW emits undefined `__main`/`_main`), the sizes of the
   ARM memcpy/memmove symbols func_020d5368/func_020d5658, a symbol for
   func_020cb724's link-time-constant pool word at 0x020cb76c, and names for
   helpers 0x020e8c7c (`_fdiv`?), 0x020e8380 (`_ffixu`?), 0x020e7668.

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
