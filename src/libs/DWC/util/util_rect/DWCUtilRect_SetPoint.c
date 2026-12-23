/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void DWCUtilRect_SetPoint(s32 p0, s32 p1, u8 *p2) {
    *(u16 *)p2 = p0;
    *(u16 *)((u8 *)p2 + 0x2) = p1;
}

#pragma thumb reset
