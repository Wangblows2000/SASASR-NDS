/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206dfc0();
s32 func_020758c0();
extern u8 data_0211bf78[];
s32 func_020d5174();

s32 func_0206fe04(s32 p0) {
    s32 t0 = func_0206dfc0();
    s32 t1 = func_020758c0(1, t0);
    *(u32 *)((u8 *)data_0211bf78 + 0x4) = t1;
    s32 t2 = func_020758c0(1, 0x790);
    *(u32 *)data_0211bf78 = t2;
    func_020d5174(t2, 0, 0x790);
    *(u32 *)*(u32 *)data_0211bf78 = p0;
    *(u32 *)((u8 *)data_0211bf78 + 0x8) = 0;
    return 1;
}

#pragma thumb reset
