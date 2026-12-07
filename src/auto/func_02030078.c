/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038328();
s32 func_02024ab0();

void func_02030078(void) {
    s32 t0 = func_02038328(0xc74);
    if (t0 != 0) {
        func_02024ab0();
    }
}

#pragma thumb reset
