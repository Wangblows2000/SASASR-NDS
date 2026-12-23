/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G3CS_Direct1();
s32 G3C_UpdateGXDLInfo();

void G3C_TexPlttBase(s32 p0, s32 p1, s32 p2) {
    s32 v0 = 1;
    if ((s32)p2 != 2) {
        v0 = 0;
    }
    G3CS_Direct1(p0, 0x2b, ((u32)(s32)p1 >> (4 - v0)), p1);
    G3C_UpdateGXDLInfo(p0, 1);
}

#pragma thumb reset
