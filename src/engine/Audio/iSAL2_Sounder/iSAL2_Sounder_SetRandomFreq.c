/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Sounder_SetRandomFreq(s32 p0, u8 *p1, u8 *p2) {
    *(u32 *)((u8 *)p0 + 0xb4) = *(u32 *)p2;
    *(u32 *)((u8 *)p0 + 0xb0) = *(u32 *)p1;
    return 0;
}

#pragma thumb reset
