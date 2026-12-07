/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c68[];
s32 func_0206316c();

void func_020653e0(s32 p0, s32 p1) {
    func_0206316c((*(u32 *)data_02118c68 + 0x2b4), p1, *(u32 *)data_02118c68);
}

#pragma thumb reset
