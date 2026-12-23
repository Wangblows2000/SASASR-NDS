/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void MI_InitUncompContextLZ(u8 *p0, s32 p1, u8 *p2) {
    s32 t0 = *(u32 *)p2;
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = ((u32)t0 >> 8);
    *(u8 *)((u8 *)p0 + 0x11) = 3;
    *(u8 *)((u8 *)p0 + 0xf) = 0;
    *(u8 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u16 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0xe) = 0;
    s32 v1 = 0;
    if (((u32)(t0 << 0x1c) >> 0x1c) != 0) {
        v1 = 1;
    }
    *(u8 *)((u8 *)p0 + 0x12) = v1;
}

#pragma thumb reset
