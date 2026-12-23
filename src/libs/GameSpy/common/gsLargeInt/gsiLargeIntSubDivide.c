#include <nitro/types.h>

#pragma thumb on

void gsiLargeIntTimerEnter(s32 id);
void gsiLargeIntTimerExit(s32 id);
u64 _ll_udiv(u64 a, u64 b);
s32 gsiLargeIntCompare(const u32 *a, u32 alen, const u32 *b, u32 blen);
BOOL gsiLargeIntSubtract(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen);
BOOL gsiLargeIntMult(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax);

typedef struct UnkStruct_0209d030 {
    u32 len;
    u32 d[64];
} UnkStruct_0209d030;

BOOL gsiLargeIntSubDivide(u32 *a, u32 alen, const u32 *b, u32 blen, u32 unused, u32 *qOut) {
    u64 num;
    UnkStruct_0209d030 prod;
    gsiLargeIntTimerEnter(6);
    if (alen > blen) {
        num = ((u64)a[(u32)(alen - 1)] << 32) | (u64)(a[(u32)(alen - 2)] & b[(u32)(blen - 1)]);
    } else {
        num = a[(u32)(alen - 1)];
    }
    num /= b[(u32)(blen - 1)];
    {
        UnkStruct_0209d030 q = {0};
        *(u64 *)q.d = num;
        if (q.d[1] != 0) {
            q.d[0] = 0xffffffff;
            q.d[1] = 0;
        }
        q.len = 1;
        if (!gsiLargeIntMult(b, blen, q.d, q.len, prod.d, &prod.len, 0x40)) {
            gsiLargeIntTimerExit(6);
            return FALSE;
        }
        while (gsiLargeIntCompare(prod.d, prod.len, a, alen) == 1) {
            q.d[0] >>= 1;
            if (!gsiLargeIntMult(b, blen, q.d, q.len, prod.d, &prod.len, 0x40)) {
                gsiLargeIntTimerExit(6);
                return FALSE;
            }
        }
        gsiLargeIntSubtract(prod.d, prod.len, a, alen, a, &alen);
        *qOut = q.d[0];
    }
    gsiLargeIntTimerExit(6);
    return TRUE;
}

#pragma thumb reset
