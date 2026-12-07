/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e7f5c();

s32 func_020c9408(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
    if (t1 >= t0) {
        return *(u32 *)((u8 *)p0 + 0x4);
    }
    s32 t2 = *(u32 *)p0;
    s32 t3 = func_020e7f5c((t1 * (*(u32 *)((u8 *)p0 + 0x4) - *(u32 *)p0)), t0, t1);
    return (t2 + t3);
}

#pragma thumb reset
