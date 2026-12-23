// asm: mrc p15 c6 (protection region 1) read
#include <nitro/types.h>

asm u32 OS_GetProtectionRegion1(void) {
    mrc p15, 0, r0, c6, c1, 0
    bx lr
}
