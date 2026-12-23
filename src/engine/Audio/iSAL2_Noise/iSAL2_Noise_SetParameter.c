/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Noise_SetParameter(s32 p0, s32 p1, u8 *p2) {
    if ((u32)(s32)p1 >= (u32)8) {
        return 1;
    }
    *(u32 *)(((s32)p0 + ((s32)p1 << 2)) + 0x88) = *(u32 *)p2;
    return 0;
}

#pragma thumb reset
