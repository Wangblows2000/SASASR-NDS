/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_EnqueueTail(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8c);
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x88) = p1;
    } else {
        *(u32 *)((u8 *)t0 + 0x10) = p1;
    }
    *(u32 *)((u8 *)p1 + 0x14) = t0;
    *(u32 *)((u8 *)p1 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x8c) = (u32)p1;
}

#pragma thumb reset
