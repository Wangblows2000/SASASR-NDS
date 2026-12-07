/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209af80();
s32 func_0209ae60();

s32 func_0209b238(u8 *p0, s32 p1) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ((s32 (*)())*(u32 *)((u8 *)p0 + 0xc))(p1, *(u32 *)((u8 *)p0 + 0x4));
    s32 t1 = func_0209af80(*(u32 *)((u8 *)*(u32 *)p0 + (t0 << 2)), p1, *(u32 *)((u8 *)p0 + 0x10), 0, 0);
    s32 v2 = 0;
    if (t1 != -1) {
        s32 t3 = func_0209ae60(*(u32 *)((u8 *)*(u32 *)p0 + (t0 << 2)), t1);
        v2 = t3;
    }
    return v2;
}

#pragma thumb reset
