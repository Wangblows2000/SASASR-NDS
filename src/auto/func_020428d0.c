/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02042994();

s32 func_020428d0(s32 p0, s32 p1) {
    s32 v0 = (s32)p1;
    s32 v1;
    if (*(u8 *)((u8 *)p0 + 0xd4) != 0) {
        s32 t2 = *(u32 *)((u8 *)((u8 *)p0 + 0x3d8) + (*(u8 *)((u8 *)p0 + 0xd5) << 2));
        *(u32 *)((u8 *)((u8 *)p0 + 0x3d8) + (*(u8 *)((u8 *)p0 + 0xd5) << 2)) = v0;
        *(u32 *)((u8 *)p0 + 0x3e8) = v0;
        *(u8 *)((u8 *)p0 + 0x3ec) = 1;
        v0 = 1;
        v1 = t2;
    } else {
        s32 t3 = *(u32 *)((u8 *)p0 + 0x3e8);
        *(u32 *)((u8 *)p0 + 0x3e8) = v0;
        v1 = t3;
    }
    func_02042994(p0, v0);
    return v1;
}

#pragma thumb reset
