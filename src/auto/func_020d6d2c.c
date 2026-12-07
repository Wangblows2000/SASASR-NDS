/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129708[];
s32 func_020d6870();
s32 func_020d69b0();
s32 func_020d8410();

void func_020d6d2c(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)*(u32 *)((u8 *)data_02129708 + 0x8);
    if ((s32)p0 != 0) {
        *(u32 *)((u8 *)t1 + 0x78) = p0;
        func_020d6870(p0, t1);
    }
    *(u32 *)((u8 *)t1 + 0x64) = 0;
    func_020d69b0(0);
    func_020d8410(t0);
}

#pragma thumb reset
