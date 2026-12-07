/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117844[];
s32 func_0204695c();

void func_0204658c(s32 p0) {
    func_0204695c(*(u32 *)data_02117844, p0);
}

#pragma thumb reset
