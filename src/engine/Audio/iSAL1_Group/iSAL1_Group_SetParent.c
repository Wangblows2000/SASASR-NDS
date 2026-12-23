/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Group_SetParent(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x7c) = p1;
    *(u32 *)((u8 *)p1 + 0x80) = (u32)p0;
    return 0;
}

#pragma thumb reset
