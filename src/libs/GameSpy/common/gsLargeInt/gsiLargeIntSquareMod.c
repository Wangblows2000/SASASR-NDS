#include <nitro/types.h>

#pragma thumb on

void gsiLargeIntTimerEnter(s32 id);
void gsiLargeIntTimerExit(s32 id);
BOOL gsiLargeIntAdd(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax);
BOOL gsiLargeIntDiv(u32 *a, u32 alen, const u32 *m, u32 unk, void *out);

typedef struct UnkStruct_0209d17c {
    s32 len;
    u32 d[64];
} UnkStruct_0209d17c;

BOOL gsiLargeIntSquareMod(const UnkStruct_0209d17c *a, const u32 *m, void *out) {
    u32 sumLen;
    s32 i;
    s32 n = a->len;
    u64 carry = 0;
    u32 top = 0;
    s32 j;
    s32 n2;
    u32 v;
    u32 t;
    u64 p;
    BOOL ret;
    sumLen = 0;
    gsiLargeIntTimerEnter(7);
    {
    u32 sq[128] = {0};
    u32 cross[128] = {0};
    for (i = 1; i < n; i++) {
        for (j = 0; j < i; j++) {
            p = (u64)cross[i + j] + (u64)a->d[i] * (u64)a->d[j] + carry;
            cross[i + j] = (u32)p;
            carry = p >> 32;
        }
        if (carry != 0) {
            cross[i + j] = (u32)carry;
            carry >>= 32;
        }
    }
    n2 = n * 2;
    for (i = 0; i < n2; i++) {
        t = (cross[i] & 0x80000000) == 0x80000000 ? 1 : 0;
        cross[i] = top + (cross[i] << 1);
        top = t;
    }
    for (i = 0; i < n; i++) {
        p = (u64)a->d[i] * (u64)a->d[i];
        sq[i * 2] = (u32)p;
        sq[i * 2 + 1] = (u32)(p >> 32);
    }
    sumLen = n2;
    gsiLargeIntAdd(cross, n2, sq, n2, sq, &sumLen, 0x80);
    ret = gsiLargeIntDiv(sq, sumLen, m, 0, out);
    }
    gsiLargeIntTimerExit(7);
    return ret;
}

#pragma thumb reset
