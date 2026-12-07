/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021294e0[];
s32 func_020cc528();
s32 func_020cb66c();

void func_020cc680(s32 p0) {
    if (*(u32 *)data_021294e0 == 0) {
        *(u32 *)data_021294e0 = 1;
        func_020cc528(p0, data_021294e0, 1);
        func_020cb66c();
    }
}

#pragma thumb reset
