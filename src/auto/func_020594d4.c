/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02058f24();
extern u8 data_02109844[];
extern u8 data_0210989c[];
s32 func_0205603c();
s32 func_02059538();

s32 func_020594d4(u8 *p0, s32 p1, s32 p2) {
    func_02058f24();
    *(u32 *)p0 = (u32)data_02109844;
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)p0 + 0x44) = 0;
    *(u32 *)((u8 *)p0 + 0x48) = 0;
    *(u32 *)((u8 *)p0 + 0x4c) = 0;
    *(u32 *)((u8 *)p0 + 0x50) = 0;
    *(u32 *)((u8 *)p0 + 0x54) = 0;
    s32 t0 = func_0205603c(data_0210989c);
    *(u32 *)((u8 *)p0 + 0x28) = t0;
    func_02059538(p0);
    *(u32 *)((u8 *)p0 + 0x68) = p2;
    return (s32)p0;
}

#pragma thumb reset
