/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c9558();
s32 func_020d86f4();

void func_020c9564(void) {
    s32 t0 = func_020c9558();
    if (t0 == 0) {
        func_020d86f4();
    }
}

#pragma thumb reset
