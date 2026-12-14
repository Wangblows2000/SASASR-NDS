#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[1];
} UnkDec;

BOOL func_020e4f6c(const UnkDec *a, const UnkDec *b) {
    int i;
    int n;

    if (a->sig[0] == 0) {
        return b->sig[0] != 0;
    }
    if (b->sig[0] == 0) {
        return FALSE;
    }
    if (a->exp == b->exp) {
        n = a->len;
        if (n > b->len) {
            n = b->len;
        }
        for (i = 0; i < n; i++) {
            if (a->sig[i] < b->sig[i]) {
                return TRUE;
            }
            if (b->sig[i] < a->sig[i]) {
                return FALSE;
            }
        }
        if (n == a->len) {
            for (; i < b->len; i++) {
                if (b->sig[i]) {
                    return TRUE;
                }
            }
        }
        return FALSE;
    }
    return a->exp < b->exp;
}

#pragma thumb reset
