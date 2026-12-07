/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020c74dc();
s32 func_020c7804();
s32 func_020c7824();
s32 func_020d8410();

void func_020c7d98(s32 p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        s32 t0 = func_020d83fc();
        s32 t1 = func_020c74dc(p1);
        s32 t2 = func_020c7804(p2);
        if ((s32)p0 == t2) {
            func_020c7824(p2, 0);
        }
        func_020c74dc(t1);
        func_020d8410(t0);
    }
}

#pragma thumb reset
