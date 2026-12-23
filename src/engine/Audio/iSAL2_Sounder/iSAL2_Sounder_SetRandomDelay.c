/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Sounder_SetRandomDelay(s32 p0, u8 *p1, u8 *p2) {
    *(u32 *)((u8 *)p0 + 0xc0) = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0xc4) = *(u32 *)p2;
    return 0;
}

#pragma thumb reset
