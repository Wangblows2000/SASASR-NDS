/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a140();
extern u8 data_0210afd8[];
s32 func_0206c5a0();

void func_0206a4f0(s32 p0) {
    func_0206a140();
    func_0206a140(p0);
    func_0206c5a0(p0, data_0210afd8);
}

#pragma thumb reset
