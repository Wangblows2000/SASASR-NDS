/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021205fc[];
s32 func_020996c0();
s32 func_020b0b84();

void func_020996f4(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_021205fc + 0x4);
    *(u8 *)((u8 *)t0 + 0x16) = p0;
    s32 t1 = func_020996c0(p0, t0);
    s32 t2 = *(u32 *)((u8 *)t1 + 0x10);
    if (t2 != 0) {
        s32 t3 = func_020996c0(t2);
        func_020b0b84(*(u32 *)((u8 *)t3 + 0x10));
    }
}

#pragma thumb reset
