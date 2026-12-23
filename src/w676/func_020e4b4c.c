#include <nitro/types.h>

typedef struct {
    u8 sign;
    s16 exp;
    u8 len;
    u8 digits[32];
} UnkDecimal_020e4b4c;

extern void func_020e4a7c(UnkDecimal_020e4b4c *d, u32 len);

#pragma thumb on
/* Decimal multiply: *res = *a * *b, rounded half to even at 32 digits. */
void func_020e4b4c(UnkDecimal_020e4b4c *res, const UnkDecimal_020e4b4c *a, const UnkDecimal_020e4b4c *b) {
    u8 buf[64];
    u32 acc = 0;
    s32 k = a->len + b->len - 1;
    u8 *p;
    u8 *end;
    s32 i;

    p = buf + k + 1;
    end = p;

    res->sign = 0;
    for (; k > 0; k--) {
        s32 ia;
        s32 cnt;
        const u8 *pa;
        const u8 *pb;
        s32 ib = b->len - 1;

        ia = k - ib - 1;
        if (ia < 0) {
            ia = 0;
            ib = k - 1;
        }
        pa = a->digits + ia;
        pb = b->digits + ib;
        cnt = ib + 1;
        if (cnt > a->len - ia) {
            cnt = a->len - ia;
        }
        for (; cnt > 0; cnt--, pa++, pb--) {
            acc += *pa * *pb;
        }
        *--p = acc % 10;
        acc /= 10;
    }
    res->exp = a->exp + b->exp;
    if (acc != 0) {
        *--p = acc;
        res->exp++;
    }
    for (i = 0; i < 32 && p < end; i++, p++) {
        res->digits[i] = *p;
    }
    res->len = i;
    if (p < end && *p >= 5) {
        if (*p == 5) {
            const u8 *q;
            for (q = p + 1; q < end; q++) {
                if (*q != 0) {
                    goto round;
                }
            }
            if ((p[-1] & 1) == 0) {
                return;
            }
        }
    round:
        func_020e4a7c(res, res->len);
    }
}
#pragma thumb reset
