/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c68[];
s32 func_02062ee8();

void func_020653b8(s32 p0, s32 p1) {
    func_02062ee8((*(u32 *)data_02118c68 + 0x2ac), p1, *(u32 *)data_02118c68);
}

#pragma thumb reset
