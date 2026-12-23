/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_DequeueItem(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x10);
    s32 t1 = *(u32 *)((u8 *)p1 + 0x14);
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x8c) = t1;
    } else {
        *(u32 *)((u8 *)t0 + 0x14) = t1;
    }
    if (t1 == 0) {
        *(u32 *)((u8 *)p0 + 0x88) = t0;
        return;
    }
    *(u32 *)((u8 *)t1 + 0x10) = t0;
}

#pragma thumb reset
