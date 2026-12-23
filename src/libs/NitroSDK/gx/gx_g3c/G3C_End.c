/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G3CS_Direct0();
s32 G3C_UpdateGXDLInfo();

void G3C_End(s32 p0) {
    G3CS_Direct0(p0, 0x41);
    G3C_UpdateGXDLInfo(p0, 0);
}

#pragma thumb reset
