// asm: mrc/mcr p15 c2 (data cachability) clear bits
#include <nitro/types.h>

asm void func_020d7a60(u32 mask) {
    mrc p15, 0, r1, c2, c0, 0
    bic r1, r1, r0
    mcr p15, 0, r1, c2, c0, 0
    bx lr
}
