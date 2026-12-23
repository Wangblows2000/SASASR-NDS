// asm: CP15 protection region 0 setter (mcr p15 c6, c0)
#include <nitro/types.h>

asm void OS_SetProtectionRegion0(u32 v) {
    mcr p15, 0, r0, c6, c0, 0
    bx lr
}
