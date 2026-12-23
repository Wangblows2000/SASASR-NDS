#include <nitro/types.h>
#include "libs/NitroSDK/os/os_protectionUnit.h"

// asm: mcr p15 control register (set bit 0)

asm void OS_EnableProtectionUnit(void) {
    mrc p15, 0, r0, c1, c0, 0
    orr r0, r0, #1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
}

// asm: mcr p15 control register (clear bit 0)

asm void OS_DisableProtectionUnit(void) {
    mrc p15, 0, r0, c1, c0, 0
    bic r0, r0, #1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
}

