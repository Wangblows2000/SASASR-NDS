// asm: mrc/mcr p15 c2 (instruction cachability) clear bits
#include <nitro/types.h>

asm void OS_DisableICacheForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c2, c0, 1
    bic r1, r1, r0
    mcr p15, 0, r1, c2, c0, 1
    bx lr
}
