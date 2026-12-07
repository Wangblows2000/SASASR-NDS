/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121c48[];
s32 func_020b8934();

void func_020b898c(s32 p0) {
    func_020b8934(data_02121c48, p0);
}

#pragma thumb reset
