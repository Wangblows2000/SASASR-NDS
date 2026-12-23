// asm: mcr p15 c6 (MPU protection region 7) write
#include <nitro/types.h>

asm void OS_SetProtectionRegion7(u32 region) {
    mcr p15, 0, r0, c6, c7, 0
    bx lr
}
