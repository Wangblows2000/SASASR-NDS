/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02081d68();
s32 func_02081cec();

void func_02081ce0(void) {
    func_02081d68();
    func_02081cec();
}

#pragma thumb reset
