#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[32];
} UnkDec_020e5280;

typedef struct {
    u8 style;
    u8 _1;
    s16 digits;
} UnkForm_020e5280;

void __num2dec_internal(UnkDec_020e5280 *d, double x);
void __rounddec(UnkDec_020e5280 *d, s32 n);

void __num2dec(const UnkForm_020e5280 *f, double x, UnkDec_020e5280 *d) {
    int n = f->digits;
    int i;

    __num2dec_internal(d, x);
    if (d->sig[0] > 9) {
        return;
    }
    if (n > 32) {
        n = 32;
    }
    __rounddec(d, n);
    while (d->len < n) {
        d->sig[d->len++] = 0;
    }
    d->exp -= (s16)(d->len - 1);
    for (i = 0; i < d->len; i++) {
        d->sig[i] += '0';
    }
}

#pragma thumb reset
