/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ghiInitFixedBuffer(s32 p0, u8 *p1, u8 *p2, s32 p3) {
    if ((s32)p0 == 0) {
        return 0;
    }
    if ((s32)p1 == 0) {
        return 0;
    }
    if ((s32)p2 == 0) {
        return 0;
    }
    if ((s32)p3 <= 0) {
        return 0;
    }
    *(u32 *)p1 = p0;
    *(u32 *)((u8 *)p1 + 0x8) = p3;
    *(u32 *)((u8 *)p1 + 0x4) = p2;
    *(u32 *)((u8 *)p1 + 0xc) = 0;
    *(u32 *)((u8 *)p1 + 0x10) = 0;
    *(u32 *)((u8 *)p1 + 0x14) = 0;
    *(u32 *)((u8 *)p1 + 0x18) = 1;
    *(u32 *)((u8 *)p1 + 0x1c) = 1;
    *(u32 *)((u8 *)p1 + 0x20) = 0;
    *(u8 *)p2 = 0;
    return 1;
}

#pragma thumb reset
