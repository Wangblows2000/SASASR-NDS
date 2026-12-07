/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d7100();
s32 func_020d83fc();
s32 func_020d8410();

s32 func_020d9748(void) {
    s32 t0 = func_020d7100();
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = func_020d83fc(t0);
    *(volatile u32 *)0x4fff200 = 0x10;
    s32 t2 = *(volatile u32 *)0x4fff200;
    func_020d8410(t1, 0x4fff200, 0x10);
    s32 v3 = 1;
    if (t2 == 0) {
        v3 = 0;
    }
    return v3;
}

#pragma thumb reset
