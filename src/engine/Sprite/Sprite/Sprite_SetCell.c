/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Sprite_SetCell(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u16 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x4) + 0x10)) {
        *(u32 *)((u8 *)p0 + 0x30) = p1;
    }
}

#pragma thumb reset
