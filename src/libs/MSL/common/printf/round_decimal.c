#include <nitro/types.h>

typedef struct {
    s8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 text[32];
} UnkDecimal_020e1de0;

#pragma thumb on
void round_decimal(UnkDecimal_020e1de0 *d, int n) {
    u8 *p;
    u8 *q;
    u8 c;
    int carry;

    if (n < 0) {
    zero:
        d->exp = 0;
        d->len = 1;
        d->text[0] = '0';
        return;
    }
    if (n >= d->len) {
        return;
    }
    p = (u8 *)((u32)d->text + n) + 1;
    c = *--p - '0';
    if (c == 5) {
        q = d->text + d->len;
        while (--q > p && *q == '0') {
        }
        carry = (q == p) ? (p[-1] & 1) : 1;
    } else {
        carry = c > 5;
    }
    while (n != 0) {
        c = *--p - '0' + carry;
        carry = c > 9;
        if (carry || c == 0) {
            n--;
        } else {
            *p = c + '0';
            break;
        }
    }
    if (carry) {
        d->exp += 1;
        d->len = 1;
        d->text[0] = '1';
        return;
    }
    if (n == 0) {
        goto zero;
    }
    d->len = n;
}
#pragma thumb reset
