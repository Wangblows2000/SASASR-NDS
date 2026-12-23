#include <nitro/types.h>
#include "libs/NitroSDK/os/os_protectionRegion.h"

// asm: mrc/mcr p15 c2 (instruction cachability) set bits

asm void OS_EnableICacheForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c2, c0, 1
    orr r1, r1, r0
    mcr p15, 0, r1, c2, c0, 1
    bx lr
}

// asm: mrc/mcr p15 c2 (instruction cachability) clear bits

asm void OS_DisableICacheForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c2, c0, 1
    bic r1, r1, r0
    mcr p15, 0, r1, c2, c0, 1
    bx lr
}

// asm: mrc/mcr p15 c2 (data cachability) set bits

asm void OS_EnableDCacheForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c2, c0, 0
    orr r1, r1, r0
    mcr p15, 0, r1, c2, c0, 0
    bx lr
}

// asm: mrc/mcr p15 c2 (data cachability) clear bits

asm void OS_DisableDCacheForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c2, c0, 0
    bic r1, r1, r0
    mcr p15, 0, r1, c2, c0, 0
    bx lr
}

// asm: mrc/mcr p15 c5 (data access permission) read-modify-write

asm void OS_SetDPermissionsForProtectionRegion(u32 mask, u32 val) {
    mrc p15, 0, r2, c5, c0, 2
    bic r2, r2, r0
    orr r2, r2, r1
    mcr p15, 0, r2, c5, c0, 2
    bx lr
}

// asm: mrc/mcr p15 c3 (write buffer) set bits

asm void OS_EnableWriteBufferForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c3, c0, 0
    orr r1, r1, r0
    mcr p15, 0, r1, c3, c0, 0
    bx lr
}

// asm: mrc/mcr p15 c3 (write buffer) clear bits

asm void OS_DisableWriteBufferForProtectionRegion(u32 mask) {
    mrc p15, 0, r1, c3, c0, 0
    bic r1, r1, r0
    mcr p15, 0, r1, c3, c0, 0
    bx lr
}

void OS_SetProtectionRegionParam(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)kProtectionRegionFuncs_os_protectionRegion + ((s32)p0 << 2)))(p1, p1, *(u32 *)((u8 *)kProtectionRegionFuncs_os_protectionRegion + ((s32)p0 << 2)));
}

// asm: CP15 protection region 0 setter (mcr p15 c6, c0)

asm void OS_SetProtectionRegion0(u32 v) {
    mcr p15, 0, r0, c6, c0, 0
    bx lr
}

// asm: CP15 protection region 1 setter (mcr p15 c6, c1)

asm void OS_SetProtectionRegion1(u32 v) {
    mcr p15, 0, r0, c6, c1, 0
    bx lr
}

// asm: CP15 protection region 2 setter (mcr p15 c6, c2)

asm void OS_SetProtectionRegion2(u32 v) {
    mcr p15, 0, r0, c6, c2, 0
    bx lr
}

// asm: mcr p15 c6 (MPU protection region 3) write

asm void OS_SetProtectionRegion3(u32 region) {
    mcr p15, 0, r0, c6, c3, 0
    bx lr
}

// asm: mcr p15 c6 (MPU protection region 4) write

asm void OS_SetProtectionRegion4(u32 region) {
    mcr p15, 0, r0, c6, c4, 0
    bx lr
}

// asm: mcr p15 c6 (MPU protection region 5) write

asm void OS_SetProtectionRegion5(u32 region) {
    mcr p15, 0, r0, c6, c5, 0
    bx lr
}

// asm: mcr p15 c6 (MPU protection region 6) write

asm void OS_SetProtectionRegion6(u32 region) {
    mcr p15, 0, r0, c6, c6, 0
    bx lr
}

// asm: mcr p15 c6 (MPU protection region 7) write

asm void OS_SetProtectionRegion7(u32 region) {
    mcr p15, 0, r0, c6, c7, 0
    bx lr
}

// asm: mrc p15 c6 (MPU protection region 0) read

asm u32 OS_GetProtectionRegion0(void) {
    mrc p15, 0, r0, c6, c0, 0
    bx lr
}

// asm: mrc p15 c6 (protection region 1) read

asm u32 OS_GetProtectionRegion1(void) {
    mrc p15, 0, r0, c6, c1, 0
    bx lr
}

// asm: mrc p15 c6 (protection region 2) read

asm u32 OS_GetProtectionRegion2(void) {
    mrc p15, 0, r0, c6, c2, 0
    bx lr
}

// asm: mrc p15 c6 (protection region 3) read

asm u32 OS_GetProtectionRegion3(void) {
    mrc p15, 0, r0, c6, c3, 0
    bx lr
}

// asm: mrc p15 c6 (protection region 4) read

asm u32 OS_GetProtectionRegion4(void) {
    mrc p15, 0, r0, c6, c4, 0
    bx lr
}

// asm: mrc p15 c6 (protection region 5) read

asm u32 OS_GetProtectionRegion5(void) {
    mrc p15, 0, r0, c6, c5, 0
    bx lr
}

// asm: mrc p15 c6 (protection region 6) read

asm u32 OS_GetProtectionRegion6(void) {
    mrc p15, 0, r0, c6, c6, 0
    bx lr
}

// asm: mrc p15 c6 (protection region 7) read

asm u32 OS_GetProtectionRegion7(void) {
    mrc p15, 0, r0, c6, c7, 0
    bx lr
}

void OS_SetProtectionRegion(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())OS_SetProtectionRegionParam)(p0, (((s32)p2 | ((s32)p1 & (-0x1000 << ((u32)(s32)((u8 *)p2 + -0x16) >> 1)))) | 1), p2);
}

