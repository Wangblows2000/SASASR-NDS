#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[1];
} UnkDec_020e4a7c;

void __dorounddecup(UnkDec_020e4a7c *d, int pos) {
    u8 *base = d->sig;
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

#pragma thumb reset
