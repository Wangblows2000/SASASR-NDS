/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void DWCUtilText_Clear(u8 *p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x14) + 0x4))(p0, p1, *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x14) + 0x4));
}

#pragma thumb reset
