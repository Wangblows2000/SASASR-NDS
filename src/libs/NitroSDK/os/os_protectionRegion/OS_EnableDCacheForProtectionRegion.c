// asm: mrc/mcr p15 c2 (data cachability) set bits
#include <nitro/types.h>

asm void OS_EnableDCacheForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c2, c0, 0
    orr r1, r1, r0
    mcr p15, 0, r1, c2, c0, 0
    bx lr
}
