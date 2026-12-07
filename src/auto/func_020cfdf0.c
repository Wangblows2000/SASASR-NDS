/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129524[];
s32 func_020cf68c();

s32 func_020cfdf0(u8 *p0) {
    s32 t0 = *(u16 *)p0;
    *(u16 *)p0 = 0;
    s32 t1 = (*(u16 *)data_02129524 | t0);
    *(u16 *)data_02129524 = t1;
    func_020cf68c(t0, t1);
    return t0;
}

#pragma thumb reset
