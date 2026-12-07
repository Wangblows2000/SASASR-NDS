/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02058c18();
s32 func_0205a500();

void func_0205a28c(s32 p0) {
    s32 t0 = func_02058c18();
    if (t0 == 0) {
        func_0205a500(p0);
    }
}

#pragma thumb reset
