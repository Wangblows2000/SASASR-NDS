#include <nitro/types.h>

#pragma thumb on

BOOL gti2VerifyChallenge(const u8 *p) {
    s32 acc = 0;
    s32 i;
    u8 b0 = p[0];
    for (i = 1; i < 0x20; i++) {
        s32 lt = p[i - 1] < b0 ? 1 : 0;
        s32 big = b0 < 0x4f ? 1 : 0;
        acc = (b0 & 1) ^ (acc ^ ((i ^ p[i - 1]) & 1)) ^ big;
        acc ^= lt;
        if ((acc != 0 && (p[i] & 1) == 0) || (acc == 0 && (p[i] & 1) == 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
