/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02058cc4();
s32 func_0205a500();

void func_0205a318(s32 p0) {
    s32 t0 = func_02058cc4();
    if (t0 == 0) {
        func_0205a500(p0);
    }
}

#pragma thumb reset
