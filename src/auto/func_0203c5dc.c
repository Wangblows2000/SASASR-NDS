/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021151c8[];
extern u8 data_021145c4[];
s32 func_020051b0();
s32 func_02038350();

void func_0203c5dc(void) {
    u32 t0 = *(u32 *)data_021151c8;
    if (t0 != 0) {
        u32 t1 = *(u32 *)data_021145c4;
        func_020051b0(t1);
    }
    u32 t2 = *(u32 *)((u8 *)data_021151c8 + 0x8);
    if (t2 != 0) {
        func_02038350();
        *(u32 *)((u8 *)data_021151c8 + 0x8) = 0;
    }
}

#pragma thumb reset
