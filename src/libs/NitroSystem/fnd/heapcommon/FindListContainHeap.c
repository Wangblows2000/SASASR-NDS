/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRootList[];
s32 FindContainHeap();

s32 FindListContainHeap(s32 p0) {
    s32 t0 = FindContainHeap(sRootList, p0);
    s32 v1 = (s32)sRootList;
    if (t0 != 0) {
        v1 = (t0 + 0xc);
    }
    return v1;
}

#pragma thumb reset
