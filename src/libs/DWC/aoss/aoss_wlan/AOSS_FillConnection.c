/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AOSS_ConvertBssDesc();

void AOSS_FillConnection(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = p2;
    AOSS_ConvertBssDesc(p1, ((u8 *)p0 + 0x4), p2);
}

#pragma thumb reset
