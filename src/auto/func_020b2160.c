/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b2160(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x24);
        *(u32 *)p0 = t1;
        if (t1 == 0) {
            *(u32 *)((u8 *)p0 + 0x4) = 0;
        }
        *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) - 0x1);
    }
    return t0;
}

#pragma thumb reset
