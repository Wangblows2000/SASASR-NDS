/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();
s32 func_0206e7d8();

s32 func_0206f944(void) {
    s32 t0 = func_0206f1cc(1);
    s32 t1 = func_0206e7d8((t0 + 0xa));
    if (t1 == 1) {
        return 0x12;
    }
    return 0x11;
}

#pragma thumb reset
