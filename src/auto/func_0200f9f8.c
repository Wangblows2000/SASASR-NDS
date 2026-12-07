/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114630[];
s32 func_02038350();
extern u8 data_021145c4[];
s32 func_020051b0();

void func_0200f9f8(void) {
    if (*(u32 *)((u8 *)data_02114630 + 0x4) != 0) {
        func_02038350(*(u32 *)data_02114630);
        s32 t0 = *(u32 *)((u8 *)data_02114630 + 0x4);
        if (t0 != 0) {
            func_020051b0(*(u32 *)data_021145c4, t0);
        }
        *(u32 *)((u8 *)data_02114630 + 0x4) = 0;
    }
}

#pragma thumb reset
