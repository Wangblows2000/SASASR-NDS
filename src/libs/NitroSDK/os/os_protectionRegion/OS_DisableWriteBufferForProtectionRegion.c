// asm: mrc/mcr p15 c3 (write buffer) clear bits
#include <nitro/types.h>

asm void OS_DisableWriteBufferForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c3, c0, 0
    bic r1, r1, r0
    mcr p15, 0, r1, c3, c0, 0
    bx lr
}
