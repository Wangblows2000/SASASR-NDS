# AGENTS.md — Sonic & Sega All-Stars Racing (DS, EUR `CS3P`) matching decompilation

Entry point for any person or AI agent working here. Read it before changing
anything. Where this file and the code disagree, the code in `tools/` and
`config/` is authoritative. `CLAUDE.md` is the short resume protocol.

The workflow and most tools come from the Sonic Rush decompilation
(github.com/Wangblows2000/Sonic-Rush-Decomp). They were adapted to this ROM and
contain no Rush symbols, addresses or settings. Differences from Rush are
listed in §9.

## 1. Goal and the definition of "matched"

The goal is C (C++ where the original was C++) that rebuilds the EUR ROM byte
for byte: SHA-1 `8e89863a57e67aedb4cdfa637bc703adfae170ea`.

**Progress means verified matched code bytes. Nothing else counts.** A
function is matched only when all of these hold:

1. `python3 tools/matching/match.py src/<dir>/<symbol>.c` exits 0 and prints
   `OK` for every function in the file. Relocated fields are masked; every
   other byte and the length must be equal.
2. The file is registered as its own TU in `config/eur/arm9/**/delinks.txt`.
3. The full ROM builds and `build/eur/sasr_eur.sha1.ok` is newer than
   `build/eur/sasr_eur.nds`.
4. `ninja verify` passes (the independent GNU-ld relink).
5. objdiff reports 100 % for the function in `build/eur/report.json`.

`tools/project.py progress` and `tools/tasks.py brief` read only
`build/eur/report.json`. "Implemented in C" and "matched" are separate states.
Agent reports, renames and near-misses never count as progress.

## 2. Layout

ROM facts are in docs/research/0001-rom-identification.md. In short:
- main ARM9 runs 0x02000000–0x0212CE60. `.text` ends at 0x020EA714, followed
  by `.init`, `.rodata`, `.ctor`, `.data` and `.bss`.
- ITCM (27 functions) and DTCM (data only) are autoloads.
- There are no overlays. ARM7 is built from the original bytes.
- Code is about 97 % Thumb and partly C++.

| Path | Committed | Contents |
| ---- | --------- | -------- |
| `config/versions.yaml` | yes | ROM identity, header fix-ups |
| `config/eur/compilers.yaml` | yes | compiler/linker versions and flags |
| `config/eur/arm9/{config.yaml,symbols.txt,relocs.txt,delinks.txt}` + `itcm/`, `dtcm/` | yes | dsd project. Do not hand-edit `hash:` values. |
| `config/eur/symbol_evidence.yaml` | yes | evidence for every non-default name (create on first rename) |
| `src/` | yes | merged source files by system (docs/source-organization.md) |
| `include/` | yes | `nitro/types.h` plus shared headers by system |
| `nearmiss/db.jsonl` | yes | best failed attempt per symbol |
| `state/tasks.json` | yes | task board |
| `docs/research/` | yes | numbered findings (README.md is the index) |
| `tools/` | yes | all tooling |
| `tools/bin/`, `tools/src/`, `tools/mwccarm/` | **no** | built dsd/objdiff/wibo, Metrowerks bundle |
| `extract/` (except README), `build/`, `ghidra/` | **no** | ROM, extraction, build output |

## 3. Build

```sh
export PATH=$PWD/tools/bin:$PATH
python3 tools/configure.py eur   # writes build.ninja
ninja                            # delink -> compile -> mwld -> ROM -> SHA-1 gate
ninja verify                     # GNU-ld relink check
ninja report                     # objdiff report.json
python3 tools/project.py progress
```

Steps:
1. `dsd delink -M`. `-M` is required, see research 0002.
2. `dsd lcf`.
3. mwcc runs per registered TU through wibo.
4. mwld links with `-m Entry`.
5. `dsd rom config` and `dsd rom build`.
6. `fix_header.py`.
7. `sha1check.py`.

Code that has not been decompiled is linked from dsd gap objects, which hold
the original bytes. Every commit is therefore byte-perfect.

Fresh machine: `bash tools/bootstrap_session.sh /path/to/rom.nds`. It
installs the tools, builds dsd/objdiff/wibo (`tools/setup_tools.sh`),
downloads the Metrowerks bundle (verified by SHA-256), extracts and builds.

## 4. Source conventions

- Source files hold several functions in address order. A function's name is
  exactly its `symbols.txt` name. Shared types and prototypes are in
  `include/<same path>.h`. New drafts still use one function per file, which is
  what `match.py` checks; check a merged file with the full build (§1.3, §1.4).
- No two source files may share a base name: the linker script uses base names.
- Agents write to `src/<agent>/`. The lead moves verified files into the
  system tree described in docs/source-organization.md.
- Use `#include <nitro/types.h>`. Declare callees by their `symbols.txt`
  names and globals as `extern T data_XXXXXXXX;`. Define a global in a TU
  only when the code proves the original TU owned it (duplicate literal-pool
  word for its address, docs/research/0003-compiler.md); then add a
  `// bss|data: 0xSTART-0xEND` header so the TU's delinks entry owns it.
- Thumb functions go between `#pragma thumb on` and `#pragma thumb reset`.
- Per-file flags: a `// flags: …` line within the first three lines. Prefer
  pragmas.
- `asm` functions need a `// asm: <reason>` header and live in `src/asm/`
  (C impossible) or `src/asm_fallback/` (C not yet matched).
- Generated tiers: `src/auto/` (templates.py, paramclone.py, ghidra_tier.py)
  and `src/clones/` (clone_dups.py).
- Write your own C. Do not paste Ghidra drafts or copy code from other
  projects. Only this ROM's bytes decide.

## 5. Matching a function

```sh
python3 tools/matching/match.py src/<dir>/<symbol>.c              # default compiler/flags
python3 tools/matching/match.py src/<dir>/<symbol>.c --cc 2.0/sp2  # other compiler dir
python3 tools/matching/similar.py --for <symbol>                    # closest matched sibling
python3 tools/matching/nearmiss.py save|get <...>                   # keep the best attempt
```

Inputs: disassemble `extract/eur/arm9/arm9.bin` (base 0x02000000) with
capstone. Callees and globals are in `relocs.txt`. Ghidra drafts are reading
aids only (`tools/ghidra/`, still Rush-shaped, see PLAN.md).

The codegen levers are the same family as in Rush: optimiser pragmas,
statement order, temporaries, signedness, inline functions and struct
layout. Record a hard case in `docs/research/` and keep the closest attempt
with `nearmiss.py save`.

## 6. Integration (single writer)

Only the lead runs `tools/matching/integrate.py`, edits `delinks.txt`, runs
`configure.py`, `ninja`, and `git`. Workers:
- write only in `src/<agent>/`;
- verify with `match.py`;
- delete files that do not match;
- report `OK <symbol> <path>` lines to `build/agents/<agent>.txt`;
- never edit `config/`, `tools/` or `docs/`.

Integration cycle:

```sh
python3 tools/matching/integrate.py      # register every src/**/*.c that passes match.py
ninja && ninja verify && ninja report
python3 tools/project.py progress
git add -A src config && git commit
```

If the SHA-1 breaks after integration, use `tools/matching/eject_diffs.py`
(fast) or `bisect_rom.py` (slow) before committing. Never commit a failing
ROM.

## 7. Task board

`state/tasks.json`, through `python3 tools/tasks.py`:
`brief | list [-p] | claim <id> <agent> | release <id> | done <id> | note <id> "…" | add "title" --module main --start 0x.. --end 0x..`.
Claim a task before starting it. Each address range has exactly one owner.

## 8. Renames

Use `tools/analysis/rename.py` with a CSV `old,new,module,evidence`. Every
non-default name needs an entry in `config/eur/symbol_evidence.yaml` with
status `confirmed` (strings, SDK byte identity, or unambiguous behaviour) or
`tentative`. Tentative names keep an `_Unk_` marker.

## 9. Differences from Sonic Rush

- No overlays. `ov000`/`ov001` logic in the copied tools is dormant, and
  `gnu_relink.py` and `compiler_sweep.py` skip it.
- NitroSDK 5.x and probably the CW for NDS 2.0 family. The default compiler is
  `2.0/sp2p3`. It is not yet verified on non-trivial code.
- About 97 % Thumb, plus C++. Expect mangled names, vtables in `.rodata`,
  `__sinit_*` in `.init` and `.ctor`.
- `dsd delink -M` is mandatory (research 0002).
- `tools/ghidra/` scripts still assume Rush's overlays. Fix them before use.

## 10. Safety

Never commit:
- ROMs, BIOS or firmware;
- anything under `extract/`;
- dsd asm listings, Ghidra projects, exports or decompiler drafts;
- Metrowerks files.

Check `git status` before every commit. Never force-push. Never weaken
`match.py`, the SHA-1 gate or the relink check to make a build pass.
