/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b8bc8();
s32 func_0209bcf0();

void func_0209be18(s32 p0, u8 *p1, u8 *p2) {
    s32 t0 = *(u32 *)p2;
    *(u8 *)p1 = t0;
    s32 t1 = func_020b8bc8(p0, p1, t0);
    *(u32 *)p2 = *(u8 *)p1;
    func_0209bcf0(t1, -1);
}

#pragma thumb reset
