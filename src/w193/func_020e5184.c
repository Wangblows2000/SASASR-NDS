#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[32];
} UnkDec_020e5184;

int func_020e1184(double x);
int func_020e119c(double x);
u8 func_020e1110(u64 x);
double func_020e68a0(double x, int *eptr);
double func_020e6920(double x, int e);
u64 func_020e83c0(double x);
void func_020e4ca4(UnkDec_020e5184 *d, int n);
void func_020e4ad8(UnkDec_020e5184 *d, u64 v);
void func_020e4b4c(UnkDec_020e5184 *r, const UnkDec_020e5184 *a, const UnkDec_020e5184 *b);

void func_020e5184(UnkDec_020e5184 *d, double x) {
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

    sign = func_020e1184(x) ? 1 : 0;
    if (x == 0.0) {
        d->sign = sign;
        d->exp = 0;
        d->len = 1;
        d->sig[0] = 0;
        return;
    }
    if (func_020e119c(x) <= 2) {
        d->sign = sign;
        d->exp = 0;
        d->len = 1;
        d->sig[0] = (func_020e119c(x) == 1) ? 'N' : 'I';
        return;
    }
    if (sign) {
        x = -x;
    }
    m = func_020e68a0(x, &e);
    u.d = m;
    bits = u.u | 0x0010000000000000ULL;
    shift = 53 - func_020e1110((bits & -bits) - 1);
    func_020e4ca4(&p2, e - shift);
    func_020e4ad8(&mant, func_020e83c0(func_020e6920(m, shift)));
    func_020e4b4c(d, &mant, &p2);
    d->sign = sign;
}

#pragma thumb reset
