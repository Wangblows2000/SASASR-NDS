/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOC_Bind();

void AOSS_Bind(s32 p0, u8 *p1, s32 p2) {
    *(u8 *)p1 = p2;
    SOC_Bind(p0, p1, p2);
}

#pragma thumb reset
