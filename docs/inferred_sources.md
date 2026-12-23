# Byte-exact functions whose C is inferred

Every function here compiles to the ROM's bytes and passes the ROM SHA-1, but part of the
source is a device to get those bytes, or one of several spellings that all match. Do not
read these as evidence of what the original code looked like. Revisit them when a type,
macro or file boundary becomes known.

## Not plausible as original source

| Function | File | Why |
|---|---|---|
| func_02068fc8 | `src/w447/func_02068fc8.c` | Unused parameters plus a dead write, only to get the bytes. |
| func_02089068 | `src/w675/func_02089068.c` | Writes a 4-byte pointer into a `u8` local (undefined behaviour in C). |
| func_02089994 | `src/w441/func_02089994.c` | Addresses data_02120374 as `&data_02120378[-1]`. Merge with src/w29/func_02089abc.c, which defines it. |
| func_0208b658 | `src/w689/func_0208b658.c` | Assert-style `||` with an extra `?:` and `opt_optimizecontrolflow off`; the macro is unknown. |
| func_020d3db8 | `src/w680/func_020d3db8.c` | `opt_lifetimes off`, and a global declared const but written through a cast. |
| func_02012be8 | `src/w680/func_02012be8.c` | Volatile path pointer in the key inline. |
| func_020344d8 | `src/w633/func_020344d8.c` | Two copies of one map template, plus casts that only keep dead stack slots. |
| func_0202e41c | `src/w662/func_0202e41c.c` | A volatile read forces the operand order of an add. |
| func_02030384 | `src/w701/func_02030384.c` | `(u32)&` accessor and one volatile read. |
| func_02016320 | `src/w632/func_02016320.c` | Namespace redeclaration to get a second pool word; the original file probably defined the global. |
| func_02006db4 | `src/w624/func_02006db4.c` | Repeated dead zero stores; other dead statements would match too. |
| func_02039c84 | `src/w611/func_02039c84.c` | `pad` local and a separate literal 2 under `opt_propagation off`. |
| func_02041254 | `src/w681/func_02041254.c` | `extern T *const`; the original was probably a function-local static. |

## Static initialisers

32 of the 65 `__sinit_*` functions (`src/sinit/__sinit_*.c`, `src/w105`, `src/w106`) are plain
C functions placed in `.init` by a section pragma; their `.ctor` words stay in the gap object.
The original was C++ static initialisation. The other 33 (`src/sinit/*.cpp`) are real C++
statics whose initialiser and `.ctor` word the compiler generates.

## Smaller inferred details

| Function | File | Why |
|---|---|---|
| func_020c2c20 | `src/w673/func_020c2c20.c` | Volatile index read. Not needed if the file defines data_0212513c.. itself, as src/w713/func_020c2b58.c does; merge the two. |
| func_0207bfd0 | `src/w682/func_0207bfd0.c` | Two volatile stores. |
| func_020d5fcc | `src/w677/func_020d5fcc.c` | Dead assignment before the loop. |
| func_020526f0 | `src/w678/func_020526f0.c` | `opt_common_subs off` inferred from the output only. |
| func_020681b0 | `src/w644/func_020681b0.c` | Compiler version inferred (dsi/1.2); several later ones also match. |
| func_020691d8 | `src/w652/func_020691d8.c` | Which opcode goes through a local is a free choice. |
| func_0200b87c | `src/w687/func_0200b87c.c` | Three spellings of one address; others also match. |
| func_02095110 | `src/w665/func_02095110.c` | Declares func_02095e3c as returning u8; its own file says s32. |
| func_020a01f4 | `src/w618/func_020a01f4.c` | Declares func_0209b2f8 non-void; its own file says void. |
| func_02008f88 | `src/w675/func_02008f88.c` | Declares func_020372ac as `bool`; other files say BOOL. |
| func_02074b80 | `src/w680/func_02074b80.c` | Argument of func_02073dec inferred from r0 staying live. |
| func_0200d8b8 | `src/w680/func_0200d8b8.c` | Argument of func_02037fe0 inferred the same way. |
| func_020bc76c | `src/w712/func_020bc76c.c` | One generator struct is split into two globals that reach each other by adjacency; 21 of the 33 statics have no symbol yet. |
| func_02003404 | `src/w710/func_02003404.c` | Compiler version inferred (dsi/1.2); several later ones also match. |
| func_020c2b58 | `src/w713/func_020c2b58.c` | Defines five .bss variables, of which only data_0212513c has a symbol. |
| func_0205e33c | `src/w700/func_0205e33c.c` | Four .bss words are placeholders whose use is unknown. |
| func_020d66f4, func_020d8e9c | `src/asm/` | Written as asm because no C form gave the register choice; hand-written origin is assumed. |
