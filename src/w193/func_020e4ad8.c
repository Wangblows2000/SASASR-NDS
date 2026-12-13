#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[1];
} UnkDec_020e4ad8;

void func_020e4ad8(UnkDec_020e4ad8 *d, u64 v) {
    u8 *a;
    u8 *b;
    u8 t;

    d->sign = 0;
    d->len = 0;
    while (v != 0) {
        d->sig[d->len++] = (u8)(v % 10);
        v /= 10;
    }
    a = d->sig;
    b = a + d->len - 1;
    while (a < b) {
        t = *a;
        *a = *b;
        *b = t;
        a++;
        b--;
    }
    d->exp = d->len - 1;
}

#pragma thumb reset
