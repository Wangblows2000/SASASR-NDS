/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 BlockHeap_Contains(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
    if ((u32)(s32)p1 >= (u32)t0) {
        if ((u32)(s32)p1 < (u32)(t0 + *(u32 *)((u8 *)p0 + 0x18))) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
