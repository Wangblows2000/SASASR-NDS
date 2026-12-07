/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209190c();
s32 func_020999a4();

s32 func_020922c0(void) {
    s32 t0 = func_0209190c();
    s32 v1 = t0;
    if (t0 == 0xff) {
        s32 t2 = func_020999a4(0);
        s32 v3 = v1;
        if (t2 != 0) {
            v3 = *(u8 *)((u8 *)t2 + 0x16);
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset
