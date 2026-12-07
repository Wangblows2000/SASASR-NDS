/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d7824(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x4);
    if (t0 != 0) {
        *(u32 *)t0 = *(u32 *)p1;
    }
    s32 t1 = *(u32 *)p1;
    if (t1 == 0) {
        return *(u32 *)((u8 *)p1 + 0x4);
    }
    *(u32 *)((u8 *)t1 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    return (s32)p0;
}

#pragma thumb reset
