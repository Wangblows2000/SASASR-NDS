#include <nitro/types.h>
#include "libs/GameSpy/common/gsLargeInt.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/math/w_pow.h"

#pragma thumb on

void gsiLargeIntTimerEnter(s32 p0) {
    if (*(u32 *)((u8 *)data_02120f48 + ((s32)p0 << 4)) == 0) {
        s32 t0 = (*(u32 *)((u8 *)data_02120f44 + ((s32)p0 << 4)) + 0x1);
        *(u32 *)((u8 *)data_02120f44 + ((s32)p0 << 4)) = t0;
        s32 t1 = ((s32 (*)())current_time_hires)(t0, data_02120f44);
        *(u32 *)((u8 *)sTimers_gsLargeInt + ((s32)p0 << 4)) = t1;
        *(u32 *)((u8 *)data_02120f48 + ((s32)p0 << 4)) = 1;
    }
}

void gsiLargeIntTimerExit(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02120f48 + ((s32)p0 << 4));
    if (t0 == 1) {
        s32 t1 = ((s32 (*)())current_time_hires)(t0);
        *(u32 *)((u8 *)data_02120f40 + ((s32)p0 << 4)) = (*(u32 *)((u8 *)data_02120f40 + ((s32)p0 << 4)) + (t1 - *(u32 *)((u8 *)sTimers_gsLargeInt + ((s32)p0 << 4))));
        *(u32 *)((u8 *)data_02120f48 + ((s32)p0 << 4)) = 0;
    }
}

s32 gsiLargeIntCompare(const u32 *a, u32 an, const u32 *b, u32 bn) {
    while (a[an - 1] == 0 && an != 0) {
        an--;
    }
    while (b[bn - 1] == 0 && bn != 0) {
        bn--;
    }
    if (an < bn) {
        return -1;
    }
    if (an > bn) {
        return 1;
    }
    while (an != 0) {
        if (a[an - 1] < b[an - 1]) {
            return -1;
        }
        if (a[an - 1] > b[an - 1]) {
            return 1;
        }
        an--;
    }
    return 0;
}

BOOL gsiLargeIntStripLeadingZeroes(gsLargeInt_t *a) {
    while (a->mLength != 0 && ((u32 *)a)[a->mLength] == 0) {
        a->mLength--;
    }
    return TRUE;
}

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

BOOL gsiLargeIntMult(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax) {
    gsLargeInt_t t = {0};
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
                p += t.mData[k];
                t.mData[k] = (u32)p;
                k++;
                p >>= 32;
                if (k > outMax || (k == outMax && p != 0)) {
                    gsiLargeIntTimerExit(0);
                    return FALSE;
                }
            }
            if (k > t.mLength) {
                t.mLength = k;
            }
        }
    }
    while ((k = t.mLength) != 0 && t.mData[k - 1] == 0) {
        t.mLength--;
    }
    *outLen = k;
    memcpy(out, t.mData, k * 4);
    gsiLargeIntTimerExit(0);
    return TRUE;
}

BOOL gsLargeIntDiv(const gsLargeInt_t *a, const gsLargeInt_t *m, gsLargeInt_t *q, gsLargeInt_t *r) {
    return gsiLargeIntDiv(a->mData, a->mLength, m, q, r);
}

BOOL gsiLargeIntDiv(const u32 *a, u32 alen, const gsLargeInt_t *m, gsLargeInt_t *q, gsLargeInt_t *r) {
    gsLargeInt_t quo;
    u32 buf[0x80];
    u32 t;
    const u32 *md;
    s32 done;
    u32 shift;
    u32 sz;
    s32 bit;
    u32 mlen;
    s32 off;
    s32 len;
    s32 cmp;
    u32 top;
    u32 i1;

    md = m->mData;
    done = 0;
    bit = 0x1f;
    mlen = m->mLength;
    gsiLargeIntTimerEnter(5);
    __builtin__clear(buf, sizeof(buf));
    if (alen > 0x40 && q != NULL) {
        return FALSE;
    }
    while (alen != 0 && a[alen - 1] == 0) {
        alen--;
    }
    while (mlen != 0 && md[mlen - 1] == 0) {
        mlen--;
    }
    sz = alen * 4;
    memcpy(buf, a, sz);
    __builtin__clear(&quo, sizeof(quo));
    if (alen == 0 || mlen == 0) {
        if (q != NULL) {
            q->mData[0] = 0;
            q->mLength = 0;
        }
        if (r != NULL) {
            r->mData[0] = 0;
            r->mLength = 0;
        }
        gsiLargeIntTimerExit(5);
        if (mlen == 0) {
            return FALSE;
        }
        return TRUE;
    }
    if (gsiLargeIntCompare(buf, alen, md, mlen) == -1) {
        if (q != NULL) {
            q->mLength = 0;
            q->mData[0] = 0;
        }
        r->mLength = alen;
        memcpy(r->mData, buf, sz);
        gsiLargeIntTimerExit(5);
        return TRUE;
    }
    i1 = mlen - 1;
    top = md[i1];
    while (!((1 << bit) & top) && bit >= 0) {
        bit--;
    }
    if (bit == -1) {
        gsiLargeIntTimerExit(5);
        return FALSE;
    }
    shift = bit + (i1 << 5);
    off = alen - mlen;
    len = mlen;
    do {
        cmp = gsiLargeIntCompare(buf + (u32)off, len, md, mlen);
        if (cmp == -1) {
            if (off > 0) {
                off--;
                len++;
            } else {
                done = 1;
            }
        } else if (cmp == 0) {
            ((void (*)(void *, s32, u32))memset)(buf + off, 0, len * 4);
            quo.mData[off]++;
            if (quo.mLength < (u32)(off + len)) {
                quo.mLength = off + len;
            }
            off -= len;
            len = 1;
            if (off < 0) {
                done = 1;
            }
        } else {
            t = 0;
            if (!gsiLargeIntSubDivide(buf + (u32)off, len, md, mlen, shift, &t)) {
                gsiLargeIntTimerExit(5);
                return FALSE;
            }
            quo.mData[off] = (s32)t + (s32)quo.mData[off];
            if (quo.mLength < (u32)(off + len)) {
                quo.mLength = off + len;
            }
            while ((buf + (u32)off)[len - 1] == 0 && len > 1) {
                len--;
            }
            while ((buf + len)[off - 1] == 0 && off > 1) {
                off--;
            }
        }
    } while (!done);
    if (off >= 0) {
        memcpy(r->mData, buf + off, len * 4);
        r->mLength = len;
    } else {
        r->mData[0] = 0;
        r->mLength = 0;
    }
    if (q != NULL) {
        memcpy(q->mData, quo.mData, quo.mLength * 4);
        q->mLength = quo.mLength;
    }
    gsiLargeIntTimerExit(5);
    return TRUE;
}

BOOL gsiLargeIntSubDivide(u32 *a, u32 alen, const u32 *b, u32 blen, u32 unused, u32 *qOut) {
    u64 num;
    gsLargeInt_t prod;
    gsiLargeIntTimerEnter(6);
    if (alen > blen) {
        num = ((u64)a[(u32)(alen - 1)] << 32) | (u64)(a[(u32)(alen - 2)] & b[(u32)(blen - 1)]);
    } else {
        num = a[(u32)(alen - 1)];
    }
    num /= b[(u32)(blen - 1)];
    {
        gsLargeInt_t q = {0};
        *(u64 *)q.mData = num;
        if (q.mData[1] != 0) {
            q.mData[0] = 0xffffffff;
            q.mData[1] = 0;
        }
        q.mLength = 1;
        if (!gsiLargeIntMult(b, blen, q.mData, q.mLength, prod.mData, &prod.mLength, 0x40)) {
            gsiLargeIntTimerExit(6);
            return FALSE;
        }
        while (gsiLargeIntCompare(prod.mData, prod.mLength, a, alen) == 1) {
            q.mData[0] >>= 1;
            if (!gsiLargeIntMult(b, blen, q.mData, q.mLength, prod.mData, &prod.mLength, 0x40)) {
                gsiLargeIntTimerExit(6);
                return FALSE;
            }
        }
        gsiLargeIntSubtract(prod.mData, prod.mLength, a, alen, a, &alen);
        *qOut = q.mData[0];
    }
    gsiLargeIntTimerExit(6);
    return TRUE;
}

BOOL gsiLargeIntSquareMod(const gsLargeInt_t *a, const u32 *m, void *out) {
    u32 sumLen;
    s32 i;
    s32 n = a->mLength;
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
            p = (u64)cross[i + j] + (u64)a->mData[i] * (u64)a->mData[j] + carry;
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
        p = (u64)a->mData[i] * (u64)a->mData[i];
        sq[i * 2] = (u32)p;
        sq[i * 2 + 1] = (u32)(p >> 32);
    }
    sumLen = n2;
    gsiLargeIntAdd(cross, n2, sq, n2, sq, &sumLen, 0x80);
    ret = gsiLargeIntDiv(sq, sumLen, (const gsLargeInt_t *)m, 0, out);
    }
    gsiLargeIntTimerExit(7);
    return ret;
}

BOOL gsLargeIntPowerMod(const gsLargeInt_t *base, const gsLargeInt_t *exp, const gsLargeInt_t *mod, gsLargeInt_t *out) {
    s32 nbits;
    u32 i1;
    s32 i;
    gsiLargeIntTimerEnter(8);
    {
        gsLargeInt_t r = {0};
        gsLargeInt_t rm = {0};
        gsLargeInt_t rr = {0};
        gsLargeInt_t one = {0};
        gsLargeInt_t am = {0};
        gsLargeInt_t a;
        gsLargeInt_t e;
        gsLargeInt_t m;
        u32 n0;

        memcpy(&a, base, sizeof(a));
        memcpy(&e, exp, sizeof(e));
        memcpy(&m, mod, sizeof(m));
        gsiLargeIntStripLeadingZeroes(&a);
        gsiLargeIntStripLeadingZeroes(&e);
        gsiLargeIntStripLeadingZeroes(&m);
        if (m.mLength == 0) {
            out->mLength = 0;
            gsiLargeIntTimerExit(8);
            return FALSE;
        }
        if (m.mLength == 1 && m.mData[0] == 1) {
            out->mLength = 0;
            out->mData[0] = 0;
            gsiLargeIntTimerExit(8);
            return TRUE;
        }
        if (e.mLength == 0) {
            out->mLength = 1;
            out->mData[0] = 1;
            gsiLargeIntTimerExit(8);
            return TRUE;
        }
        if (!(m.mData[0] & 1)) {
            out->mLength = 0;
            out->mData[0] = 0;
            gsiLargeIntTimerExit(8);
            return FALSE;
        }
        if (gsiLargeIntCompare(a.mData, a.mLength, m.mData, m.mLength) != -1) {
            gsLargeIntDiv(&a, &m, NULL, &a);
        }
        if (a.mLength == 0) {
            out->mLength = 0;
            out->mData[0] = 0;
            gsiLargeIntTimerExit(8);
            return TRUE;
        }
        i1 = e.mLength - 1;
        nbits = 32;
        if (!(e.mData[i1] & 0x80000000)) {
            do {
                nbits--;
            } while (!(((u32 *)&e)[i1 + 1] & (1 << (nbits - 1))));
        }
        nbits += i1 << 5;
        __builtin__clear(&r, sizeof(r));
        r.mLength = m.mLength + 1;
        if (r.mLength > 0x40) {
            return FALSE;
        }
        r.mData[(u32)(r.mLength - 1)] = 1;
        gsiLargeIntInverseMod(&m, &n0);
        if (!gsLargeIntDiv(&r, &m, NULL, &rm)) {
            gsiLargeIntTimerExit(8);
            return FALSE;
        }
        if (!gsiLargeIntSquareMod(&rm, (const u32 *)&m, &rr)) {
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
            if ((1 << (i & 0x1f)) == (e.mData[(u32)i >> 5] & (1 << (i & 0x1f)))) {
                gsiLargeIntMultM(out, &am, &m, n0, out);
            }
        }
        one.mLength = 1;
        one.mData[0] = 1;
        gsiLargeIntMultM(out, &one, &m, n0, out);
    }
    gsiLargeIntTimerExit(8);
    return TRUE;
}

BOOL gsiLargeIntMultM(const gsLargeInt_t *a, const gsLargeInt_t *b, const gsLargeInt_t *m, u32 n0, gsLargeInt_t *out) {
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
    mlen = m->mLength;
    __builtin__clear(t, sizeof(t));
    if (!gsiLargeIntMult(a->mData, a->mLength, b->mData, b->mLength, t, &tlen, 0x80)) {
        return FALSE;
    }
    end = &t[m->mLength - 1];
    mend = &m->mData[m->mLength - 1];
    if (tlen < m->mLength * 2) {
        ((void (*)(void *, s32, u32))memset)(&t[tlen], 0, (m->mLength * 2 - tlen) * 4);
        tlen = m->mLength * 2;
    }
    for (p = t; p <= end; p++) {
        u64 s = 0; /* the carry is kept as the high word of the running sum */
        u32 u = (u32)((u64)n0 * *p);

        q = p;
        mp = m->mData;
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
    if (gsiLargeIntCompare(&t[mlen], tlen - mlen, m->mData, m->mLength) != -1) {
        if (!gsiLargeIntSubtract(m->mData, m->mLength, &t[mlen], tlen - mlen, out->mData, &out->mLength)) {
            __builtin__clear(t, sizeof(t));
            ((void (*)(void *, s32, u32))memset)(out, 0, sizeof(*out));
            return FALSE;
        }
    } else {
        ((void (*)(void *, s32, u32))memset)(out, 0, sizeof(*out));
        out->mLength = m->mLength;
        memcpy(out->mData, &t[mlen], (tlen - mlen) * 4);
        __builtin__clear(t, sizeof(t));
    }
    return TRUE;
}

BOOL gsiLargeIntInverseMod(gsLargeInt_t *m, u32 *out) {
    u32 i;
    u32 n0;
    u64 pow;
    u64 y;
    u64 t;
    n0 = m->mData[0];
    pow = 2;
    y = 1;
    for (i = 2; i <= 32; i++) {
        t = (u64)n0 * y;
        if ((t & ((pow << 1) - 1)) > pow) {
            y += pow;
        }
        pow <<= 1;
    }
    *out = pow - y;
    return TRUE;
}

BOOL gsLargeIntReverseBytes(gsLargeInt_t *b) {
    char *s = (char *)b->mData;
    char *e = s + b->mLength * 4 - 1;
    char t;
    if (b->mLength == 0) {
        return TRUE;
    }
    while (s < e) {
        t = s[0];
        s[0] = e[0];
        e[0] = t;
        s++;
        e--;
    }
    return TRUE;
}

void gsLargeIntSetFromMemoryStream(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    memcpy((void *)((s32)((u8 *)p0 + 0x4) + ((4 - ((s32)p2 & 3)) & 3)), (const void *)p1, p2);
    *(u32 *)p0 = ((u32)(s32)((u8 *)p2 + 0x3) >> 2);
    gsLargeIntReverseBytes((gsLargeInt_t *)p0);
}

BOOL gsLargeIntWriteToMemoryStream(const gsLargeInt_t *b, u8 *out) {
    gsLargeInt_t tmp;
    memcpy(&tmp, b, sizeof(tmp));
    gsLargeIntReverseBytes(&tmp);
    memcpy(out, tmp.mData, tmp.mLength * 4);
    return TRUE;
}

#pragma thumb reset

