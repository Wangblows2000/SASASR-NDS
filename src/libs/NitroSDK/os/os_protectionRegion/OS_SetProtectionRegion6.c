// asm: mcr p15 c6 (MPU protection region 6) write
#include <nitro/types.h>

asm void OS_SetProtectionRegion6(u32 region) {
    mcr p15, 0, r0, c6, c6, 0
    bx lr
}
