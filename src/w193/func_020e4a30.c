#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[1];
} UnkDec_020e4a30;

int func_020e4a30(UnkDec_020e4a30 *d, int pos) {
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

#pragma thumb reset
