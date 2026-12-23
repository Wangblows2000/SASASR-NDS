#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u32 d[64];
} UnkBn_0209d2f0;

void gsiLargeIntTimerEnter(s32 id);
void gsiLargeIntTimerExit(s32 id);
void gsiLargeIntStripLeadingZeroes(UnkBn_0209d2f0 *a);
s32 gsiLargeIntCompare(const u32 *a, u32 alen, const u32 *b, u32 blen);
BOOL gsLargeIntDiv(UnkBn_0209d2f0 *a, UnkBn_0209d2f0 *m, UnkBn_0209d2f0 *q, UnkBn_0209d2f0 *r);
BOOL gsiLargeIntSquareMod(UnkBn_0209d2f0 *a, UnkBn_0209d2f0 *m, UnkBn_0209d2f0 *out);
BOOL gsiLargeIntMultM(UnkBn_0209d2f0 *a, UnkBn_0209d2f0 *b, UnkBn_0209d2f0 *m, u32 n0, UnkBn_0209d2f0 *out);
BOOL gsiLargeIntInverseMod(UnkBn_0209d2f0 *m, u32 *out);
void memcpy(void *dst, const void *src, u32 n);

BOOL gsLargeIntPowerMod(const UnkBn_0209d2f0 *base, const UnkBn_0209d2f0 *exp, const UnkBn_0209d2f0 *mod, UnkBn_0209d2f0 *out) {
    s32 nbits;
    u32 i1;
    s32 i;
    gsiLargeIntTimerEnter(8);
    {
        UnkBn_0209d2f0 r = {0};
        UnkBn_0209d2f0 rm = {0};
        UnkBn_0209d2f0 rr = {0};
        UnkBn_0209d2f0 one = {0};
        UnkBn_0209d2f0 am = {0};
        UnkBn_0209d2f0 a;
        UnkBn_0209d2f0 e;
        UnkBn_0209d2f0 m;
        u32 n0;

        memcpy(&a, base, sizeof(a));
        memcpy(&e, exp, sizeof(e));
        memcpy(&m, mod, sizeof(m));
        gsiLargeIntStripLeadingZeroes(&a);
        gsiLargeIntStripLeadingZeroes(&e);
        gsiLargeIntStripLeadingZeroes(&m);
        if (m.len == 0) {
            out->len = 0;
            gsiLargeIntTimerExit(8);
            return FALSE;
        }
        if (m.len == 1 && m.d[0] == 1) {
            out->len = 0;
            out->d[0] = 0;
            gsiLargeIntTimerExit(8);
            return TRUE;
        }
        if (e.len == 0) {
            out->len = 1;
            out->d[0] = 1;
            gsiLargeIntTimerExit(8);
            return TRUE;
        }
        if (!(m.d[0] & 1)) {
            out->len = 0;
            out->d[0] = 0;
            gsiLargeIntTimerExit(8);
            return FALSE;
        }
        if (gsiLargeIntCompare(a.d, a.len, m.d, m.len) != -1) {
            gsLargeIntDiv(&a, &m, NULL, &a);
        }
        if (a.len == 0) {
            out->len = 0;
            out->d[0] = 0;
            gsiLargeIntTimerExit(8);
            return TRUE;
        }
        i1 = e.len - 1;
        nbits = 32;
        if (!(e.d[i1] & 0x80000000)) {
            do {
                nbits--;
            } while (!(((u32 *)&e)[i1 + 1] & (1 << (nbits - 1))));
        }
        nbits += i1 << 5;
        __builtin__clear(&r, sizeof(r));
        r.len = m.len + 1;
        if (r.len > 0x40) {
            return FALSE;
        }
        r.d[(u32)(r.len - 1)] = 1;
        gsiLargeIntInverseMod(&m, &n0);
        if (!gsLargeIntDiv(&r, &m, NULL, &rm)) {
            gsiLargeIntTimerExit(8);
            return FALSE;
        }
        if (!gsiLargeIntSquareMod(&rm, &m, &rr)) {
            gsiLargeIntTimerExit(8);
            return FALSE;
        }
        if (!gsiLargeIntMultM(&a, &rr, &m, n0, &am)) {
            gsiLargeIntTimerExit(8);
            return FALSE;
        }
        memcpy(out, &rm, sizeof(rm));
        for (i = nbits - 1; i >= 0; i--) {
            gsiLargeIntMultM(out, out, &m, n0, out);
            if ((1 << (i & 0x1f)) == (e.d[(u32)i >> 5] & (1 << (i & 0x1f)))) {
                gsiLargeIntMultM(out, &am, &m, n0, out);
            }
        }
        one.len = 1;
        one.d[0] = 1;
        gsiLargeIntMultM(out, &one, &m, n0, out);
    }
    gsiLargeIntTimerExit(8);
    return TRUE;
}

#pragma thumb reset
