/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129484[];
s32 func_020cc34c();

void func_020cc648(s32 p0, s32 p1) {
    func_020cc34c(data_02129484, p0, p1);
}

#pragma thumb reset
