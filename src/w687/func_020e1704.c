#include <nitro/types.h>

typedef struct UnkSpec_020e1704 {
    u8 just;    /* 0x0 */
    u8 sign;    /* 0x1 */
    u8 hasPrec; /* 0x2 */
    u8 alt;     /* 0x3 */
    u8 len;     /* 0x4 */
    u8 conv;    /* 0x5 */
    u8 pad6[2];
    int width;  /* 0x8 */
    int prec;   /* 0xc */
} UnkSpec_020e1704;

#pragma thumb on

/* 32-bit integer -> text, written backwards from end; returns the start */
char *func_020e1704(s32 num, char *end, UnkSpec_020e1704 spec) {
    int n;
    u32 base;
    int digits;
    char *p;
    int neg;

    neg = 0;
    p = end;
    *--p = 0;
    digits = 0;
    if (num == 0 && spec.prec == 0 && !(spec.alt && spec.conv == 'o')) {
        return p;
    }
    switch (spec.conv) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if ((s64)num != (s64)0x8000000000000000LL) {
                num = -num;
            }
            neg = 1;
        }
        break;
    case 'o':
        base = 8;
        spec.sign = 0;
        break;
    case 'u':
        base = 10;
        spec.sign = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        spec.sign = 0;
        break;
    }
    do {
        n = (u32)num % base;
        num = (u32)num / base;
        if (n < 10) {
            n += '0';
        } else if (spec.conv == 'x') {
            n += 'a' - 10;
        } else {
            n += 'A' - 10;
        }
        *--p = n;
        digits++;
    } while (num != 0);
    if (base == 8 && spec.alt && *(u8 *)p != '0') {
        *--p = '0';
        digits++;
    }
    if (spec.just == 2) {
        spec.prec = spec.width;
        if (neg || spec.sign) {
            spec.prec--;
        }
        if (base == 16 && spec.alt) {
            spec.prec -= 2;
        }
    }
    if (end - p + spec.prec > 0x1fd) {
        return NULL;
    }
    while (digits < spec.prec) {
        *--p = '0';
        digits++;
    }
    if (base == 16 && spec.alt) {
        *--p = spec.conv;
        *--p = '0';
    }
    if (neg) {
        *--p = '-';
    } else if (spec.sign == 1) {
        *--p = '+';
    } else if (spec.sign == 2) {
        *--p = ' ';
    }
    return p;
}

#pragma thumb reset
