/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c7544();
s32 func_020c7804();
s32 func_020c93b8();
s32 func_020c80d8();

s32 func_020c7ff0(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_020c7544(p1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020c7804(*(u32 *)t0);
    if (t1 == 0) {
        return 0;
    }
    s32 t2 = func_020c93b8(t1, p2);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = func_020c80d8(p0, *(u8 *)((u8 *)t2 + 0x9), *(u16 *)((u8 *)t2 + 0x4), *(u8 *)((u8 *)t2 + 0x8), t2, t1, p1, p2);
    return t3;
}

#pragma thumb reset
