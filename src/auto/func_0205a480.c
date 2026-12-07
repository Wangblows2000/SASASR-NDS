/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02058af4();
s32 func_020d90bc();
s32 func_020d94a4();

s32 func_0205a480(s32 p0) {
    s32 t0 = func_02058af4();
    s32 v1 = t0;
    if (t0 == 0) {
        if (*(u8 *)((u8 *)p0 + 0x84) == 1) {
            func_020d90bc((1 << *(s8 *)((u8 *)p0 + 0x94)), 0, 0, 0);
            func_020d94a4(0);
        }
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
