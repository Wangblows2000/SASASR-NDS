# STATUS.md — measured progress

Source: `ninja` (SHA-1 gate), `ninja verify`, `ninja report`, `python3 tools/project.py progress`.

| Item | Value |
| ---- | ----- |
| ROM SHA-1 rebuild | identical (`8e89863a…`) |
| GNU-ld relink | all sections match |
| Functions (dsd) | 8,493 (main 8,466, ITCM 27) |
| Code bytes | 985,142 |
| Functions matched (registered TU, integrate.py count) | 7,767 (C 7,656, asm 108, asm_fallback 3) |
| Code bytes matched | 649,648 (65.94 %; C 634,464, asm 14,892, asm_fallback 292) |
| Unregistered main-module functions | 448 (217,662 bytes) before the last integration; 297 have near-miss drafts |
| Functions in C but unmatched | 0 tracked (near-misses: build/eur/reports/templates_nearmiss.jsonl) |
| Functions still original bytes (asm gaps) | 1,665 |
| Named functions | 50 (29 with evidence entries in symbol_evidence.yaml) |
| Data recovered | none yet (all .rodata/.data/.bss in gap objects) |
| Overlays | none in this ROM |
| Compiler | dsi/1.1 default (verified); 2.0/sp2p3 for library clusters via `// cc:` (research 0003) |

Matches come from generated tiers (`src/auto`, `src/clones`) and agent workers (`src/w*`) (generated tier,
`src/auto/`). Six `__sinit_*` lifts were rejected: they live in `.init` and
need C++ static-initialiser TUs (build/agents/rejected/).

Undercount: objdiff scores some ROM-verified functions below 100 % (e.g. Thumb `bl` to ARM
routines that the linker turns into `blx`, and `_fdiv` with its in-code table), so they are not counted.
