/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064bcc();
s32 func_020e834c();

void func_02055da4(s32 p0, u8 *p1) {
    s32 t0 = func_02064bcc(data_02118c0c, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        s32 t1 = func_020e834c(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4));
        *(u32 *)((u8 *)t0 + 0x14) = t1;
        s32 t2 = func_020e834c(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8));
        *(u32 *)((u8 *)t0 + 0x18) = t2;
    }
}

#pragma thumb reset
