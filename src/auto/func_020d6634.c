/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d8428();
s32 func_020d83fc();
s32 func_020d843c();
s32 func_020d8410();

s32 func_020d6634(s32 p0, u8 *p1, s32 p2, s32 p3) {
    s32 t0 = *(u16 *)((u8 *)p1 + 0x4);
    if ((s32)p0 != t0) {
        return -2;
    }
    s32 v1 = (s32)p0;
    if ((s32)p3 != 0) {
        s32 t2 = func_020d8428(v1, t0);
        v1 = t2;
    } else {
        s32 t3 = func_020d83fc();
        v1 = t3;
    }
    *(u16 *)((u8 *)p1 + 0x4) = 0;
    if ((s32)p2 != 0) {
        ((s32 (*)())(s32)p2)(0);
    }
    *(u32 *)p1 = 0;
    if ((s32)p3 != 0) {
        func_020d843c(v1);
    } else {
        func_020d8410(v1);
    }
    return 0;
}

#pragma thumb reset
