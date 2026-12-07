# CLAUDE.md — resume protocol (read first, every session)

Sonic & Sega All-Stars Racing (DS, EUR `CS3P`) matching decompilation. Goal:
C/C++ that rebuilds the ROM byte for byte. Progress means verified matched
code bytes and nothing else. Full guide: **AGENTS.md**. Current state:
**HANDOFF.md** and STATUS.md. Roadmap: PLAN.md.

## Resume

```sh
cd <repo>
export PATH=$PWD/tools/bin:$PATH
python3 tools/tasks.py brief
```

Fresh machine or fresh clone (no `tools/bin`, no `build/`):
`bash tools/bootstrap_session.sh /path/to/rom.nds`. This builds dsd, objdiff
and wibo, fetches the Metrowerks bundle, then extracts and builds.

## Rules

- One writer integrates: `integrate.py`, `delinks.txt`, `configure.py`,
  `ninja`, `git`. Workers write only to `src/<agent>/` and report
  `OK <symbol> <path>` lines to `build/agents/<agent>.txt`.
- Verify a function with `python3 tools/matching/match.py <file.c>`. It must
  exit 0 and print an `OK` line.
- Before a commit:
  - `ninja` must produce `build/eur/sasr_eur.sha1.ok`;
  - `ninja verify` must print `RESULT: all sections match`.
- Never commit the ROM, `extract/`, `build/`, Metrowerks files or decompiler
  output.
- Work on a branch. Never force-push.
- Before ending a session, update HANDOFF.md and STATUS.md with measured
  numbers.
