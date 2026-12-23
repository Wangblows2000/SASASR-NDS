/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G3CS_Direct1();
s32 G3C_UpdateGXDLInfo();

void G3C_Begin(s32 p0, s32 p1) {
    G3CS_Direct1(p0, 0x40, p1);
    G3C_UpdateGXDLInfo(p0, 1);
}

#pragma thumb reset
