#include <nitro/types.h>
#include "libs/NitroSDK/os/os_vramExclusive.h"
#include "libs/NitroSDK/os/os_system.h"

// asm: clz instruction (count leading zeros), no C equivalent in mwcc dsi/1.1

asm u32 OsCountZeroBits(u32 x) {
    clz r0, r0
    bx lr
}

#pragma thumb on

void OSi_InitVramExclusive(void) {
    s32 i;
    OSi_vramExclusive = 0;
    for (i = 0; i < 9; i++) {
        OSi_vramLockId[i] = 0;
    }
}

void OSi_UnlockVram(u32 mask, u16 id) {
    u32 enabled = OS_DisableInterrupts();
    u32 bits = (mask & OSi_vramExclusive) & 0x1ff;
    for (;;) {
        s32 bit = 31 - OsCountZeroBits(bits);
        u32 m;
        if (bit < 0) {
            break;
        }
        m = ~(1 << bit);
        bits &= m;
        if (id == OSi_vramLockId[bit]) {
            OSi_vramLockId[bit] = 0;
            OSi_vramExclusive &= m;
        }
    }
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset

