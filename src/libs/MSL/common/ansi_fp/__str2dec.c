#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[1];
} UnkDec_020e4c50;

void __dorounddecup(UnkDec_020e4c50 *d, int pos);

void __str2dec(UnkDec_020e4c50 *d, const u8 *s, s16 exp) {
    const u8 *p;
    int i;

    d->exp = exp;
    d->sign = i = 0;
    while (i < 32 && *s) {
        d->sig[i++] = *s++ - '0';
    }
    d->len = i;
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
        if (!(d->sig[i - 1] & 1)) {
            return;
        }
    }
round:
    __dorounddecup(d, d->len);
}

#pragma thumb reset
