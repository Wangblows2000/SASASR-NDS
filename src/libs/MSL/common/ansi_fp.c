#include <nitro/types.h>
#include "libs/MSL/common/ansi_fp.h"
#include "libs/MSL/arm/msl_math.h"
#include "libs/MSL/common/math_api.h"
#include "libs/MSL/math/s_copysign.h"
#include "libs/MSL/math/s_frexp.h"
#include "libs/MSL/math/s_ldexp.h"
#include "libs/MSL/math/w_pow.h"
#include "libs/Runtime/fp/d_dtoull.h"

#pragma thumb on

int __must_round(UnkDec_020e4a30 *d, int pos) {
    u8 *p = d->sig + pos;
    u8 *q;
    u8 *end;

    if (*p > 5) {
        return 1;
    }
    if (*p < 5) {
        return -1;
    }
    end = d->sig + d->len;
    q = p + 1;
    for (; q < end; q++) {
        if (*q) {
            return 1;
        }
    }
    return (d->sig[pos - 1] & 1) ? 1 : -1;
}

void __dorounddecup(decimal *d, int pos) {
    u8 *base = ((u8 *)&d->sig.text);
    u8 *p = base + pos - 1;

next:
    if (*p < 9) {
        (*p)++;
        return;
    }
    if (p == base) {
        *p = 1;
        d->exp++;
        return;
    }
    *p-- = 0;
    goto next;
}

void __rounddec(u8 *p0, s32 p1) {
    if ((s32)p1 > 0) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x4);
        if ((s32)p1 < t0) {
            s32 t1 = ((s32 (*)())__must_round)(p0, p1, t0);
            *(u8 *)((u8 *)p0 + 0x4) = p1;
            if (t1 >= 0) {
                __dorounddecup((decimal *)p0, p1);
            }
        }
    }
}

void __ull2dec(decimal *d, u64 v) {
    u8 *a;
    u8 *b;
    u8 t;

    d->sign = 0;
    d->sig.length = 0;
    while (v != 0) {
        ((u8 *)&d->sig.text)[d->sig.length++] = (u8)(v % 10);
        v /= 10;
    }
    a = ((u8 *)&d->sig.text);
    b = a + d->sig.length - 1;
    while (a < b) {
        t = *a;
        *a = *b;
        *b = t;
        a++;
        b--;
    }
    d->exp = d->sig.length - 1;
}

/* Decimal multiply: *res = *a * *b, rounded half to even at 32 digits. */
void __timesdec(decimal *res, const decimal *a, const decimal *b) {
    u8 buf[64];
    u32 acc = 0;
    s32 k = a->sig.length + b->sig.length - 1;
    u8 *p;
    u8 *end;
    s32 i;

    p = buf + k + 1;
    end = p;

    res->sign = 0;
    for (; k > 0; k--) {
        s32 ia;
        s32 cnt;
        const u8 *pa;
        const u8 *pb;
        s32 ib = b->sig.length - 1;

        ia = k - ib - 1;
        if (ia < 0) {
            ia = 0;
            ib = k - 1;
        }
        pa = a->sig.text + ia;
        pb = b->sig.text + ib;
        cnt = ib + 1;
        if (cnt > a->sig.length - ia) {
            cnt = a->sig.length - ia;
        }
        for (; cnt > 0; cnt--, pa++, pb--) {
            acc += *pa * *pb;
        }
        *--p = acc % 10;
        acc /= 10;
    }
    res->exp = a->exp + b->exp;
    if (acc != 0) {
        *--p = acc;
        res->exp++;
    }
    for (i = 0; i < 32 && p < end; i++, p++) {
        res->sig.text[i] = *p;
    }
    res->sig.length = i;
    if (p < end && *p >= 5) {
        if (*p == 5) {
            const u8 *q;
            for (q = p + 1; q < end; q++) {
                if (*q != 0) {
                    goto round;
                }
            }
            if ((p[-1] & 1) == 0) {
                return;
            }
        }
    round:
        __dorounddecup(res, res->sig.length);
    }
}

void __str2dec(decimal *d, const u8 *s, s16 exp) {
    const u8 *p;
    int i;

    d->exp = exp;
    d->sign = i = 0;
    while (i < 32 && *s) {
        ((u8 *)&d->sig.text)[i++] = *s++ - '0';
    }
    d->sig.length = i;
    if (*s == 0 || *s < 5) {
        return;
    }
    if (*s <= 5) {
        p = s + 1;
        while (*p) {
            if (*p != '0') {
                goto round;
            }
            p++;
        }
        if (!(((u8 *)&d->sig.text)[i - 1] & 1)) {
            return;
        }
    }
round:
    __dorounddecup(d, d->sig.length);
}

void __two_exp(decimal *d, int n)
{
    decimal b;
    decimal a;

    switch (n) {
    case -64:
        __str2dec(d, data_021140a4, -20);
        return;
    case -53:
        __str2dec(d, data_021140d4, -16);
        return;
    case -32:
        __str2dec(d, data_021140fc, -10);
        return;
    case -16:
        __str2dec(d, data_02114114, -5);
        return;
    case -8:
        __str2dec(d, data_02114124, -3);
        return;
    case -7:
        __str2dec(d, data_0211412c, -3);
        return;
    case -6:
        __str2dec(d, data_02114134, -2);
        return;
    case -5:
        __str2dec(d, data_0211413c, -2);
        return;
    case -4:
        __str2dec(d, data_02114144, -2);
        return;
    case -3:
        __str2dec(d, data_02114148, -1);
        return;
    case -2:
        __str2dec(d, data_0211414c, -1);
        return;
    case -1:
        __str2dec(d, data_02114150, -1);
        return;
    case 0:
        __str2dec(d, data_02114154, 0);
        return;
    case 1:
        __str2dec(d, data_02114158, 0);
        return;
    case 2:
        __str2dec(d, data_0211415c, 0);
        return;
    case 3:
        __str2dec(d, data_02114160, 0);
        return;
    case 4:
        __str2dec(d, data_02114164, 1);
        return;
    case 5:
        __str2dec(d, data_02114168, 1);
        return;
    case 6:
        __str2dec(d, data_0211416c, 1);
        return;
    case 7:
        __str2dec(d, data_02114170, 2);
        return;
    case 8:
        __str2dec(d, data_02114174, 2);
        return;
    }
    __two_exp(&b, (int)(((n & 0x80000000U) >> 31) + n) >> 1);
    __timesdec(d, &b, &b);
    if (n & 1) {
        a = *d;
        if (n > 0)
            __str2dec(&b, data_02114158, 0);
        else
            __str2dec(&b, data_02114150, -1);
        __timesdec(d, &a, &b);
    }
}

BOOL __equals_dec(decimal *a, decimal *b) {
    int i;
    int n;

    if (((u8 *)&a->sig.text)[0] == 0) {
        return ((u8 *)&b->sig.text)[0] == 0;
    }
    if (((u8 *)&b->sig.text)[0] == 0) {
        return ((u8 *)&a->sig.text)[0] == 0;
    }
    if (a->exp == b->exp) {
        n = a->sig.length;
        if (n > b->sig.length) {
            n = b->sig.length;
        }
        for (i = 0; i < n; i++) {
            if (((u8 *)&a->sig.text)[i] != ((u8 *)&b->sig.text)[i]) {
                return FALSE;
            }
        }
        if (n == a->sig.length) {
            a = b;
        }
        for (; i < *(volatile u8 *)&a->sig.length; i++) {
            if (((u8 *)&a->sig.text)[i]) {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

BOOL __less_dec(const decimal *a, const decimal *b) {
    int i;
    int n;

    if (((u8 *)&a->sig.text)[0] == 0) {
        return ((u8 *)&b->sig.text)[0] != 0;
    }
    if (((u8 *)&b->sig.text)[0] == 0) {
        return FALSE;
    }
    if (a->exp == b->exp) {
        n = a->sig.length;
        if (n > b->sig.length) {
            n = b->sig.length;
        }
        for (i = 0; i < n; i++) {
            if (((u8 *)&a->sig.text)[i] < ((u8 *)&b->sig.text)[i]) {
                return TRUE;
            }
            if (((u8 *)&b->sig.text)[i] < ((u8 *)&a->sig.text)[i]) {
                return FALSE;
            }
        }
        if (n == a->sig.length) {
            for (; i < b->sig.length; i++) {
                if (((u8 *)&b->sig.text)[i]) {
                    return TRUE;
                }
            }
        }
        return FALSE;
    }
    return a->exp < b->exp;
}

#pragma thumb reset

/* Decimal number: digits 0-9 in sig[], value = sig[0].sig[1]... * 10^exp. */

#pragma thumb on

/* r = a - b, for a >= b. */
void __minus_dec(decimal *r, const decimal *a, const decimal *b) {
    u8 *start;
    int n;
    u8 *p;
    const u8 *qe;
    const u8 *q;
    int d;
    int round;
    u8 *t;
    int k;
    int e;
    const u8 *bs;

    *r = *a;
    if (b->sig.text[0] == 0) {
        return;
    }

    n = r->sig.length;
    if (n < b->sig.length) {
        n = b->sig.length;
    }
    d = r->exp - b->exp;
    n += d;
    if (n > 32) {
        n = 32;
    }
    while (r->sig.length < n) {
        r->sig.text[r->sig.length++] = 0;
    }

    start = r->sig.text;
    p = start + n;
    e = b->sig.length + d;
    if (e < n) {
        p = start + e;
    }
    bs = b->sig.text;
    qe = q = bs + ((p - start) - d);
    while (p > start && q > bs) {
        --p;
        --q;
        if (*p < *q) {
            /* borrow from the nearest non-zero digit above */
            t = p - 1;
            while (*t == 0) {
                --t;
            }
            while (t != p) {
                --*t;
                ++t;
                *t += 10;
            }
        }
        *p -= *q;
    }

    /* Digits of b below the last digit of r: round half to even. */
    k = qe - bs;
    if (k < b->sig.length) {
        round = 0;
        if (*qe < 5) {
            round = 1;
        } else if (*qe == 5) {
            const u8 *be = b->sig.text + b->sig.length;
            const u8 *s = qe + 1;
            while (s < be) {
                if (*s != 0) {
                    goto norm;
                }
                s++;
            }
            p = start + k + d - 1;
            if (*p & 1) {
                round = 1;
            }
        }
        if (round) {
            if (*p < 1) {
                /* borrow from the nearest non-zero digit above */
                t = p - 1;
                while (*t == 0) {
                    --t;
                }
                while (t != p) {
                    --*t;
                    ++t;
                    *t += 10;
                }
            }
            *p -= 1;
        }
    }

norm:
    t = start;
    while (*t == 0) {
        ++t;
    }
    if (t > start) {
        u8 skip = t - start;
        u8 *end;
        r->exp -= skip;
        end = start + r->sig.length;
        while (t < end) {
            *start = *t;
            start++;
            t++;
        }
        r->sig.length -= skip;
    }

    start = r->sig.text;
    t = start + r->sig.length;
    while (t > start) {
        if (*--t != 0) {
            break;
        }
    }
    r->sig.length = t - start + 1;
}

void __num2dec_internal(decimal *d, double x) {
    decimal mant;
    decimal p2;
    int e;
    union {
        double d;
        u64 u;
    } u;
    double m;
    u8 sign;
    int shift;
    u64 bits;

    sign = __signbitd(x) ? 1 : 0;
    if (x == 0.0) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = 0;
        return;
    }
    if (__fpclassifyd(x) <= 2) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = (__fpclassifyd(x) == 1) ? 'N' : 'I';
        return;
    }
    if (sign) {
        x = -x;
    }
    m = frexp(x, &e);
    u.d = m;
    bits = u.u | 0x0010000000000000ULL;
    shift = 53 - __msl_generic_count_bits64((bits & -bits) - 1);
    __two_exp(&p2, e - shift);
    __ull2dec(&mant, ((u64 (*)(double))_ll_ufrom_d)(ldexp(m, shift)));
    __timesdec(d, &mant, &p2);
    d->sign = sign;
}

void __num2dec(const decform *f, double x, decimal *d) {
    int n = f->digits;
    int i;

    __num2dec_internal(d, x);
    if (d->sig.text[0] > 9) {
        return;
    }
    if (n > 32) {
        n = 32;
    }
    __rounddec((u8 *)d, n);
    while (d->sig.length < n) {
        d->sig.text[d->sig.length++] = 0;
    }
    d->exp -= (s16)(d->sig.length - 1);
    for (i = 0; i < d->sig.length; i++) {
        d->sig.text[i] += '0';
    }
}

double __dec2num(const decimal *src)
{
    decimal d;
    decimal max;
    decimal dv;
    decimal dv2;
    decimal diff1;
    decimal diff2;
    double nan;
    u64 *pn;
    double value;
    double alt;
    u8 *p;
    u8 *end;
    int exp;
    int n;
    int i;
    u32 u;
    double t;
    double v2;
    u64 *pa;
    BOOL low;

    if (src->sig.length == 0) {
        return copysign(0.0, (*(u8 *)&src->sign) == 0 ? 1.0 : -1.0);
    }
    switch (src->sig.text[0]) {
    case '0':
        return copysign(0.0, (*(u8 *)&src->sign) == 0 ? 1.0 : -1.0);
    case 'I':
        return copysign(__float_huge, (*(u8 *)&src->sign) == 0 ? 1.0 : -1.0);
    case 'N':
        pn = (u64 *)&nan;
        *pn = 0x7ff0000000000000ULL;
        if ((*(u8 *)&src->sign)) {
            *pn |= 0x8000000000000000ULL;
        }
        *pn |= 0x0008000000000000ULL;
        return nan;
    }
    d = *src;
    end = d.sig.text + d.sig.length;
    for (p = d.sig.text; p < end; p++) {
        *p -= '0';
    }
    d.exp += (s16)(d.sig.length - 1);
    exp = d.exp;
    __str2dec(&max, data_02114178, 0x134);
    if (__less_dec(&max, &d)) {
        return copysign(__float_huge, (*(u8 *)&src->sign) == 0 ? 1.0 : -1.0);
    }
    p = d.sig.text;
    value = *p++;
    while (p < end) {
        u = 0;
        n = (end - p) % 8;
        if (n == 0) {
            n = 8;
        }
        for (i = 0; i < n; i++) {
            u = u * 10 + *p;
            p++;
        }
        t = value * digit_values[n - 1];
        v2 = t + u;
        if (u != 0 && t == v2) {
            break;
        }
        value = v2;
        exp -= n;
    }
    if (exp < 0) {
        value /= ((double (*)(double, double))pow)(5.0, -exp);
    } else {
        value *= ((double (*)(double, double))pow)(5.0, exp);
    }
    value = ldexp(value, exp);
    if (__fpclassifyd(value) == 2) {
        *(u64 *)&value = 0x7fefffffffffffffULL;
    }
    pa = (u64 *)&alt;
    low = FALSE;
    __num2dec_internal(&dv, value);
    if (!__equals_dec(&dv, &d)) {
        if (__less_dec(&dv, &d)) {
            low = TRUE;
        }
        alt = value;
        for (;;) {
            if (low) {
                (*pa)++;
                if (__fpclassifyd(alt) == 2) {
                    goto finish;
                }
            } else {
                (*pa)--;
            }
            __num2dec_internal(&dv2, alt);
            if (low && !__less_dec(&dv2, &d)) {
                break;
            }
            if (!low && !__less_dec(&d, &dv2)) {
                double td;
                diff1 = dv;
                dv = dv2;
                dv2 = diff1;
                td = value;
                value = alt;
                alt = td;
                break;
            }
            dv = dv2;
            value = alt;
        }
        __minus_dec(&diff1, &d, &dv);
        __minus_dec(&diff2, &dv2, &d);
        if (__equals_dec(&diff1, &diff2)) {
            if ((*(u64 *)&value & 1) != 0) {
                value = alt;
            }
        } else if (!__less_dec(&diff1, &diff2)) {
            value = alt;
        }
    }
finish:
    if ((*(u8 *)&d.sign)) {
        value = -value;
    }
    return value;
}

#pragma thumb reset

