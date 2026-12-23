#include <nitro/types.h>

#pragma thumb on

void gsiLargeIntTimerEnter(s32 id);
void gsiLargeIntTimerExit(s32 id);
void memcpy(void *dst, const void *src, u32 n);

BOOL gsiLargeIntAdd(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax) {
    u32 i = 0;
    u64 carry = 0;
    u64 sum;
    const u32 *longer;
    u32 minLen;
    gsiLargeIntTimerEnter(3);
    if (outMax < alen || outMax < blen) {
        return FALSE;
    }
    if (alen < blen) {
        minLen = alen;
        longer = b;
    } else {
        minLen = blen;
        blen = alen;
        longer = a;
    }
    for (; i < minLen; i++) {
        sum = (u64)a[i] + (u64)b[i] + carry;
        out[i] = (u32)sum;
        carry = sum >> 32;
    }
    for (; carry != 0 && i < blen; i++) {
        sum = carry + longer[i];
        out[i] = (u32)sum;
        carry = sum >> 32;
    }
    if (carry != 0) {
        if (outMax <= i) {
            return FALSE;
        }
        out[i] = (u32)carry;
        i++;
        carry = 0;
    }
    if (i < blen) {
        if (&out[i] != &longer[i]) {
            memcpy(&out[i], &longer[i], (blen - i) * 4);
        }
        i = blen;
    }
    *outLen = i;
    gsiLargeIntTimerExit(3);
    if (carry != 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
