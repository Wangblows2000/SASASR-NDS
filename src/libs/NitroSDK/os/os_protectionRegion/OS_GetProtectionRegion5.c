// asm: mrc p15 c6 (protection region 5) read
#include <nitro/types.h>

asm u32 OS_GetProtectionRegion5(void) {
    mrc p15, 0, r0, c6, c5, 0
    bx lr
}
