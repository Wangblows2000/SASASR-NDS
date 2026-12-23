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
- Duplicate literal-pool word for one global (e.g. the final `func_0208d650(&g)` free call has its own pool word): the original TU DEFINED that global. Define it in your file with an initializer (`T *data_X = 0;` → .bss; `#define`/rename the header's extern if needed) and put `// bss: 0xX-0xX+size` in the first 3 lines; match.py --promote then gives the TU that .bss range. Never let a `// bss:` range swallow another symbol that other code references by name (grep src/ and relocs.txt) — that symbol becomes undefined at link; define each symbol separately instead. A global can be defined by only one file: if another src file already defines it (grep `// bss:`), redeclare it in a C++ namespace instead (func_02016320, see the w600-w702 section).
- Compiler/flags: library clusters use `// cc: 2.0/sp2p3` (pool/string addresses reloaded per use, loops turned into pointer walks); some C++ modules are `-O4,s` (dummy low regs in push, static inlines not inlined; use `#pragma always_inline on`).
- Switch bodies are laid out in source order; tail-merged cases need duplicated bodies. A jump table depends on case density (at least 0.4), so listing empty cases can force one; run tools/utilities/wibo_fpu53.py first, or the test goes wrong at exactly 0.4.
- Statement order (not declaration order) sets init/store order; declaration order sets register allocation and stack slots (first-declared local = highest address; locals of an inlined function often ascend instead, func_0206e43c). Use the permutation helper in docs/agents (scratch w8/permg.py) for register swaps.
- Hidden args: a register set just before a call (or an unexplained saved r4–r6 param) is an extra argument; func_02028d7c is a varargs debug printf.
- Non-POD (user copy ctor) structs passed by value: caller copies to a stack temp and passes its address.
- Field read twice with no write between: raw-cast or `volatile` access for the second read. Store→reload (`strh; ldrh`): read back through `*(volatile T*)&f`.
- Soft-float helpers are named in symbols.txt (_fadd _fsub _fmul _fgr _fls _fleq _fgeq _feq _fneq _ffix _fflt _ffltu; doubles: _dadd _dsub _dmul _ddiv _d2f _dflt _dfltu _dgr _dls _dleq _deq _dneq); an UNDEF on another one: keep the byte-matched draft in scratch and report symbol+address.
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
   Use `extern` for global data by default. Define it only under a matching `// bss:` or `// data:` header.
   String literals are allowed under `// data:` (func_02034a88). Avoid any other constant that would create .rodata/.data.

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

- `__builtin__clear(ptr, size)`, written without a prototype, is a CodeWarrior intrinsic (plain `__clear` becomes a real, undefined call once it has a prototype; func_020a40c0): it emits the inline zero-fill (`movs r0,#0; adds r1-r3,r0; stmia rX!,{r0-r3}`, or paired `str` for 8-byte locals) straight into the destination with no stack temporary. `T z={0}; g=z;`, `memset` and C++ `T()` do not.

- FX_Mul pool zero (`adds; ldr rZ,=0; adcs`) is normal CW output for the standard inline `(fx32)(((u64)(s64)a*(u64)(s64)b+0x800ULL)>>12)` under register pressure; no special form is needed (w182).
- dsi/1.x derives a constant from another one in the same basic block (e.g. 0x800 from 0x2000 via `lsrs #2`); a branch between the two prevents it, and so can a second copy (`fx32 k = *(const fx32 *)&scale;`, func_02028634) or writing the larger constant first (func_0200d004).
- Flag chains that zero all flags up front and are not jump-threaded match with a local array (`BOOL f[3]`), not separate scalars (w185). With `opt_common_subs off` and `opt_propagation off` it is the reverse (func_020d3688).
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
- A file defining a global should define only that one global (`// bss:` up to the next symbol); a multi-global range lets CW reorder the layout (w202). Exception: statics that share one .bss base register must be defined together (func_0205e33c).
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
  - Order: address-taken named locals first (first declared highest), then the locals of inlined functions in inlining order, then spilled scalars in declaration order. For spilled scalars the w600-w702 section has the fuller rule (temporaries and reused locals come lower).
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

## Findings from the match-rest runs (w600-w702)

Look up the visible symptom, apply the fix, open the named function for a working example (`ls src/*/<name>.c`).
dsi/1.1 Thumb unless noted. "Inferred" = the form gives the bytes, but nothing shows the original was written that way.
"Draft" = seen only in a function that did not match.

### Check these first
- Hidden argument, callee return type, parameter width and wrong pool names caused more near-misses than register allocation did. Check them before permuting anything.
- Resolve every `[pc,#imm]` to its pool word (`((pc + 4) & ~3) + imm`) before tuning registers. Several drafts had two offsets or two strings swapped. func_02009c78
- A small diff in one branch target can be a real logic error (inverted flag, missed fallthrough). func_020cfcac
- Compare with matched siblings and neighbours: same pragmas, same inlines, sometimes the neighbour's whole body inlined. func_0202688c
- Re-test an old draft pinned to `// cc: 2.0/sp2p3` with default dsi/1.1 after every prototype fix. func_020d2640, func_02012cb4

### Spill slots and stack frame
Order from the top of the frame down, when nothing has its address taken:
1. first live range of each named local, in declaration order (first declared = highest);
2. shared-expression and loop-invariant temporaries;
3. later live ranges of reused locals, in reverse order of first occurrence.

Aggregates and address-taken locals sit above these. Locals of an inlined function come below the caller's and often ascend. The rule was worked out on a few functions, so test it.

- Only sp offsets differ and permuting declarations does nothing: merge separate locals into one reused variable, or split a reused one. func_020daefc, func_020aa2f4
- Same, with named call results sitting among hoisted constants: `#pragma opt_common_subs off`. func_02072fc0
- Named values sit below the loop-invariant temporaries: give each an earlier live range, `T x = 0;` plus `#pragma opt_dead_assignments off`. func_0203bb9c
- A value lands in the lowest slot: `x = c ? A : B`, `!!c` and `c != 0` go through a temporary. Use `switch (c) { default: x = TRUE; break; case 0: x = FALSE; break; }`, or `x = 0; if (c) x = f();`. func_020aa2f4, func_0201fc98
- Same for a pointer with a default: `v = p ? p : &d;` goes below the temporaries, `v = p; if (!v) v = &d;` above them. func_020c3dc4
- One spilled local is misplaced: change its type (`int`/`s32`/`u32`, or the exact type of the field it was read from). func_0201ad64, func_02089ca8
- Two slots swapped in a loop: move the loop into a static inline, reverse the declarations, name the byte offset. func_0206e43c
- `m = p + off; *(T *)(p + off) = v;` makes `m` a temporary. Write `*(T *)m = v;`. func_020aa2f4
- A slot needed between other call temporaries: assign inside the first argument, `f(wp = a - h, ...)`. func_02011f3c
- Pointer slot against a hoisted row address: `ids = o->g[x][z]->idx; list = o->g[x][z];`, field read first. func_02033668
- Spilled value just below the named locals: it may be an inline's by-value parameter; pass the expression directly. func_02068574
- Dead 4-byte slots, no visible store: scalar locals passed as `(u32 *)&x` to an inline, or written `*(u32 *)&x = f();`. One slot each; count them against the calls. func_0200f2e4, func_0205db00
- One dead slot per call to an inline: it builds a 4-byte handle in a local and copies it. func_02050b3c
- One missing word per inline plus a `muls` where the draft shifts: pass the constant as `s32 &`, from `*(s32 *)&k`. func_0202999c
- Unused words in the frame: single dead scalars sort below the Vec locals, a padding array sorts above them. func_0205db00
- Gap above an out-parameter: the out struct is larger than the fields you use. func_02024b34
- `add r0,sp,#N` repeated before every access is a spilled frame address, not another source shape. func_020a1858
- Frame 4-8 bytes too large in soft-double code, two `_dmul` calls swapped: name both leading products, in evaluation order. func_020e56dc
- Per-case struct copies: function-scope and case-scope declarations give different slot orders; try both. func_020a40c0

### Wrong variable spilled, or registers wrong everywhere
- Correct control flow but a different variable spilled: look for a statement or call the original wrote in both if/else arms. It is tail-merged, but the extra use raises that variable's priority. func_020b2458, func_020c3dc4, func_020a1858
- Spill cost appears to count basic blocks, not uses. Extra uses in a block that already uses the variable change nothing. func_020c3dc4
- Constant-emitting function with wrong registers throughout: sweep pragmas, `opt_dead_assignments off` first; a repeated constant may also need a local. func_020046e4, func_020691d8
- Large macro-unrolled code: compare the and/orr shape of each phase. `(b & (c | d)) | (c & d)` and its equivalents allocate differently. func_020bf1a0
- The target re-reads `*p` after the loop test: `c = *(const s8 *)p`. That one load can shift the whole function. func_020db524
- A 64-bit factor is spilled as a pair: declare it `s64` and pass it as `s64`. func_0200fb14
- The leaf inline decides the caller's registers: permute declarations and loads inside the inline first. func_020c8c50
- Wrong global address kept in a callee-saved register: write some uses of another global as `*(T **)((u32)&data_X)`. They count as separate addresses. func_02030384
- A key or section string is used before and inside an `if`: give both names block locals and permute their order. func_02027664

### Register swaps
- Swap just before a call, or one low register avoided for no reason: hidden argument, see below.
- Swap only in the last statement: the function returns that value, or its first parameter. func_0202069c, func_020c0b54
- Declarations do nothing: an operand may be address-taken. Read it into a temporary and copy, then permute again. func_020032bc
- `int` passed to an `s32`/`fx32` inline parameter, or the two mixed in one group of locals, forces separate registers. func_020344d8
- Base/index swap, `[rI,rB]` for `[rB,rI]`. Try each:
  - byte offset held in the result pointer: `it = (T *)(i << 2); it = *(T **)((u32)p->items + (u32)it);` func_0200cc04
  - inline with a u32 index, `*(u32 *)&tab[i]` on both sides, `opt_dead_assignments off`. func_020c1390
  - value-returning inline, `x = Rebase(&x, base)`, `opt_dead_assignments off` and `opt_loop_invariants off`. func_020c10f8
  - getter inline with a u32 index read into a local first, `opt_propagation off`. func_020c181c
- Swapped operands of an add, compare or multiply. Try each:
  - two statements: `x = a - b; x += size;` func_0200be40
  - name the call result, or read one side through an inline getter. func_02095110
  - an inline `Add(a, b)` with `opt_propagation off`. func_020bdf28
  - for `x[i] += t`: `x[i] = (s32)t + (s32)x[i]`. func_0209cda8
  - `muls` follows source order; `7 * (q + 1)` differs from `(q + 1) * 7`. func_0203cb18
- Sum of calls made last to first but added left to right: pass the calls to an inline that does `a += b; a += c;`. func_0202bed8
- `cmp` operands swapped with a volatile stack local: inline getter and `opt_dead_assignments off` together. func_0206e36c
- Row pointer against loop index: a named row pointer declared before the counters. func_0208397c
- Rotation in a nearest-object search: `Dist(const Vec *a, const Vec *b)` as an inline on `&tab[i]->pos`. func_02035a50
- Entry pointer against record offset: call the lookup through a second one-line inline. func_02005b18
- List cursor against link pointer: `for (; (n = *link) != 0; link = &n->next)` with a dead `n = ...` before it (inferred). func_020d5fcc
- Two hoisted constants swapped: the one created first wins. Arguments are evaluated right to left, so an assignment inside the call can reorder them. func_0201723c
- A zero in r1 instead of r0 in a constructor: order of the base-class stores, owner before vtable. func_020104f0
- Constructor registers in general: vary the order of the field stores and whole field groups. func_0203c6cc, func_02009404
- Swap in a CSE'd range: move an unrelated `x = 0;` into that range. The scheduler puts it back, so the diff does not show it. func_02019818
- Second loop uses swapped registers: reuse one variable in both loops, `#pragma opt_lifetimes off` (inferred). func_020d3db8
- Two loops swap pointer and counter: give the first loop its own counter and name its bound. func_020e1e90
- Inlining a remove loop always gives the pointer the lower register: open-code it. func_0204966c

### Load and store scheduling
- A load should pass outgoing stack-argument stores: `const` on the pointer parameter or on the extern. func_02045798, func_02009c78
- A load or address moves above a store and should not: drop that `const`. func_020c3b8c
- Two stores swap, or a store sinks below address code. The first store needs a dependent access after it:
  - both fields `volatile`; one alone does nothing. func_020b7434, func_020d9840, func_0207bfd0
  - access `data_X.field` directly everywhere, no pointer local. func_0203ff20
  - make counter and array members of one struct, not two externs. func_02067848
- `volatile` orders volatile accesses among themselves. It did not stop a load from passing an ordinary store. func_0205e33c
- `ldr` of one global passes a store to another: the original defined separate statics sharing one .bss base. Define them separately. func_0205e33c
- Store moves past `add sp` or a pool load, and only this function uses the global: it is a function-local `static`. func_020d6578, func_02042434
- Spill store stays above the next load, or its reload is not hoisted: the local is `bool`/u8/u16. The access is still a word, so the width is hidden. func_020123cc, func_02068574
- The reverse, a reload hoisted over a store: use an int/s32 local. func_020a7218
- A FALSE store hoisted above a load: the inline should return C++ `bool`, not BOOL. func_02008648
- A global load scheduled too late: `extern u8 data_X[]` with a cast, or `*(T *)((u32)data_X + 4)`. func_0209023c, func_020177c0
- An unsized array and a sized one alias differently. func_02016320
- `flag = 1;` written after the call can be emitted before it, using a higher register. func_020e2e74, func_0203cb18
- Constant return value set too late: assign `ret` before the last store, `opt_propagation off`. func_0206f5d4
- y and z loaded before x with a late subtract: copy the Vec, then subtract in place. func_020103c4
- z, y, x computed and then stored together: inline `Set((s32 *)out, x, y, z)` with the expressions as arguments. func_02027f0c
- A load must stay between two stores: `i = *(volatile u32 *)&g.idx;` there (inferred). func_020c2c20
- One spill store is one instruction off: compile as C++ with `extern "C"`. func_0200be40
- `*d++ = a; *d++ = b;` keeps a separate pointer; `d[0]`, `d[1]`, `d += 2` folds. func_020c8c50

### Constants and addresses, folded or rebuilt
- `movs rX,#1; cmp rX,#3` survives: a non-const local, `opt_propagation off` around the whole host function; pass the literal, not the local, to later calls. func_020316f4
- `movs r0,#0; beq` before a flag set: a dead null pointer local tested after an inlined call. func_0205863c
- Unfolded constant table index, or a reload of a field just tested: give the inline's index parameter an enum type. func_0202e41c
- `movs rX,#K; cmp rY,rX` with K < 256: a local assigned in one switch case and read in others. func_020e3a6c
- A field offset must stay out of the base: a named pointer local, `(T *)((u32)&x)`, or `&(buf + 1)[n]`. func_02020fd0, func_020950a8
- `base + i*4` must keep the offset in the load: `*(T **)((u8 *)o + i * 4 + OFS)`. func_020462b8
- Two uses share an address in the draft only: spell them differently, or cast one index to u32. func_0200b87c, func_0204a19c
- An expression is shared in the draft but recomputed in the target: change one use from s32 to `int`. func_0202bed8
- Two `off * 4` spill slots: the two uses have different index signedness. func_0209cda8
- A sum is recomputed before every call: `opt_common_subs off`. func_020a2b38
- A constant is derived from another in the draft only. Try each:
  - `fx32 k = *(const fx32 *)&scale;`, a second copy. func_02028634
  - put the larger constant first in the expression. func_0200d004
  - a function-local static that is always written before it is read. func_0205ae00
- Constants stop being shared halfway through a long straight-line block: blocks seem to be split by statement count, and dead repeated stores move the split (inferred). func_02006db4
- Global plus a large offset in a loop: more than about four uses kept the offset, not the address. Write the later uses as `*(T **)(u32)&g`. func_02012cb4
- A pointer field is re-read each pass but its address is hoisted: `T *volatile *q = &o->field;` (inferred). func_02012be8
- A multi-dimensional table adds one index at a time: one pointer local per dimension, with the bias on the last. func_0206b4d4
- 64-bit fields: declare real `u64` members. Casting `u32[2]` creates an extra pool address. func_0203cb18
- Loop-invariant products are hoisted in statement order; constants may have to come first. func_020c3788
- Unfolded `add rX,rA,rB,lsl #n` next to `ldr rY,[rA,rB,lsl #n]` in ARM code: try `// cc: dsi/1.2`. func_020681b0

### Tail merging, branches and loops
- `b` to the next instruction, or a lone `b end` that a branch lands on: a duplicated tail, for example a return in one arm and again after the if. func_02005668, func_020a1858
- `cmp; beq; b` with empty arms: both arms do the same operation, differing by a term that is always 0, each with its own load and store. func_020c3b8c
- `return;` and `break;` in a void switch choose different epilogues. If only exits differ, flip them one and two at a time. func_02045798
- `return 0` must come before `return 1`: `switch (f()) { case 0: return FALSE; default: return TRUE; }`. func_020a140c, func_020c8c50
- A base register must survive a join: write the common last store in both arms. func_020d947c
- Empty `else if` arms emit nothing but change which merged block survives. func_0205ae00
- `m == 12 || m == 14 || m == 13` must stay three compares: `#pragma optimization_level 3`. func_0202b428
- Range check kept as a flag: `out = TRUE; if (c >= 0 && c < 0x80) out = FALSE;`. func_020e2e74
- Range check with the zero arm first: `if (c < 0 || c >= 0x80) return 0;`. func_020a2b38
- Guard kept and the epilogue shared: `if (c) { do { ... } while (c); } return TRUE;`. func_020af424
- `opt_propagation off` leaves an extra entry test on constant loops: use `do { } while`. func_02008648, func_020161d4
- A load between the loop guard and the body: `if (j < n) { w = g.f; do { ... } while (j < n); }`. func_0203cb18
- `for (i = 0, n = g->count; ...)` puts the zero between the two loads of the count. func_02035a50
- A dead `movs r0,#0` before a join: `opt_optimizecontrolflow off` and one extra `?:` (inferred). func_0208b658
- A condition expected in stored flags: when `opt_common_subs off` is in use, try separate BOOL scalars instead of a flag array. func_020d3688
- A `bl` into the function's own body or epilogue is a long branch made by the compiler, not a call. func_02039c84, func_0202e41c

### Switch trees and jump tables
- A label joins the current jump table while the group's density is at least 0.4. The compiler tests this with x87 arithmetic. Windows uses 53-bit precision and plain wibo on Linux 64-bit, so a density of exactly 0.4 went the wrong way.
- `tools/utilities/wibo_fpu53.py` fixes that. Install it before judging any switch. func_020e2334
- Older notes about a "wrong switch pivot", and guessed phantom cases, were partly this problem. Retry the plain switch first. func_020a911c, func_020cfc3c
- If a table boundary is still wrong, labels far to the left matter too. Compute the grouping before adding empty cases.
- Identical `else if` arms fold unless their types differ, such as `double` and `long double`. func_020e2334

### Hidden arguments, parameter widths and return types
- r0-r3 hold a value across a call with no setup, or a scratch load avoids a free low register: the callee takes that value. Read the callee's own file and its other callers. func_02021eec, func_0209f230, func_0200afb0, func_020a3a3c
- A zero left over from earlier stores can be the argument, with no instruction at the call. func_0202ab14
- Many constants are shared differently around several calls: sweep `void` against `s32` on the callees, even if the result is unused. func_020a01f4, func_0209f960
- A parameter's entry spill is one instruction off: narrow it to u8/u16. func_0201fecc, func_02042d9c
- Outgoing stack stores are in the wrong order: a callee parameter or its flag local is u8/u16. func_0202999c, func_02095110
- `(u16)b` folds on a u16 parameter; `b & 0xffff` keeps the shifts. func_020da428
- A value stored above the outgoing arguments and reloaded later is an ordinary spill. Count the format conversions before adding a vararg. func_020950a8
- A -1 argument with dead slots: by-value 4-byte hash structs, not s32. func_0204979c

### String literals and named objects
- `ldr rX,=string` is early, or if/else arms contain only `ldr; b`: use real string literals and `// data: 0xSTART-0xEND`. The range must cover whole strings that no other file names. func_02034a88, func_02024b34
- Such literals show as POOL BAD in the workers' pool check, because the word points at an anonymous symbol. That is fine when the ROM SHA-1 passes.
- With a plain extern, `const char *const &s = data_X;` plus `optimization_level 3` can give the same order. func_020343c8
- Two pool words for a global that another file defines: redeclare it in a C++ namespace as `extern "C"` and use that name for one group of uses (workaround). func_02016320
- Two pool words for a global defined here: write the odd use as `(void *)(u32)&g`. func_0207a198
- One .bss base register for several statics: define them all in one file. They are sorted by size; order within a size follows the definitions, but not simply, so check the symbol table. func_0205e33c
- A global pointer that is never reloaded or that passes stores: `extern T *const` (inferred). func_02041254

### C++ temporaries
- Named class locals sit above compiler temporaries. If a call result belongs among temporaries, make the values below it temporaries too. func_02010790
- Constructor arguments are evaluated right to left; arguments that are class-returning calls, left to right. func_02010790
- Vec temporaries must stay in memory: a constructor writing `((fx32 *)this)[n]`, or a by-value Vec with a user copy constructor and `operator=`. func_02032468, func_02027f0c
- A by-value copy must survive: read it through a cast, `*(V *)(fx32 *)&v`. func_0202b8ac
- Direct `[rB,#ofs]` Vec stores: a setter inline taking `const V &`, not `operator=`. func_0202b8ac
- `ldr, ldr, str, str` in a struct copy: nested two-word members and plain assignment, not initialisation. func_020625d4
- Temporaries whose slots ascend in evaluation order: named locals, declared in reverse. func_02032380
- A nested inline's temporary goes below all first-level ones. func_02034a88
- Fixed-point abs with `add r0,sp,#N; ldr r0,[r0]`: `c ? -x : x` on a class type. func_02035a50
- `cmp elem, key` order and dead slots in a find loop: `operator==` returning `bool`, getter returning by value. func_0200f174
- A constructor written as an `extern "C"` function: avoid placement new, which adds a null check. func_020159d0
- Factory: `obj = p != NULL ? ctor(p, r) : p;` keeps obj in r0. func_02063c8c

### Exceptions-on code
- Identical `bl; str` tails stay unmerged and scheduling stops at calls: an exception region. Use `#pragma exceptions on`, and `#pragma exception_terminate` inside the body. func_020e9980, func_020ea074
- try/catch needs `-Cpp_exceptions on` in the `// flags:` line. func_020ea474
- The object then carries an exception table that the ROM lacks. Put `// exception-table: not linked` in the header. match.py rejects the file without it, and `tools/utilities/lcf_consts.py` drops the table at link time.
- func_020e9980 and several neighbours in the C++ runtime match at -O3,p.

### Pragmas and compiler state
- `#pragma scheduling` is not a real pragma. Unknown names are ignored silently, so old "no effect" notes about it mean nothing.
- `opt_propagation off`: values are computed and spilled at once, constants stay unfolded. func_02039c84
- `opt_dead_assignments off`: also changes registers and evaluation order, and keeps parallel loop counters apart. func_0207958c
- `opt_loop_invariants off`: this/offset-constant swap in a loop, with integer address arithmetic at each use. func_02016180
- `opt_rotateloops off`: loops enter with `b test`. func_020d3688
- Pragmas are not interchangeable and can be needed in pairs. A single one that only lowers the diff may be a false lead. func_020e4b4c
- Large nested inlines stay calls at -O4,p: `#pragma always_inline on`. func_020c8c50
- Output can depend on the function compiled just before. func_020b0688 needs func_020b0594 ahead of it, so its file defines both.
- In `asm` functions, write `ldr rX, =const`; `ldr rX, @label` to a trailing pool word is rejected. _ddiv (src/asm)

### Search method
- match.py's byte count misleads once lengths differ. Score an instruction diff with branch targets and pool words resolved, but keep sp offsets in it.
- Continue from the draft with the right structure or a pure register swap, not from the one with the lowest byte count.
- Fix control flow and tail sharing first, then frame size, slots, registers and scheduling. Sweep pragmas again after each structural fix.
- Put alternatives in a template and try combinations. Many matches needed two changes that each do nothing alone. func_020b3ba0
- Calling the compiler directly, or compiling about 60 renamed copies per file, is far faster than one match.py run each. Confirm with one function per file, since neighbours can change the code. func_020b387c
- To locate a cause, insert a dummy statement or replace an inline with a dummy call, and watch what flips.
- Grep build/agents/*.txt for the symbol first; two matches were unintegrated copies from earlier runs. func_0203f744, func_020e1704

### Added from w710-w713

- **Indexed `ldr` next to an `add` of the same address, in the wrong order:** re-test with
  `// cc: dsi/1.2` before permuting, and retry the plain struct-operator source under it
  (func_02003404; also func_020681b0 and func_02027294).
- **A "global struct" whose loads schedule unlike a struct:** it may be several separate globals the
  file defines. They share one .bss base register but alias one by one. In C++ plain definitions
  do this; in C each needs an initializer (`= 0`), otherwise it gets its own pool word. Tells:
  other symbols inside the "struct", ascending object sizes, a pool word at base+0x80
  (func_020bc76c, func_020c2b58). The pool check reports POOL BAD for every `.bss+N` word of such
  a file, not only `.bss+0`; compare .symtab with the header range and let the ROM SHA-1 decide.
- **Loads that will not move across stores to a stack object:** the declared size of the extern
  global matters. Try declaring it as an unsized array `T x[]` (func_020c2b58).
- **Wrong registers in only the second of two branches:** declare the locals both branches use once,
  outside the `if` (func_02003e4c).
- **Several call sites of one inline getter:** keep one shared getter. Separately tuned copies
  scored better but were a dead end (func_02003e4c).

### Added from w720-w733 (ITCM)

- **Dead stores to a vector temporary while its values stay in registers:** build it through
  `((fx32 *)this)[n]` in the constructor or `operator=`, or through an inline with an `s32 *o`
  output called with `(s32 *)&vec` (func_01ffced8, func_01ffe95c). The same cast pins a vector in
  memory; if the target splits it into scalars, assign x, y, z by name (func_01ff90ec).
- **Products computed in z, y, x order:** they are arguments of one setter call, evaluated right to
  left. In x, y, z order they are separate statements (func_01ffedd4).
- **Global-address loads missing at many block heads:** one vector copy far away can cause all of
  them. Try a plain-struct copy in place of `operator=` (func_01ff90ec).
- **`idx * size` shared where the target recomputes it, or the reverse:** change the index type, or
  cast one use. `int` and `s32` (long) behave differently (func_01ffd528, func_01ff88d0).
- **Spill slot of a loop counter too high:** declare it `int` where the others are s32
  (func_01fff010).
- **A pool word that points into the code section:** a function-local static with a run-time
  initialiser. Its guard word is in .bss (func_01ff8118, func_01ffced8).
- **Offset not folded into the load (`add rA,base,#ofs; ldr [rA,#8]`):** read through a local
  pointer inside the inline, not through the parameter (func_01ffe3c0, func_01ff88d0).
- **Slot order by inline depth:** the caller's named locals come first, then temporaries, then
  locals of inlines, with deeper inlines lower (func_01ffd528, func_01ffe3c0).
