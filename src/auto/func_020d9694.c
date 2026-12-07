/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d964c();
s32 func_020d9670();

s32 func_020d9694(void) {
    s32 t0 = func_020d964c();
    s32 t1 = func_020d9670();
    return ((0x100 - t0) - t1);
}

#pragma thumb reset
