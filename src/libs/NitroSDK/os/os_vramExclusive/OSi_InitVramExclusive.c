#include <nitro/types.h>

extern u32 OSi_vramExclusive;
extern u16 OSi_vramLockId[];

#pragma thumb on

void OSi_InitVramExclusive(void) {
    s32 i;
    OSi_vramExclusive = 0;
    for (i = 0; i < 9; i++) {
        OSi_vramLockId[i] = 0;
    }
}

#pragma thumb reset
