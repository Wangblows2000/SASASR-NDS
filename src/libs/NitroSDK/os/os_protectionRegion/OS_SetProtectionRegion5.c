// asm: mcr p15 c6 (MPU protection region 5) write
#include <nitro/types.h>

asm void OS_SetProtectionRegion5(u32 region) {
    mcr p15, 0, r0, c6, c5, 0
    bx lr
}
