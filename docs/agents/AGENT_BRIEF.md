# Agent brief — Sonic & Sega All-Stars Racing matching decompilation (shared by all matching agents)

Most functions are still original bytes (see STATUS.md). Worker task: write
matching C for the unmatched functions in your assigned list/range. Small
branch-free functions were already done by templates.py; yours have control flow.

Style: terse caveman reports (answer first, no fluff, keep every technical fact).
Principle: forward implementation first — produce verified matching C, not bookkeeping.

## Setup (already done; do not reinstall)
- Repo root is the cwd for all commands.
- `export PATH=$PWD/tools/bin:$PATH` before every command (dsd, wibo, objdiff-cli).
- Compiler: default dsi/1.1 (config/eur/compilers.yaml). A few library clusters need `// cc: 2.0/sp2p3` as a header line (match.py and the build honour `// cc:`); try it if dsi/1.1 is close but loops/constants differ. Code is ~97 % Thumb and partly C++ (.ctor/.init/__sinit present).
- ROM extracted under extract/eur (read-only). Function table: config/eur/arm9/**/symbols.txt (read-only).

## Known idioms (from earlier workers, docs/research/0003)
- Virtual calls: real C++ (`// flags: <default flags> -lang c++`, `struct C { virtual ... }`, `extern "C"` on your function and callees). Plain C mis-orders the vtable load.
- 4-byte handle/hash structs are passed by value (`push {r0-r3}` spill pattern).
- DTCM globals 0x027e00xx are real symbols (data_027e0064 ...): use extern, not a constant address.
- `bl` vs `blx` to ARM callees is masked by match.py; if the diff shows only that line plus others, fix the others.
- C++ TUs: every C callee must be extern "C" (wrap headers in `#ifdef __cplusplus extern "C" { #endif`). match.py now FAILS with `UNDEF not in symbols.txt` on mangled or unknown callees, because they byte-match but cannot link.
- Index arrays directly (`o->tab[i].v`) rather than through `e = &o->tab[i]` unless the target hoists the address. Local declaration order changes register allocation, so permute it.
- Tiny helpers are often inlined into larger callers; write them as `static inline` with their own locals.
- Dead `sub sp,#8` frame with no stack use: int locals passed by address through a pointer cast into a static inline (`int x,y; GetPos(oam,(u32*)&x,(u32*)&y);`) keep 4-byte slots each after scalar replacement (r1; matched 10 OAM functions).
- Duplicate literal-pool word for one global (e.g. the final `func_0208d650(&g)` free call has its own pool word): the original TU DEFINED that global. Define it in your file with an initializer (`T *data_X = 0;` → .bss; `#define`/rename the header's extern if needed) and put `// bss: 0xX-0xX+size` in the first 3 lines; match.py --promote then gives the TU that .bss range. Never let a `// bss:` range swallow another symbol that other code references by name (grep src/ and relocs.txt) — that symbol becomes undefined at link; define each symbol separately instead. A global can be defined by only one file: if another src file already defines it (grep `// bss:`), report instead.
- Compiler/flags: library clusters use `// cc: 2.0/sp2p3` (pool/string addresses reloaded per use, loops turned into pointer walks); some C++ modules are `-O4,s` (dummy low regs in push, static inlines not inlined; use `#pragma always_inline on`).
- Switch bodies are laid out in source order; tail-merged cases need duplicated bodies; list every case to force a jump table.
- Statement order (not declaration order) sets init/store order; declaration order sets register allocation and stack slots (first-declared local = highest address). Use the permutation helper in docs/agents (scratch w8/permg.py) for register swaps.
- Hidden args: a register set just before a call (or an unexplained saved r4–r6 param) is an extra argument; func_02028d7c is a varargs debug printf.
- Non-POD (user copy ctor) structs passed by value: caller copies to a stack temp and passes its address.
- Field read twice with no write between: raw-cast or `volatile` access for the second read. Store→reload (`strh; ldrh`): read back through `*(volatile T*)&f`.
- Soft-float helpers are named in symbols.txt (_fadd _fsub _fmul _fgr _fls _fleq _fgeq _feq _fneq _ffix _fflt _ffltu; doubles: _dadd _dsub _dmul _ddiv _d2f); an UNDEF on another one: keep the byte-matched draft in scratch and report symbol+address.
- Index kept in a register (`ldrb/strb [base, rIdx]` for `buf[x+2]`, or `adds r0, obj, rI`): cast the index to u32: `buf[(u32)(x + 2)]`, `tab[(u32)(i - 1)]`.
- Duplicate `return FALSE` / `return f() ? TRUE : FALSE;` tails, `T e = {0}` zero-init loops (struct of s32 words), and `goto restart` rescans are real source shapes.
- Use your own scratch dir /tmp/claude-0/s/220669866903/scratchpad/<YOUR_DIR>/ (the root is shared).

## Your loop
1. Pick the functions given in your task. `build/eur/reports/callgraph.csv` lists
   module,address,name,mode,size,callers,callees; `python3 tools/matching/nearmiss.py get <symbol>`
   gives the best earlier draft.
2. Disassemble the target with names: `python3 tools/analysis/fdis.py <symbol>`
   (pool words and calls annotated from relocs.txt). No ARM9 overlays in this ROM.
   `python3 tools/matching/similar.py --for <symbol>` shows the closest matched function's C.
   ITCM: extract/eur/arm9/itcm.bin base 0x01FF8000.
3. Write C to `src/<YOUR_DIR>/<symbol>.c` — ONE function per file, function named exactly as in symbols.txt
   (mostly default names func_XXXXXXXX).
   - `#include <nitro/types.h>` (u8/u16/u32/s8/s16/s32/fx32/BOOL, include/nitro/types.h).
   - Called functions: declare prototypes with their symbols.txt names. Globals: `extern <type> data_XXXXXXXX;`
     using the symbols.txt name of the address loaded from the literal pool (pool word = address).
   - Thumb functions: `#pragma thumb on` before, `#pragma thumb reset` after.
   - Struct layouts: name them UnkStruct_<addr>; only what the function needs.
4. Verify: `python3 tools/matching/match.py src/<YOUR_DIR>/<symbol>.c`
   Exit 0 + line starting `OK` = verified match (relocated fields masked, length and all other bytes equal).
   On DIFF it prints an aligned disassembly diff. Iterate (reorder statements, change types/signedness,
   temporaries, loop forms, `-O4,s` via `--flags "-O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99"`).
   If it only matches with non-default flags, put the flags on the first line as `// flags: ...` and report it.
5. Give up on a function after ~6 failed attempts; delete its file (never leave non-matching files in src/).
6. Hand-written asm routines (mrs/msr/mcr/swi/clz/stm loops, soft-float/64-bit helpers) ARE in scope now:
   write them as CodeWarrior `asm` functions, e.g.
       asm void OS_Halt(void) {
           mov r0, #0
           mcr p15, 0, r0, c7, c0, 4
           bx lr
       }
   (Thumb: `#pragma thumb on` around it; labels inside are plain `@1:` style local labels or names.)
   They must still pass match.py.
7. For an asm_fallback conversion, the C must match the same bytes as the asm it replaces; the lead
   swaps it in with tools/matching/swap_fallback.py.
8. Helpers available: link-time symbol ARM9_CTOR_START,
   compiler intrinsics like _s32_div_f are emitted automatically by `/` and `%`.
   Never define (non-extern) global data in a TU; only `extern`. No string literals / float constants that
   would create .rodata/.data in the TU unless the target function's own pool holds them inline.

## Ghidra drafts (reading aid; only if build/eur/ghidra exists)
Ghidra 12.2 decompiler output for every function (with dsd names/Thumb modes applied) is at
`build/eur/ghidra/<module>/decomp/<symbol>.c` (module = main), plus `functions.csv`,
`xrefs.csv` (callers/callees), `strings.csv` in `build/eur/ghidra/<module>/`. Use it as a starting draft
for control flow, struct offsets and call arguments; rewrite into idiomatic C that matches. Never paste it
verbatim as final source and never commit anything from build/eur/ghidra/.

## Hard rules
- Never delete or move a file that is outside src/<YOUR_DIR>/; if a function already has a file elsewhere under src/, skip it (do not delete your copy after it may have been integrated — leave duplicates for the lead).
- Do NOT edit anything under config/, tools/, docs/, include/ (except you MAY add new headers under
  include/<YOUR_DIR>/ if needed), and do NOT run git, ninja, or dsd delink. The lead integrates.
- Only files under src/<YOUR_DIR>/ that pass match.py may remain at the end.
- Do not copy code from reference projects (pret/pokediamond has no licence). Write your own C.
- Never claim a match without match.py printing OK.

## Report (also write it to build/agents/<YOUR_DIR>.txt)
One line per verified file: `OK <symbol> <src path>`; then `asm <symbol>` lines; then counts.

### Pool order is not checked by match.py
match.py masks relocated words, so two different globals in the literal pool
can come out swapped and still print OK; only the ROM SHA-1 catches it
(func_02040eb4, w55). The pool follows the order of first use in the source:
reorder statements or declarations until the pool matches the target.

- `__clear(ptr, size)` is a CodeWarrior intrinsic: it emits the inline zero-fill (`movs r0,#0; adds r1-r3,r0; stmia rX!,{r0-r3}`, or paired `str` for 8-byte locals) straight into the destination with no stack temporary. `T z={0}; g=z;`, `memset` and C++ `T()` do not.

- FX_Mul pool zero (`adds; ldr rZ,=0; adcs`) is normal CW output for the standard inline `(fx32)(((u64)(s64)a*(u64)(s64)b+0x800ULL)>>12)` under register pressure; no special form is needed (w182).
- dsi/1.x derives a constant from another one in the same basic block (e.g. 0x800 from 0x2000 via `lsrs #2`); no source spelling or pragma prevents it, only a branch between the two (w182).
- Flag chains that zero all flags up front and are not jump-threaded match with a local array (`BOOL f[3]`), not separate scalars (w185).
- Varargs prologue `push {r0-r3}; add rX,sp,#N; bics rX,#3; adds rX,#4` = `ap = (char*)(((u32)&last & ~3) + 4)` (no stdarg header).
- Constant address + large field offset: assign the base to a local first to keep a separate base pool word (w186).
- Target re-reading `*h` before every use: declare the param `T * volatile *h` (w183).
- `int` vs `s32` differ: s32 is `signed long`. An s32 index may be strength-reduced (`idx*8` folded); `int` keeps `idx<<3` recomputed (w187).
- `data_X[(u32)(expr + K)]` stops K being folded into the pool address (w187).
- `T z; z.a = 0; z.b = 0; *p = z;` reproduces a dead stack zero-fill + copy; `T z = {0}` does not (w187).
- Compare-chain switches: CW sorts case tests ascending but lays out bodies in source order and merges identical bodies; write cases in body order and duplicate bodies to match a differing block order (w188).
- `(u16)(u8)x` folds the extension; `(u16)(x & 0xff)` gives the doubled lsls/lsrs #24 then #16 (w188).
- BOOL inline tested in an `if` keeps `movs r0,#1/#0; cmp r0,#0` only as `return (BOOL)((x & 2) ? 1 : 0);` (w190).
- One-bit flag tested with `lsls #31; lsrs #31` needs a `u32 f : 1` bitfield, not `& 1` (w190).
- va_arg = `*(u32*)((ap += 4) - 4)` (w190).
- `*((u32 *)d)++ = v;` (CW cast-lvalue extension) reproduces post-increment stores / `stm r0!` in copy loops (w192).
- Loops over a pointer known non-null at entry (e.g. std FILEs) match as `do { } while (p)` (w192).
- Reading the current thread via a static inline returning the pointer (`Thread()->cur`) gives an interleaved load order that the direct global access does not (w193).
- A constant `0xffffffff` may be derived from a nearby constant; `v = (u32)-1;` in if/else gives a separate `movs #0; mvns` (w193).
- A constant base built with movs/lsls + `adds #off` needs a pointer local for the base (w191).
- In-source `#pragma opt_rotateloops off` under -O4,p gives top-tested loops (`b` to the test) while keeping other -O4 behaviour; `#pragma opt_common_subs off` changes constant/register reuse (w199).
- `(s64)(n << 1) * f` gives a different smull operand order than `n * 2` (w199).
- C++ non-POD temporaries (`T cp(0,0,0)`) stay in memory; group scalars in a small struct to control frame placement (w196).
- A switch with sparse fall-to-default cases emits a jump table only when every case label (including empty ones) is written out (w197).
- A loop-invariant pointer like `buf + 8` is hoisted into a register only when declared as a local in the inner block (w197).
- `x <= 0 ? 0 : ...` and `x > 0 ? ... : 0` produce inverted branch layouts (w197).
- A pad stack word (push {r3,...} + unused slot) can come from a local passed as `(u32*)&v` into a static inline (w198).
- Soft-double libm functions match as plain C with decimal double literals; read high/low words via `*(1+(s32*)&x)` (w198).
- `ldr rX,=0` between `subs` and `bmi` keeps flags: write `hi = n - 1;` before `lo = 0;` (w198).
- `#pragma opt_propagation off` (2.0/sp2p3 -O2,p) keeps an always-zero variable in a register (w202).
- `neg = cond ? TRUE : FALSE;` vs `neg = FALSE; if (cond) neg = TRUE;` give different branch shapes (w202).
- A file defining a global should define only that one global (`// bss:` up to the next symbol); a multi-global range lets CW reorder the layout (w202).
- A parameter register later reused for a local means the source assigned to the parameter itself (`arg = get(...)`) (w209).
- In `((t1|t2)|t3)|t4` with call terms, CW calls t4, t3, t1, t2 (w209).
- `x = 0; x += 4;` reproduces a constant derived from a zero register (w205).
- Force a reload after a join with `w = *(T * volatile *)&g.field;` (w208).
- A constant derived from an earlier one gets its own literal if the second test is a join point (`if (x == A && c) ... else if (x == B ...)`) (w208).
- If a large function in the 2.0/sp2p3 library cluster differs only in where a mid-function pool island sits, try `// cc: 2.0/sp2` (w212).
- `#pragma opt_propagation off` (or `opt_dead_assignments off`) in-source under default flags fixed wrong load order / base-index register swaps (w217).
- `#pragma opt_propagation off` can move a pointer local from r0 to a higher register (w218).
- Increments in the for-header (`i++, src += 6, dst += 8`) give different register assignment than in the body (w219).
- `const` on the function's own pointer param can hoist its loads above stores; drop it if the target keeps source order (w219).
- A void callee prototype that should take an arg changes the switch scratch register; verify callee signatures (w219).
- Align-1 struct copy byte loop with the source in the lower register: `__memcpy(&dst, src, sizeof dst)` (declare `void *__memcpy(void *, const void *, unsigned long);`); plain struct assignment puts dst lower (w220).
- A loop-invariant field reloaded every iteration: in-source `#pragma opt_loop_invariants off` (w220).
- Keep a struct in memory but accessed sp-relative: direct field ops plus one `*(Vec *)&pos = *src;` copy (w221).
- Member-wise per-word struct copies: give the class a user `operator=` and use default assignment (w221).
- Base/index register swap: try the address operand order, e.g. `buf + 0xfe + i * 0x100` vs `buf + i * 0x100 + 0xfe` (w223).
- `#pragma opt_strength_reduction off` fixed reloads of a global pointer table (w224). Check pragmas used by matched siblings that touch the same global.
- Statement order of independent loads can fix register swaps that no declaration permutation fixes (w225).
- A never-taken `movs rX,#K; beq` is `code = K; ... if (code != 0)` under `#pragma opt_propagation off` (w225).
- Reading a bitfield word once into a local and extracting with shifts reproduces grouped loads (w225).
- `const` on an extern data array can change argument-setup scheduling before a call (w226).
- Entry-hoisted loop-invariant constants in the wrong order/slots: `#pragma opt_loop_invariants off` (w222).
- A real `_ull_mul(x, 64)` call must be written explicitly (declare `u64 _ull_mul(u64,u64)`); any `*64` becomes shifts (w222).
- Per-field Vec copies need C++ plus `extern "C"`; in C a 12-byte struct assignment is ldm/stm (w222).
- Dead stack-temp stores scheduled late: one plain field store plus one `*(volatile s32 *)&tmp.z = 0;` (w228).
- `extern const` on read-only global tables lets their loads schedule ahead of outgoing stack-arg stores (w229).
- Try toggling `const` on params in both directions; it can move argument loads relative to stack-arg stores (w232, 3 matches).
- A size-4 symbol right after a function that ends in a `for(;;){...return;}` loop can be that function's dead epilogue. If a draft is exactly 4 bytes too long with 0 differ, merge the symbols (done for func_02023614 / func_0202399c).
- Stack slots (w227):
  - Order: address-taken named locals first (first declared highest), then the locals of inlined functions in inlining order, then spilled scalars in declaration order.
  - Passing `(s32*)&vec` to an inline keeps the struct in memory; passing a plain `Vec*` lets it go into registers.
- To stop the field offset folding into address constants, use `(*(T*)((u32)&tbl[i])).f`, or array members such as `s32 f8[2]` / `fx32 m[3][3]`.
- Write `x << 12` or `steer - 1` instead of a literal when the target rebuilds a constant from a variable that holds it.
- Field reloads (w231):
  - `*(volatile u8*)&a->len` in a loop condition reproduces a reload on every pass; `opt_loop_invariants off` does not.
  - Run similar.py first, because siblings often share their shape.
- 0x0207xxxx network library (w233): it is not all sp2p3. func_02075c54 needs `// cc: 2.0/sp2` plus `#pragma opt_loop_invariants off`.
- `if (r == 0) if (r != 0 || x == 1) break;` reproduces a doubled conditional branch that reuses the flags.
- A local struct initialised from a .rodata template: `T p = data_X;` with `extern const T data_X`. A literal initializer creates a new .rodata, which is POOL BAD.

### Findings from the match-100 run (w400–w456)

Compiler / level
- 0x0207xxxx cluster: if sp2p3 leaves only a register swap, try `// cc: 2.0/sp1p5` (base..sp1p5 allocate differently from sp1p6+).
- `-O3,p` or in-source `#pragma optimization_level 2|3`: when the target recomputes `asrs #31` high words or reloads fields per block that -O4 shares.
- dsi/1.1 output can depend on the function compiled just before it in the same file (func_020b04d0 needs func_020b0424 ahead of it).

Pools / names
- A diff-0 draft with a poolchk2 MISMATCH usually has wrong extern names, not wrong order (match.py masks relocs). Map each slot to its load.
- Several small .data scalars defined in one TU share one pool word and schedule as separate objects.

Types and signatures
- Param width (u8/u16 vs s32) moves its entry spill store; so does the width of stack-held locals.
- An unexplained live register at a call is a hidden extra argument or printf vararg. Check the callee's matched signature and the format string first.
- `const T &` params: loads survive stores through other pointers. `const` on a struct pointer param shares one field load across a store.

Shapes
- `switch (v) { default: m = 0; break; case 0: m = 1; break; }` gives the inverted ternary layout.
- Jump-table entry landing on a lone `b end`: dead store as the case body plus `opt_dead_assignments off`.
- Constant set before an unrelated call plus a dead stack slot: `s32 id; *(s32 *)&id = -1;`.
- `char buf[N] = {0};` in an inner block emits the inline byte-clear loop.
- Interleaved ldr/str struct copy: read each field through a volatile cast of the temp.
- Swapped base/index in a search loop: `(T *)((u32)p + off + i * sizeof(T))`, or re-read the field just stored.
- Derived constructor: vtable store after the base-class field initialisers.
- An address hoisted too early: move a hand-written pre-loop flag test into the loop.
- By-value 4-byte hash with a store/reload: an inline returning the struct. Count dead slots to pick between inline forms.
- Reusing an already dead local of the same type changes register priority; permuting declarations does not.
