/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_gstats[];
s32 BucketNew();

s32 ServerOpString(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)((u8 *)sState_gstats + 0xc);
    }
    if (v0 == 0) {
        return (s32)p3;
    }
    s32 t1 = ((s32 (*)())(s32)p2)(*(u32 *)((u8 *)v0 + 0xc), p1, p3);
    s32 v2 = t1;
    if (t1 == 0) {
        s32 t3 = BucketNew(*(u32 *)((u8 *)v0 + 0xc), p1, 2, p3);
        v2 = t3;
    }
    return v2;
}

#pragma thumb reset
