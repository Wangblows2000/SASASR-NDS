/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf84[];
s32 func_020d72bc();
s32 func_020d72f8();

s32 func_02071310(void) {
    s32 t0 = *(u32 *)((u8 *)data_0211bf84 + 0x4);
    if (t0 == 0) {
        return 0x16;
    }
    func_020d72bc((t0 + 0x13d8));
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)data_0211bf84 + 0x4) + 0x1004);
    func_020d72f8((*(u32 *)((u8 *)data_0211bf84 + 0x4) + 0x13d8), *(u32 *)((u8 *)data_0211bf84 + 0x4));
    return t1;
}

#pragma thumb reset
