#include <nitro/types.h>

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[32];
} Dec_020e52e4;

extern float __float_huge;
extern u8 data_02114178[];
extern double digit_values[];

int __fpclassifyd(double x);
double copysign(double x, double y);
double pow(double x, double y);
double ldexp(double x, int n);
void __str2dec(Dec_020e52e4 *d, const u8 *s, s16 exp);
BOOL __equals_dec(const Dec_020e52e4 *a, const Dec_020e52e4 *b);
BOOL __less_dec(const Dec_020e52e4 *a, const Dec_020e52e4 *b);
void __minus_dec(Dec_020e52e4 *r, const Dec_020e52e4 *a, const Dec_020e52e4 *b);
void __num2dec_internal(Dec_020e52e4 *d, double x);

#pragma thumb on

double __dec2num(const Dec_020e52e4 *src)
{
    Dec_020e52e4 d;
    Dec_020e52e4 max;
    Dec_020e52e4 dv;
    Dec_020e52e4 dv2;
    Dec_020e52e4 diff1;
    Dec_020e52e4 diff2;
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

    if (src->len == 0) {
        return copysign(0.0, src->sign == 0 ? 1.0 : -1.0);
    }
    switch (src->sig[0]) {
    case '0':
        return copysign(0.0, src->sign == 0 ? 1.0 : -1.0);
    case 'I':
        return copysign(__float_huge, src->sign == 0 ? 1.0 : -1.0);
    case 'N':
        pn = (u64 *)&nan;
        *pn = 0x7ff0000000000000ULL;
        if (src->sign) {
            *pn |= 0x8000000000000000ULL;
        }
        *pn |= 0x0008000000000000ULL;
        return nan;
    }
    d = *src;
    end = d.sig + d.len;
    for (p = d.sig; p < end; p++) {
        *p -= '0';
    }
    d.exp += (s16)(d.len - 1);
    exp = d.exp;
    __str2dec(&max, data_02114178, 0x134);
    if (__less_dec(&max, &d)) {
        return copysign(__float_huge, src->sign == 0 ? 1.0 : -1.0);
    }
    p = d.sig;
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
        value /= pow(5.0, -exp);
    } else {
        value *= pow(5.0, exp);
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
    if (d.sign) {
        value = -value;
    }
    return value;
}

#pragma thumb reset
