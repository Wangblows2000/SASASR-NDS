#include <nitro/types.h>

#pragma thumb on

void gsiLargeIntTimerEnter(s32 id);
void gsiLargeIntTimerExit(s32 id);
void memcpy(void *dst, const void *src, u32 n);

typedef struct UnkStruct_0209cc64 {
    u32 len;
    u32 d[64];
} UnkStruct_0209cc64;

BOOL gsiLargeIntMult(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax) {
    UnkStruct_0209cc64 t = {0};
    u32 i;
    u32 j;
    u32 k;
    u64 p;
    i = 0;
    *outLen = 0;
    gsiLargeIntTimerEnter(0);
    for (; i < blen; i++) {
        if (b[i] == 0) {
            continue;
        }
        for (j = 0; j < alen; j++) {
            p = (u64)a[j] * (u64)b[i];
            k = i + j;
            if (k >= outMax) {
                gsiLargeIntTimerExit(0);
                return FALSE;
            }
            while (p != 0) {
                p += t.d[k];
                t.d[k] = (u32)p;
                k++;
                p >>= 32;
                if (k > outMax || (k == outMax && p != 0)) {
                    gsiLargeIntTimerExit(0);
                    return FALSE;
                }
            }
            if (k > t.len) {
                t.len = k;
            }
        }
    }
    while ((k = t.len) != 0 && t.d[k - 1] == 0) {
        t.len--;
    }
    *outLen = k;
    memcpy(out, t.d, k * 4);
    gsiLargeIntTimerExit(0);
    return TRUE;
}

#pragma thumb reset
