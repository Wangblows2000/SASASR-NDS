/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d7814(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x4) = p0;
    *(u32 *)p1 = 0;
    if ((s32)p0 != 0) {
        *(u32 *)p0 = (u32)p1;
    }
    return (s32)p1;
}

#pragma thumb reset
