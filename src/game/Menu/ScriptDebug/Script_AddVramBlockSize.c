/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Script_AddVramBlockSize(s32 p0, s32 p1, u8 *p2) {
    *(u32 *)p2 = (*(u32 *)p2 + (s32)p1);
}

#pragma thumb reset
