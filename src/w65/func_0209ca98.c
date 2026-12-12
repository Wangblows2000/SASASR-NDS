#include <nitro/types.h>

#pragma thumb on

void func_0209c9a8(s32 id);
void func_0209c9d8(s32 id);
void func_020e1294(void *dst, const void *src, u32 n);

BOOL func_0209ca98(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax) {
    u32 i = 0;
    u64 carry = 0;
    u64 sum;
    const u32 *longer;
    u32 minLen;
    func_0209c9a8(3);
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
            func_020e1294(&out[i], &longer[i], (blen - i) * 4);
        }
        i = blen;
    }
    *outLen = i;
    func_0209c9d8(3);
    if (carry != 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
