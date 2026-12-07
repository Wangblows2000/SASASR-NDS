/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121bb4[];
s32 func_020d5368();

void func_020b5cf8(s32 p0) {
    func_020d5368(p0, data_02121bb4, 6);
}

#pragma thumb reset
