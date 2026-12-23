#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Sounder_SetRandomVolume(u8 *o, u16 a, u16 b) {
    *(u16 *)(o + 0xac) = b;
    *(u16 *)(o + 0xaa) = a;
    return 0;
}

#pragma thumb reset
