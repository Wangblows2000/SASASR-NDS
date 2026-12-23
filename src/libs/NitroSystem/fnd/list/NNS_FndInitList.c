/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NNS_FndInitList(u8 *p0, s32 p1) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u16 *)((u8 *)p0 + 0x8) = 0;
    *(u16 *)((u8 *)p0 + 0xa) = p1;
}

#pragma thumb reset
