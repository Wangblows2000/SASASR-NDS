/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DoFind();
s32 DoSet();

s32 BucketSet(s32 p0, s32 p1, s32 p2) {
    s32 t0 = DoFind();
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x8) = 0;
    s32 t1 = DoSet(t0, p2);
    return t1;
}

#pragma thumb reset
