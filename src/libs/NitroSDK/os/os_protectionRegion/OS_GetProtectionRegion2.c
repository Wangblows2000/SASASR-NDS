// asm: mrc p15 c6 (protection region 2) read
#include <nitro/types.h>

asm u32 OS_GetProtectionRegion2(void) {
    mrc p15, 0, r0, c6, c2, 0
    bx lr
}
