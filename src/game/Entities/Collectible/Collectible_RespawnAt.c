/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Collectible_RespawnAt(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0xc) = *(u32 *)((u8 *)p1 + 0x8);
    *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x4) = 1;
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x40))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x40), 1);
}

#pragma thumb reset
