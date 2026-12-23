// asm: word fill loop with conditional stmlt r1!,{r0} (CpuFill32-style), not C-producible
#include <nitro/types.h>

asm void INITi_CpuClear32(u32 val, void *dst, u32 size) {
    add ip, r1, r2
@1:
    cmp r1, ip
    stmltia r1!, {r0}
    blt @1
    bx lr
}
