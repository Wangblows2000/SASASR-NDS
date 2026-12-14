#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[1];
} UnkDec;

BOOL func_020e4edc(UnkDec *a, UnkDec *b) {
    int i;
    int n;

    if (a->sig[0] == 0) {
        return b->sig[0] == 0;
    }
    if (b->sig[0] == 0) {
        return a->sig[0] == 0;
    }
    if (a->exp == b->exp) {
        n = a->len;
        if (n > b->len) {
            n = b->len;
        }
        for (i = 0; i < n; i++) {
            if (a->sig[i] != b->sig[i]) {
                return FALSE;
            }
        }
        if (n == a->len) {
            a = b;
        }
        for (; i < *(volatile u8 *)&a->len; i++) {
            if (a->sig[i]) {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
