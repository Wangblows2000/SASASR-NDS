// asm: cp15 data-cache clean range (mcr c7,c10,1)
#include <nitro/types.h>

asm void DC_StoreRange(void *addr, u32 size) {
    add r1, r1, r0
    bic r0, r0, #0x1f
@1:
    mcr p15, 0, r0, c7, c10, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt @1
    bx lr
}
