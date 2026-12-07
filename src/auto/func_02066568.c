/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020661f4();

s32 func_02066568(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x18);
    s32 t1 = func_020661f4((*(u32 *)((u8 *)p0 + 0xdc) + 0x2a4), p1, *(u32 *)((u8 *)p0 + 0xdc));
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x18) = t1;
    s32 t2 = *(u32 *)((u8 *)p0 + 0x120);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x18) == 0) {
        *(u32 *)((u8 *)t2 + 0x18) = t0;
        return 0;
    }
    *(u8 *)((u8 *)p0 + 0xce) = (*(u8 *)((u8 *)p0 + 0xce) | 0x10);
    *(u32 *)((u8 *)p0 + 0x11c) = 0;
    *(u32 *)((u8 *)p0 + 0x3c8) = 0;
    return 1;
}

#pragma thumb reset
