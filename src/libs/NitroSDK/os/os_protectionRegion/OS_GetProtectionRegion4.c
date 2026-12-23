// asm: mrc p15 c6 (protection region 4) read
#include <nitro/types.h>

asm u32 OS_GetProtectionRegion4(void) {
    mrc p15, 0, r0, c6, c4, 0
    bx lr
}
