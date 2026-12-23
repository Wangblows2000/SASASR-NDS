/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FSi_RomFatGetFilePosition(s32 p0, u8 *p1, u8 *p2) {
    *(u32 *)p2 = (*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0xc) - *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0x4) + 0x4));
    return 0;
}

#pragma thumb reset
