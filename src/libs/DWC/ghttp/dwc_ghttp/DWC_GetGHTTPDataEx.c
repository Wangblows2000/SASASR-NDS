#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetGHTTPDataEx(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

s32 DWC_GetGHTTPDataEx(s32 a, s32 b, s32 c, s32 e, s32 f, s32 g) {
    return DWCi_GetGHTTPDataEx(a, b, c, 0, e, f, g);
}

#pragma thumb reset
