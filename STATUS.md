# STATUS.md — measured progress

Source: `ninja` (SHA-1 gate), `ninja verify`, `ninja report`, `python3 tools/project.py progress`.

| Item | Value |
| ---- | ----- |
| ROM SHA-1 rebuild | identical (`8e89863a…`) |
| GNU-ld relink | all sections match |
| Functions (dsd) | 8,493 (main 8,466, ITCM 27) |
| Code bytes | 983,952 |
| Functions matched (objdiff 100 %, registered TU) | 1,850 |
| Code bytes matched | 43,590 (4.43 %) |
| Functions in C but unmatched | 0 tracked (near-misses: build/eur/reports/templates_nearmiss.jsonl) |
| Functions still original bytes (asm gaps) | 6,643 |
| Named functions | 22 (dsd/SDK defaults; no evidence entries yet) |
| Data recovered | none yet (all .rodata/.data/.bss in gap objects) |
| Overlays | none in this ROM |
| Compiler | 2.0/sp2p3 candidate (matches every templated TU; not yet discriminated) |

All 1,850 matches come from `templates.py --max 0x40` (generated tier,
`src/auto/`). Six `__sinit_*` lifts were rejected: they live in `.init` and
need C++ static-initialiser TUs (build/agents/rejected/).
