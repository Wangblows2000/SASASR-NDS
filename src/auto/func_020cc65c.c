/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129484[];
s32 func_020cb318();

void func_020cc65c(s32 p0, s32 p1, s32 p2) {
    func_020cb318(p0, data_02129484, p1, ((s32)p1 + (s32)p2), 0xffff);
}

#pragma thumb reset
