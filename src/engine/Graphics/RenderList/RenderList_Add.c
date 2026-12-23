/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void RenderList_Add(s32 p0, u8 *p1, s32 p2) {
    *(u32 *)((u8 *)(((s32)p0 + ((s32)p2 << 0xb)) + (*(u32 *)((u8 *)((u8 *)p0 + 0x2004) + ((s32)p2 << 2)) << 2)) + 0x4) = p1;
    *(u8 *)((u8 *)p1 + 0xf) = p2;
    *(u16 *)((u8 *)p1 + 0xc) = *(u32 *)((u8 *)((u8 *)p0 + 0x2004) + ((s32)p2 << 2));
    *(u32 *)((u8 *)((u8 *)p0 + 0x2004) + ((s32)p2 << 2)) = (*(u32 *)((u8 *)((u8 *)p0 + 0x2004) + ((s32)p2 << 2)) + 0x1);
}

#pragma thumb reset
