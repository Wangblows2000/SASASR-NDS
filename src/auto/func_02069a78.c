/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210bef0[];
s32 func_0206ca10();

void func_02069a78(s32 p0, s32 p1) {
    func_0206ca10(p1, data_0210bef0);
}

#pragma thumb reset
