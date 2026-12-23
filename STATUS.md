# STATUS.md — measured progress

Source: `ninja` (SHA-1 gate), `ninja verify`, `ninja report`, `python3 tools/analysis/coverage.py`.

| Item | Value |
| ---- | ----- |
| ROM SHA-1 rebuild | identical (`8e89863a…`) |
| GNU-ld relink | all sections match |
| Functions (dsd) | 8,491 (main 8,464, ITCM 27), 985,144 code bytes |
| Functions built from source | 8,473 (C 8,326, asm 144, asm_fallback 3) |
| Code bytes built from source | 985,068 (99.99 %; C 962,638, asm 22,138, asm_fallback 292) |
| Functions kept as original bytes | 18 BIOS call wrappers (76 bytes) in the secure area 0x02000000–0x02000800, by design |
| Byte-exact, but C partly inferred or contrived | listed in docs/inferred_sources.md |
| Named functions | 56 (29 with evidence entries in symbol_evidence.yaml) |
| Data recovered | almost none: .rodata/.data/.bss are still original bytes, except globals a source file defines |
| Overlays | none in this ROM |
| Compiler | dsi/1.1 default; dsi/1.2 for a few files, 2.0/sp2p3 for library clusters via `// cc:` (research 0003) |

"Built from source" means: match.py reports the same bytes, the file is registered in delinks.txt,
and the ROM SHA-1 and the relink both pass with it linked in.

objdiff undercounts. It scores about 300 of these functions below 100 % although the linked ROM is
identical, so `ninja report` and `project.py progress` show about 83 % of code bytes. The few that
were sampled differ only in how labels, `bl`/`blx` and in-code tables are displayed.
