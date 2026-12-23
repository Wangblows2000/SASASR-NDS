// asm: mrc p15 c6 (protection region 7) read
#include <nitro/types.h>

asm u32 OS_GetProtectionRegion7(void) {
    mrc p15, 0, r0, c6, c7, 0
    bx lr
}
