/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149f8[];
s32 func_020c65a8();

void func_0201827c(void) {
    s32 t0 = *(u32 *)0x2fffc3c;
    if (t0 != *(u32 *)((u8 *)data_021149f8 + 0x8)) {
        func_020c65a8();
        *(u32 *)((u8 *)data_021149f8 + 0x8) = t0;
    }
}

#pragma thumb reset
