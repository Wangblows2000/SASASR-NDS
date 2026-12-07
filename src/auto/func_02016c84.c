/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02037fc8();
s32 func_0203818c();

void func_02016c84(void) {
    func_02037fc8(1, 0x89800);
    func_02037fc8(2, 0x12c000);
    func_0203818c();
}

#pragma thumb reset
