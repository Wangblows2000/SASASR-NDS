/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020aeaf4();
s32 func_020ad7a8();

s32 func_020adbbc(u8 *p0) {
    s32 t0 = func_020aeaf4();
    if (t0 == 0) {
        return 0;
    }
    s32 v1 = 0;
    if (*(u32 *)((u8 *)p0 + 0xc) != 6) {
        v1 = 1;
    }
    s32 t2 = func_020ad7a8(p0, 2, v1);
    if (t2 == 0) {
        return 0;
    }
    return 1;
}

#pragma thumb reset
