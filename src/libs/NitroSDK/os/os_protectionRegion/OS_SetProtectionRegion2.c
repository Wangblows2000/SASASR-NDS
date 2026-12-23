// asm: CP15 protection region 2 setter (mcr p15 c6, c2)
#include <nitro/types.h>

asm void OS_SetProtectionRegion2(u32 v) {
    mcr p15, 0, r0, c6, c2, 0
    bx lr
}
