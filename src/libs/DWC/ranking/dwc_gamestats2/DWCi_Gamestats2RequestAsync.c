#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Gamestats2StartRequest(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

s32 DWCi_Gamestats2RequestAsync(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return DWCi_Gamestats2StartRequest(a, b, c, d, e, 0);
}

#pragma thumb reset
