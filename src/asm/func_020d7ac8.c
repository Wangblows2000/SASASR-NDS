// asm: CP15 protection region 1 setter (mcr p15 c6, c1)
#include <nitro/types.h>

asm void func_020d7ac8(u32 v) {
    mcr p15, 0, r0, c6, c1, 0
    bx lr
}
