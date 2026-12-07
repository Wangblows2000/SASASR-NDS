/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064c94();
s32 func_02064bcc();
s32 func_020e85e8();
s32 func_020e8380();

void func_02055c60(s32 p0, u8 *p1) {
    func_02064c94(data_02118c0c, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 0xf0);
    s32 t0 = func_02064bcc(data_02118c0c, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        func_020e85e8(0x437f0000, *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4));
        s32 t1 = func_020e8380();
        *(u8 *)((u8 *)t0 + 0xb) = t1;
    }
}

#pragma thumb reset
