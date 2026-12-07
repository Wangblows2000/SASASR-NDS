/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf84[];
s32 func_020d72bc();
s32 func_020d72f8();

void func_02071a0c(s32 p0) {
    func_020d72bc((*(u32 *)((u8 *)data_0211bf84 + 0x4) + 0x13d8));
    s32 t0 = *(u32 *)((u8 *)data_0211bf84 + 0x4);
    *(u32 *)((u8 *)t0 + 0x1004) = p0;
    func_020d72f8((*(u32 *)((u8 *)data_0211bf84 + 0x4) + 0x13d8), t0);
}

#pragma thumb reset
