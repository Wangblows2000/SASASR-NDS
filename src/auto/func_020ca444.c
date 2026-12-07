/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ca0a4();
extern u8 data_02128f80[];
s32 func_020d849c();
s32 func_020c9594();
s32 func_020d6784();
s32 func_020c959c();
extern u8 data_02128fac[];
s32 func_020c95e4();
s32 func_020d67dc();

void func_020ca444(void) {
    *(u32 *)((u8 *)data_02128f80 + 0xc) = (u32)func_020ca0a4;
    s32 t0 = func_020d849c(data_02128f80, (u32)func_020ca0a4);
    if (t0 == 1) {
        s32 t1 = func_020c9594();
        s32 t2 = *(u32 *)(t1 + 0x80);
        if (t2 != 0) {
            s32 t3 = func_020d6784(t2);
            func_020c959c(((u32)(t3 << 0x10) >> 0x10));
            s32 t4 = func_020c9594();
            func_020ca0a4(0, data_02128fac, *(u32 *)(t4 + 0x80), 0x88);
            func_020c95e4(((u32)(t3 << 0x10) >> 0x10));
            func_020d67dc(((u32)(t3 << 0x10) >> 0x10));
        }
    }
}

#pragma thumb reset
