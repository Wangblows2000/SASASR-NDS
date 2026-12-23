// asm: mrc p15 c6 (protection region 3) read
#include <nitro/types.h>

asm u32 OS_GetProtectionRegion3(void) {
    mrc p15, 0, r0, c6, c3, 0
    bx lr
}
