# HANDOFF.md — current state and next actions

Branch: `claude/sasr-phase-b` (first branch in the repo; nothing on `main`).

## State

- Phase A done. Phase B infrastructure in place (PLAN.md).
- ROM rebuild identical (SHA-1 `8e89863a…`). GNU relink identical.
- Matched: see STATUS.md (all from generated tiers: `src/auto/`,
  `src/clones/`).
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
