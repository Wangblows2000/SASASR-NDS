/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02111734[];
s32 func_020e378c();

void func_020af2dc(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (t0 == 0) {
        *(u32 *)p0 = (u32)data_02111734;
        *(u32 *)p1 = 0;
        return;
    }
    s32 t1 = *(u32 *)p1;
    if (t1 == -1) {
        s32 t2 = func_020e378c(t0, t1, t0);
        *(u32 *)p1 = (t2 + 0x1);
    }
}

#pragma thumb reset
