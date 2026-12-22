#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u32 d[64];
} UnkBn_0209d604;

BOOL func_0209cc64(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax);
BOOL func_0209cb9c(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen);
s32 func_0209ca08(const u32 *a, u32 alen, const u32 *b, u32 blen);
void func_020e1294(void *dst, const void *src, u32 n);
void func_020e12e0(void *dst, s32 c, u32 n);

BOOL func_0209d604(const UnkBn_0209d604 *a, const UnkBn_0209d604 *b, const UnkBn_0209d604 *m, u32 n0, UnkBn_0209d604 *out) {
    u32 t[0x80];
    u32 tlen;
    u32 *end;
    const u32 *mend;
    u32 *p;
    u32 mlen;
    u32 *q;
    const u32 *mp;
    u32 *end2;

    tlen = 0;
    mlen = m->len;
    __builtin__clear(t, sizeof(t));
    if (!func_0209cc64(a->d, a->len, b->d, b->len, t, &tlen, 0x80)) {
        return FALSE;
    }
    end = &t[m->len - 1];
    mend = &m->d[m->len - 1];
    if (tlen < m->len * 2) {
        func_020e12e0(&t[tlen], 0, (m->len * 2 - tlen) * 4);
        tlen = m->len * 2;
    }
    for (p = t; p <= end; p++) {
        u64 s = 0; /* the carry is kept as the high word of the running sum */
        u32 u = (u32)((u64)n0 * *p);

        q = p;
        mp = m->d;
        if (mp <= mend) {
            for (; mp <= mend; mp++) {
                s = (u64)*q + (u64)u * *mp + (u32)(s >> 32);
                *q++ = (u32)s;
            }
        }
        end2 = &t[tlen - 1];
        while ((u64)(u32)(s >> 32) != 0 && q <= end2) {
            s = *q + (s >> 32);
            *q++ = (u32)s;
        }
        if ((u64)(u32)(s >> 32) != 0) {
            *q = (u32)(s >> 32);
            tlen++;
        }
    }
    if (func_0209ca08(&t[mlen], tlen - mlen, m->d, m->len) != -1) {
        if (!func_0209cb9c(m->d, m->len, &t[mlen], tlen - mlen, out->d, &out->len)) {
            __builtin__clear(t, sizeof(t));
            func_020e12e0(out, 0, sizeof(*out));
            return FALSE;
        }
    } else {
        func_020e12e0(out, 0, sizeof(*out));
        out->len = m->len;
        func_020e1294(out->d, &t[mlen], (tlen - mlen) * 4);
        __builtin__clear(t, sizeof(t));
    }
    return TRUE;
}

#pragma thumb reset
