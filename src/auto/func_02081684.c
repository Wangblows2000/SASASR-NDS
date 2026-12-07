/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02081694();
s32 func_020816b8();
s32 func_020816bc();

void func_02081684(void) {
    func_02081694();
    func_020816b8();
    func_020816bc();
}

#pragma thumb reset
