// asm: mcr p15 control register (set bit 0)
#include <nitro/types.h>

asm void func_020d7a10(void) {
    mrc p15, 0, r0, c1, c0, 0
    orr r0, r0, #1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
}
