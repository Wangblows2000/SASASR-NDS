// asm: mrc/mcr p15 c5 (data access permission) read-modify-write
#include <nitro/types.h>

asm void OS_SetDPermissionsForProtectionRegion(u32 mask, u32 val) {
    mrc p15, 0, r2, c5, c0, 2
    bic r2, r2, r0
    orr r2, r2, r1
    mcr p15, 0, r2, c5, c0, 2
    bx lr
}
