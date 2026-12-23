/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_Http_GetResultItem();
s32 strlen();
s32 DWC_Base64Decode();

s32 DWC_Http_GetBase64ResultItem(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = DWC_Http_GetResultItem();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = strlen(t0);
    s32 t2 = DWC_Base64Decode(t0, t1, p2, p3);
    if (t2 != -1) {
        if ((u32)t2 < (u32)(s32)p3) {
            *(u8 *)((u8 *)p2 + t2) = 0;
        }
    }
    return t2;
}

#pragma thumb reset
