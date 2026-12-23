// asm: mcr p15 c6 (MPU protection region 3) write
#include <nitro/types.h>

asm void OS_SetProtectionRegion3(u32 region) {
    mcr p15, 0, r0, c6, c3, 0
    bx lr
}
