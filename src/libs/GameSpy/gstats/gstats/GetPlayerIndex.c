/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_gstats[];
s32 ArrayNth();

s32 GetPlayerIndex(s32 p0, s32 p1) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)((u8 *)sState_gstats + 0xc);
    }
    if (v0 == 0) {
        return (s32)p1;
    }
    s32 t1 = ArrayNth(*(u32 *)((u8 *)v0 + 0x1c));
    return *(u32 *)t1;
}

#pragma thumb reset
