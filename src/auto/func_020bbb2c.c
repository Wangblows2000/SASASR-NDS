/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];
s32 func_020bba04();

void func_020bbb2c(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x6c);
        if (t1 != 0) {
            func_020bba04(*(u32 *)((u8 *)t0 + 0x68), t1, 0, 0);
            *(u32 *)((u8 *)t0 + 0x6c) = 0;
        }
    }
}

#pragma thumb reset
