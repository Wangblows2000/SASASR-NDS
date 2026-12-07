/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021135c0[];
s32 func_020e3a28();
s32 func_020b2a5c();
s32 func_0209c198();
s32 func_020b217c();

void func_020b2588(u8 *p0, u8 *p1, s32 p2) {
    s32 t0 = func_020e3a28(p2, data_021135c0);
    s32 v1 = 1;
    if (t0 == 0) {
        v1 = 0;
    }
    func_020b2a5c(p1, p2);
    if (v1 != 0) {
        s32 t2 = *(u8 *)((u8 *)p1 + 0x14);
        s32 v3 = 4;
        if ((4 & *(u8 *)((u8 *)p1 + 0x14)) != 0) {
            v3 = 0x41;
        } else {
            v3 = 0x42;
        }
        *(u8 *)((u8 *)p1 + 0x14) = (v3 | t2);
        s32 t4 = *(u8 *)((u8 *)p1 + 0x14);
        s32 t5 = (0xf3 & *(u8 *)((u8 *)p1 + 0x14));
        *(u8 *)((u8 *)p1 + 0x14) = t5;
        s32 t6 = func_0209c198(t5, t4);
        *(u32 *)((u8 *)p1 + 0x1c) = (t6 - *(u32 *)((u8 *)p1 + 0x1c));
        func_020b217c(((u8 *)p0 + 0x8), p1);
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x44))(p0, 0, p1, *(u32 *)((u8 *)p0 + 0x48));
    }
}

#pragma thumb reset
