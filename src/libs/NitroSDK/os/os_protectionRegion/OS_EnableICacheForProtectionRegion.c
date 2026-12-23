// asm: mrc/mcr p15 c2 (instruction cachability) set bits
#include <nitro/types.h>

asm void OS_EnableICacheForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c2, c0, 1
    orr r1, r1, r0
    mcr p15, 0, r1, c2, c0, 1
    bx lr
}
