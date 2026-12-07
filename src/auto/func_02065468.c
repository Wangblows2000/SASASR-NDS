/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c68[];
s32 func_020661cc();

void func_02065468(s32 p0, s32 p1) {
    func_020661cc((*(u32 *)data_02118c68 + 0x2a4), p1, *(u32 *)data_02118c68);
}

#pragma thumb reset
