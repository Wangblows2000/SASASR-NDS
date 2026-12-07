/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6f0[];
s32 func_020dab18();

void func_020dabbc(s32 p0) {
    func_020dab18(data_0212b6f0, p0);
}

#pragma thumb reset
