/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gpiCheckForBuddy(s32 p0, u8 *p1, u8 *p2) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x8);
    if (t0 != 0) {
        if (*(u32 *)p2 == *(u32 *)t0) {
            *(u32 *)((u8 *)p2 + 0x4) = (u32)p1;
            return 0;
        }
    }
    s32 t1 = *(u32 *)((u8 *)p1 + 0xc);
    if (t1 != 0) {
        if (*(u32 *)p2 == *(u32 *)t1) {
            *(u32 *)((u8 *)p2 + 0x4) = (u32)p1;
            return 0;
        }
    }
    return 1;
}

#pragma thumb reset
