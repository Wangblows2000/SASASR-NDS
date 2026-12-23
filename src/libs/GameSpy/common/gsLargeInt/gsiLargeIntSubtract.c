#include <nitro/types.h>

#pragma thumb on

void gsiLargeIntTimerEnter(s32 id);
void gsiLargeIntTimerExit(s32 id);

BOOL gsiLargeIntSubtract(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen) {
    u64 borrow = 0;
    u32 minLen = alen < blen ? alen : blen;
    u32 i = 0;
    u64 d;
    gsiLargeIntTimerEnter(4);
    for (; i < minLen; i++) {
        d = (u64)b[i] - (u64)a[i] - borrow;
        out[i] = (u32)d;
        borrow = d >> 63;
    }
    for (; i < blen; i++) {
        d = b[i] - borrow;
        out[i] = (u32)d;
        borrow = d >> 63;
    }
    if (borrow != 0) {
        gsiLargeIntTimerExit(4);
        return FALSE;
    }
    for (; i < alen; i++) {
        if (a[i] != 0) {
            gsiLargeIntTimerExit(4);
            return FALSE;
        }
    }
    *outLen = blen;
    gsiLargeIntTimerExit(4);
    return TRUE;
}

#pragma thumb reset
