#include <nitro/types.h>

/* Decimal number: digits 0-9 in sig[], value = sig[0].sig[1]... * 10^exp. */
typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[32];
    u8 _25;
} UnkDec_020e5000;

#pragma thumb on

/* r = a - b, for a >= b. */
void func_020e5000(UnkDec_020e5000 *r, const UnkDec_020e5000 *a, const UnkDec_020e5000 *b) {
    u8 *start;
    int n;
    u8 *p;
    const u8 *qe;
    const u8 *q;
    int d;
    int round;
    u8 *t;
    int k;
    int e;
    const u8 *bs;

    *r = *a;
    if (b->sig[0] == 0) {
        return;
    }

    n = r->len;
    if (n < b->len) {
        n = b->len;
    }
    d = r->exp - b->exp;
    n += d;
    if (n > 32) {
        n = 32;
    }
    while (r->len < n) {
        r->sig[r->len++] = 0;
    }

    start = r->sig;
    p = start + n;
    e = b->len + d;
    if (e < n) {
        p = start + e;
    }
    bs = b->sig;
    qe = q = bs + ((p - start) - d);
    while (p > start && q > bs) {
        --p;
        --q;
        if (*p < *q) {
            /* borrow from the nearest non-zero digit above */
            t = p - 1;
            while (*t == 0) {
                --t;
            }
            while (t != p) {
                --*t;
                ++t;
                *t += 10;
            }
        }
        *p -= *q;
    }

    /* Digits of b below the last digit of r: round half to even. */
    k = qe - bs;
    if (k < b->len) {
        round = 0;
        if (*qe < 5) {
            round = 1;
        } else if (*qe == 5) {
            const u8 *be = b->sig + b->len;
            const u8 *s = qe + 1;
            while (s < be) {
                if (*s != 0) {
                    goto norm;
                }
                s++;
            }
            p = start + k + d - 1;
            if (*p & 1) {
                round = 1;
            }
        }
        if (round) {
            if (*p < 1) {
                /* borrow from the nearest non-zero digit above */
                t = p - 1;
                while (*t == 0) {
                    --t;
                }
                while (t != p) {
                    --*t;
                    ++t;
                    *t += 10;
                }
            }
            *p -= 1;
        }
    }

norm:
    t = start;
    while (*t == 0) {
        ++t;
    }
    if (t > start) {
        u8 skip = t - start;
        u8 *end;
        r->exp -= skip;
        end = start + r->len;
        while (t < end) {
            *start = *t;
            start++;
            t++;
        }
        r->len -= skip;
    }

    start = r->sig;
    t = start + r->len;
    while (t > start) {
        if (*--t != 0) {
            break;
        }
    }
    r->len = t - start + 1;
}

#pragma thumb reset
