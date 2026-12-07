/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209af80();
s32 func_0209af3c();

s32 func_0209b1f4(u8 *p0, s32 p1) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ((s32 (*)())*(u32 *)((u8 *)p0 + 0xc))(p1, *(u32 *)((u8 *)p0 + 0x4));
    s32 t1 = func_0209af80(*(u32 *)((u8 *)*(u32 *)p0 + (t0 << 2)), p1, *(u32 *)((u8 *)p0 + 0x10), 0, 0);
    if (t1 == -1) {
        return 0;
    }
    func_0209af3c(*(u32 *)((u8 *)*(u32 *)p0 + (t0 << 2)), t1);
    return 1;
}

#pragma thumb reset
