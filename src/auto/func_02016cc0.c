/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02037fc8();
s32 func_0203818c();

void func_02016cc0(void) {
    func_02037fc8(1, 0x1bd000);
    func_02037fc8(2, 0);
    func_0203818c();
}

#pragma thumb reset
