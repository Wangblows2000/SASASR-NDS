#include <nitro/types.h>

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[32];
} Dec_020e52e4;

extern float data_02113dfc;
extern u8 data_02114178[];
extern double data_02114064[];

int func_020e119c(double x);
double func_020e6868(double x, double y);
double func_020e6ab8(double x, double y);
double func_020e6920(double x, int n);
void func_020e4c50(Dec_020e52e4 *d, const u8 *s, s16 exp);
BOOL func_020e4edc(const Dec_020e52e4 *a, const Dec_020e52e4 *b);
BOOL func_020e4f6c(const Dec_020e52e4 *a, const Dec_020e52e4 *b);
void func_020e5000(Dec_020e52e4 *r, const Dec_020e52e4 *a, const Dec_020e52e4 *b);
void func_020e5184(Dec_020e52e4 *d, double x);

#pragma thumb on

double func_020e52e4(const Dec_020e52e4 *src)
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
        return func_020e6868(0.0, src->sign == 0 ? 1.0 : -1.0);
    }
    switch (src->sig[0]) {
    case '0':
        return func_020e6868(0.0, src->sign == 0 ? 1.0 : -1.0);
    case 'I':
        return func_020e6868(data_02113dfc, src->sign == 0 ? 1.0 : -1.0);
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
    func_020e4c50(&max, data_02114178, 0x134);
    if (func_020e4f6c(&max, &d)) {
        return func_020e6868(data_02113dfc, src->sign == 0 ? 1.0 : -1.0);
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
        t = value * data_02114064[n - 1];
        v2 = t + u;
        if (u != 0 && t == v2) {
            break;
        }
        value = v2;
        exp -= n;
    }
    if (exp < 0) {
        value /= func_020e6ab8(5.0, -exp);
    } else {
        value *= func_020e6ab8(5.0, exp);
    }
    value = func_020e6920(value, exp);
    if (func_020e119c(value) == 2) {
        *(u64 *)&value = 0x7fefffffffffffffULL;
    }
    pa = (u64 *)&alt;
    low = FALSE;
    func_020e5184(&dv, value);
    if (!func_020e4edc(&dv, &d)) {
        if (func_020e4f6c(&dv, &d)) {
            low = TRUE;
        }
        alt = value;
        for (;;) {
            if (low) {
                (*pa)++;
                if (func_020e119c(alt) == 2) {
                    goto finish;
                }
            } else {
                (*pa)--;
            }
            func_020e5184(&dv2, alt);
            if (low && !func_020e4f6c(&dv2, &d)) {
                break;
            }
            if (!low && !func_020e4f6c(&d, &dv2)) {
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
        func_020e5000(&diff1, &d, &dv);
        func_020e5000(&diff2, &dv2, &d);
        if (func_020e4edc(&diff1, &diff2)) {
            if ((*(u64 *)&value & 1) != 0) {
                value = alt;
            }
        } else if (!func_020e4f6c(&diff1, &diff2)) {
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
