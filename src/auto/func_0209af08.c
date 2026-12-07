/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae60();
s32 func_020e12ac();

void func_0209af08(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = (*(u32 *)p0 - 0x1);
    if ((s32)p1 < t1) {
        s32 t2 = func_0209ae60(p0, p1, t0);
        s32 t3 = func_0209ae60(p0, ((u8 *)p1 + 0x1));
        func_020e12ac(t2, t3, (*(u32 *)((u8 *)p0 + 0x8) * (t1 - (s32)p1)), *(u32 *)((u8 *)p0 + 0x8));
    }
    *(u32 *)p0 = (*(u32 *)p0 - 0x1);
}

#pragma thumb reset
