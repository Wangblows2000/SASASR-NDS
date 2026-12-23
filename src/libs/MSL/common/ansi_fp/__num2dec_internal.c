#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[32];
} UnkDec_020e5184;

int __signbitd(double x);
int __fpclassifyd(double x);
u8 __msl_generic_count_bits64(u64 x);
double frexp(double x, int *eptr);
double ldexp(double x, int e);
u64 _ll_ufrom_d(double x);
void __two_exp(UnkDec_020e5184 *d, int n);
void __ull2dec(UnkDec_020e5184 *d, u64 v);
void __timesdec(UnkDec_020e5184 *r, const UnkDec_020e5184 *a, const UnkDec_020e5184 *b);

void __num2dec_internal(UnkDec_020e5184 *d, double x) {
    UnkDec_020e5184 mant;
    UnkDec_020e5184 p2;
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
        d->len = 1;
        d->sig[0] = 0;
        return;
    }
    if (__fpclassifyd(x) <= 2) {
        d->sign = sign;
        d->exp = 0;
        d->len = 1;
        d->sig[0] = (__fpclassifyd(x) == 1) ? 'N' : 'I';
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
    __ull2dec(&mant, _ll_ufrom_d(ldexp(m, shift)));
    __timesdec(d, &mant, &p2);
    d->sign = sign;
}

#pragma thumb reset
