/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_wds[];
s32 WM_End();

s32 WDS_End(s32 p0) {
    if ((s32)p0 == 0) {
        return -1;
    }
    s32 t0 = *(u32 *)sWork_wds;
    *(u32 *)((u8 *)t0 + 0x1a90) = 3;
    *(u32 *)sWork_wds = 0;
    s32 t1 = WM_End(p0, 0x1a90, sWork_wds, t0);
    s32 v2 = t1;
    if (t1 == 2) {
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
