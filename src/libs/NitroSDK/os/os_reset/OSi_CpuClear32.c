// asm: hand-written word fill: stmlt r1!, {r0} store-multiple with writeback, conditional loop without a guard branch
#include <nitro/types.h>

// r0 = fill value, r1 = destination, r2 = size in bytes
asm void OSi_CpuClear32(void) {
    add ip, r1, r2
@loop:
    cmp r1, ip
    stmltia r1!, {r0}
    blt @loop
    bx lr
}
