# STATUS.md — measured progress

Source: `ninja` (SHA-1 gate), `ninja verify`, `ninja report`, `python3 tools/project.py progress`.

| Item | Value |
| ---- | ----- |
| ROM SHA-1 rebuild | identical (`8e89863a…`) |
| GNU-ld relink | all sections match |
| Functions (dsd) | 8,493 (main 8,466, ITCM 27) |
| Code bytes | 983,952 |
| Functions matched (objdiff 100 %, registered TU) | 3,190 |
| Code bytes matched | 75,350 (7.66 %) |
| Functions in C but unmatched | 0 tracked (near-misses: build/eur/reports/templates_nearmiss.jsonl) |
| Functions still original bytes (asm gaps) | 5,303 |
| Named functions | 22 (dsd/SDK defaults; no evidence entries yet) |
| Data recovered | none yet (all .rodata/.data/.bss in gap objects) |
| Overlays | none in this ROM |
| Compiler | 2.0/sp2p3 candidate (matches every templated TU; not yet discriminated) |

All matches come from generated tiers (`templates.py --max 0x80`, `paramclone.py`, `clone_dups.py`) (generated tier,
`src/auto/`). Six `__sinit_*` lifts were rejected: they live in `.init` and
need C++ static-initialiser TUs (build/agents/rejected/).
