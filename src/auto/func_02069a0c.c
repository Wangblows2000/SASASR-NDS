/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038350();

s32 func_02069a0c(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        func_02038350(t0);
        *(u32 *)((u8 *)p0 + 0x8) = 0;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0xc);
    if (t1 != 0) {
        func_02038350(t1);
        *(u32 *)((u8 *)p0 + 0xc) = 0;
    }
    return (s32)p0;
}

#pragma thumb reset
