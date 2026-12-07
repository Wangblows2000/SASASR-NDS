/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202f8[];
extern u8 data_020fd9b8[];
extern u8 data_020fd9bc[];
extern u8 data_020fd9ba[];
s32 func_0207c964();

void func_02082958(void) {
    s32 t0 = *(u8 *)data_021202f8;
    s32 v1 = 2;
    if ((u32)t0 >= (u32)4) {
        v1 = 3;
    }
    func_0207c964(v1, *(u16 *)((u8 *)data_020fd9b8 + (t0 << 3)), *(u16 *)((u8 *)data_020fd9bc + (t0 << 3)), *(u16 *)((u8 *)data_020fd9ba + (t0 << 3)));
}

#pragma thumb reset
