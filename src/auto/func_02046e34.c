/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117844[];
s32 func_020466b4();

void func_02046e34(s32 p0) {
    func_020466b4(*(u32 *)data_02117844, p0);
}

#pragma thumb reset
