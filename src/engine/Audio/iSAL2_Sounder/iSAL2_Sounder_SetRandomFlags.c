/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Sounder_SetRandomFlags(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0xc8) = p1;
    return 0;
}

#pragma thumb reset
