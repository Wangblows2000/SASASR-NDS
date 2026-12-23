/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ghiResizeBuffer();

s32 ghiInitBuffer(s32 p0, u8 *p1, s32 p2, s32 p3) {
    if ((s32)p0 == 0) {
        return 0;
    }
    if ((s32)p1 == 0) {
        return 0;
    }
    if ((s32)p2 <= 0) {
        return 0;
    }
    if ((s32)p3 <= 0) {
        return 0;
    }
    *(u32 *)p1 = p0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)p1 + 0x8) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = 0;
    *(u32 *)((u8 *)p1 + 0x10) = 0;
    *(u32 *)((u8 *)p1 + 0x14) = p3;
    *(u32 *)((u8 *)p1 + 0x18) = 0;
    *(u32 *)((u8 *)p1 + 0x1c) = 0;
    *(u32 *)((u8 *)p1 + 0x20) = 0;
    s32 t0 = ghiResizeBuffer(p1, p2);
    if (t0 == 0) {
        return 0;
    }
    *(u8 *)*(u32 *)((u8 *)p1 + 0x4) = 0;
    return 1;
}

#pragma thumb reset
