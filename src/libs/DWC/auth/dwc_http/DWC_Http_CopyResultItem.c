/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_Http_GetResultItem();
s32 strlen();
s32 strcpy();

s32 DWC_Http_CopyResultItem(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = DWC_Http_GetResultItem();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = strlen(t0);
    if (t1 >= (s32)p3) {
        return 0;
    }
    strcpy(p2, t0);
    return 1;
}

#pragma thumb reset
