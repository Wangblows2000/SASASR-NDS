/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205966c();
s32 func_02058a58();

s32 func_0205c274(s32 p0, s32 p1) {
    func_0205966c();
    s32 t0 = *(u32 *)((u8 *)p0 + 0xcc);
    if (t0 != 0) {
        s32 t1 = func_02058a58(t0);
        if ((s32)p1 != t1) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
