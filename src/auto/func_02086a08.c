/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212032c[];
extern u8 data_020fdbe8[];
extern u8 data_020fdbec[];
extern u8 data_020fdbea[];
extern u8 data_020fdbee[];
s32 func_0207c9d0();
s32 func_0207c964();

void func_02086a08(void) {
    s32 t0 = *(u8 *)data_0212032c;
    if ((u32)t0 < (u32)4) {
        func_0207c9d0(*(u16 *)((u8 *)data_020fdbe8 + (t0 << 3)), *(u16 *)((u8 *)data_020fdbec + (t0 << 3)), *(u16 *)((u8 *)data_020fdbea + (t0 << 3)), *(u16 *)((u8 *)data_020fdbee + (t0 << 3)));
        return;
    }
    func_0207c964(0, *(u16 *)((u8 *)data_020fdbe8 + (t0 << 3)), *(u16 *)((u8 *)data_020fdbec + (t0 << 3)), *(u16 *)((u8 *)data_020fdbea + (t0 << 3)));
}

#pragma thumb reset
