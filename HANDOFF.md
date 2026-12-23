# HANDOFF.md — current state and next actions

Branch: `source-merge`, started from `main` (one C file per function). Purpose: see README.md.

## State

- Every function outside the secure area is built from source: 8,473 of 8,491 (STATUS.md).
  ROM SHA-1 `8e89863a…` and the GNU relink are identical.
- The 18 BIOS call wrappers in the secure area (0x02000000–0x02000800) stay as original bytes.
  Matching asm for them exists only as untracked files in src/asm/ (Halt.c, …).
- Matching bytes is not the same as knowing the source. docs/inferred_sources.md lists the
  functions whose C is contrived, or one of several spellings that match.
- Sources are merged into 1,303 files with shared headers (docs/source-organization.md). The file
  boundaries are inferred. 524 files in `*_parts/` could not be merged yet, and 115 `X_2`, `X_3`
  files hold the rest of a file `X` that is split by one of them.

## Environment notes

- Tools are built locally into `tools/bin` (dsd 0.12.1 + patches, objdiff
  3.8.3, wibo 1.2.0). The Metrowerks bundle is in `tools/mwccarm` (gitignored,
  fetched by `bootstrap_session.sh`).
- The ROM symlink is `extract/baserom_sasr_eur.nds`. After a fresh clone, run
  `python3 tools/project.py extract eur` (part of bootstrap).
- `dsd init` must **not** be re-run blindly. It loses the manual fixes in
  docs/research/0002. If a re-init is ever needed, re-apply those fixes.
- Count progress with `python3 tools/analysis/coverage.py`; objdiff undercounts (STATUS.md).
- wibo must run mwccarm with 53-bit x87 precision (`tools/utilities/wibo_fpu53.py`, called by
  configure.py). Without it some switch statements compile to the wrong tree or table.
- The ROM's exception table is empty, but six C++ runtime functions need exceptions-on code.
  `tools/utilities/lcf_consts.py` keeps the tables out of the link, and match.py rejects an object
  that has one unless the file says `// exception-table: not linked`.

## Next actions

1. Merge the `*_parts/` files into their parent, then join the `X_2` pieces. Replace the many
   `Unk…` struct copies and pointer casts with the real types.
2. Recover data: .rodata, .data and .bss still come from gap objects.
3. Find the compiler version per library. Several files need dsi/1.2, and their neighbours match
   with 1.1 and 1.2 alike, so whole modules may be 1.2 or later.
4. Shiftable build: not tested. Check src/asm/ and unnamed constants in code before trying.

After any source change:
```sh
export PATH=$PWD/tools/bin:$PATH
python3 tools/matching/integrate.py && ninja && ninja verify && ninja report
python3 tools/analysis/coverage.py
```
Commit only if the SHA-1 and the relink were rebuilt and passed in this run. If the SHA-1 fails,
use `python3 tools/matching/rom_diff.py`; it misses pool-constant addend errors, so also compare
`build/eur/build/arm9.bin` with `extract/eur/arm9/arm9.bin`. Rules for agents: docs/agents/AGENT_BRIEF.md.

## Known pitfalls

- `match.py` masks relocated words, so a wrong symbol or addend still byte-matches. Only the ROM
  SHA-1 catches it.
- A file must not define a global unless a `// bss:` or `// data:` header in its first 3 lines
  covers it, and the header must end at the next symbol's address.
- A file whose .text starts before its function (a static in the code section) needs a hand-written
  delinks entry: see src/w730/func_01ff8118.c. `--promote` would shift the module.
- symbols.txt entries flagged `unknown` are easy to miss when counting; `__rethrow` was one.
