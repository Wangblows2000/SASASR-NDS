/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021090c4[];
extern u8 data_021090cc[];
s32 func_02028d7c();
s32 func_0205708c();
s32 func_0205603c();

s32 func_02056044(u8 *p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)p0 = (u32)data_021090c4;
    s32 t0 = *(u8 *)((u8 *)p0 + 0x34);
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p0 + 0x8) = p2;
    if (t0 == 1) {
        func_02028d7c(data_021090cc, ((u8 *)p0 + 0x10));
    } else {
        *(u32 *)((u8 *)p0 + 0xc) = p1;
    }
    func_0205708c(((u8 *)p0 + 0x10), p3, 0x20);
    s32 t1 = func_0205603c(((u8 *)p0 + 0x10));
    *(u32 *)((u8 *)p0 + 0x30) = t1;
    *(u8 *)((u8 *)p0 + 0x34) = 0;
    return (s32)p0;
}

#pragma thumb reset
