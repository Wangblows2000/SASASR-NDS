/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Hud_SetWrongWay(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x8c) = p1;
}

#pragma thumb reset
