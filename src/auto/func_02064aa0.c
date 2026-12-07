/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063f54();

void func_02064aa0(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_02063f54(data_02118bec, p1, p2, p2, p2, 0, 1, p3);
}

#pragma thumb reset
