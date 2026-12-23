/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Exception_CurrentAction(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    s32 v1 = t0;
    if (t0 != 0) {
        v1 = (0x1f & *(u8 *)v1);
    } else {
        v1 = 0;
    }
    return ((u32)(v1 << 0x18) >> 0x18);
}

#pragma thumb reset
