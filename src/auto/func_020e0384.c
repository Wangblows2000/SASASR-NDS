/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e00c8();
s32 func_020d86f4();

void func_020e0384(void) {
    func_020e00c8(2);
    func_020d86f4();
}

#pragma thumb reset
