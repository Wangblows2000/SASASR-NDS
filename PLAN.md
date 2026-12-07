# PLAN.md — roadmap

Measured state: STATUS.md. Continuation notes: HANDOFF.md.

## Phase A — baseline (done)

- ROM identified (docs/research/0001). Extract and rebuild round-trip
  reproduces the SHA-1.
- Sonic Rush tooling studied and ported. Rush-specific assumptions were
  removed; the overlay paths are dormant.
- dsd v0.12.1 builds the project after the analysis fixes in
  docs/research/0002. A gap-only link reproduces the SHA-1, and the GNU relink
  matches all sections.

## Phase B — infrastructure (in progress)

1. [x] Function inventory: dsd `symbols.txt` gives 8,493 functions;
   `project.py functions` → `build/eur/reports/functions.csv`.
2. [x] Reproducible ROM verification: `ninja` (SHA-1 gate) and
   `ninja verify` (GNU relink). Per-function byte oracle: `match.py`.
3. [x] Progress tracking: `ninja report` + `project.py progress` + the
   `tasks.py` board. Near-miss DB: `nearmiss.py` (`nearmiss/db.jsonl`).
4. [x] Agent ownership and integration rules: AGENTS.md §6–7,
   docs/agents/AGENT_BRIEF.md.
5. [ ] Compiler identification beyond leaf functions
   (`tools/matching/cc_discriminate.py`, docs/research/0003).
6. [ ] Fix `tools/ghidra/*` for a module without overlays, then generate
   drafts.
7. [ ] Fix the dsd analysis bug for `push; b` Thumb functions (0002 §1) in a
   new patch under `tools/patches/`, so a re-init does not need manual fixes.

## Phase C — decompilation

Order of attack:

1. **Generated tiers** (no agent tokens): `templates.py` (done once, up to
   0x40 bytes), then `paramclone.py`, `clone_dups.py`, and
   `templates.py --max 0x80`.
2. **Library identification.** NitroSDK 5.x lives in the low `.text`
   (crt0 at 0x02000800). The CW runtime and MSL sit near the end of `.text`
   (`__FindExceptionTable` ≈ 0x020EA688, setjmp-like routine 0x020EA6DC).
   Name them with `sdk_ident.py` using reference objects. Keep hand-written
   SDK asm in `src/asm/`.
3. **Game code by subsystem.** Use the call graph (`analysis/callgraph.py`)
   and string or asset references. Look for C++ class clusters: vtables in
   `.rodata` and `__sinit_*` constructors in `.init`.
4. **Data.** `.rodata`/`.data` ownership follows matched TUs. Vtables and
   string tables go with their classes.

Open research:
- the ARM code blocks inside `.rodata` (0002 §3): what they are and how the
  LCF placed them;
- the 86 mid-function call targets (0002, remaining warnings);
- C++: whether mwcc's C++ mode reproduces the vtable and constructor layout;
- the ARM7 binary (currently copied verbatim).

## Phase D — organisation

Move integrated TUs from `src/auto`, `src/<agent>` into `src/libs/...` and
`src/game/<System>/` (docs/source-organization.md). Do this in batches; each
batch must pass `ninja`, `ninja verify` and `ninja report` before it is
committed.
