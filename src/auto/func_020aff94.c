/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209be34();
s32 func_020b8b48();

s32 func_020aff94(s32 p0) {
    s32 t0 = func_0209be34();
    s32 v1 = t0;
    if (t0 == -1) {
        s32 t2 = func_020b8b48(p0, -1);
        if (t2 == 0) {
            return 0;
        }
        v1 = *(u32 *)*(u32 *)*(u32 *)((u8 *)t2 + 0xc);
    }
    return v1;
}

#pragma thumb reset
