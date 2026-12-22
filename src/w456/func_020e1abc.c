#include <nitro/types.h>

typedef struct {
    u8 justify;     /* 0x00 */
    u8 sign_mode;   /* 0x01 */
    u8 pad_zero;    /* 0x02 */
    u8 alt;         /* 0x03 */
    u8 f4;          /* 0x04 */
    u8 conv;        /* 0x05 */
    u8 _6[2];
    s32 width;      /* 0x08 */
    s32 prec;       /* 0x0c */
} Spec_020e1abc;

typedef struct {
    u8 style;
    u8 _1;
    s16 digits;
} Form_020e1abc;

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[32];
} Dec_020e1abc;

extern const char data_02114028[5];
extern const char data_02114030[5];
extern const char data_02114038[4];
extern const char data_0211403c[4];
extern const char data_02114040[5];
extern const char data_02114048[5];
extern const char data_02114050[4];
extern const char data_02114054[4];

void *__memcpy(void *dst, const void *src, unsigned long n);
void func_020e5280(const Form_020e1abc *f, double x, Dec_020e1abc *d);
char *func_020e1704(s32 e, char *end, Spec_020e1abc spec);
double func_020e6888(double x);

#pragma thumb on
#pragma opt_lifetimes off

#define xb ((u8 *)&x)

char *func_020e1abc(double x, char *end, Spec_020e1abc spec) {
    s32 prec = spec.prec;
    u8 conv = spec.conv;
    u8 alt = spec.alt;
    u8 sign_mode = spec.sign_mode;
    double v = x;
    Spec_020e1abc es;
    Dec_020e1abc dec;
    Form_020e1abc form;
    s32 e;
    s32 i;
    s32 n;
    char *p;
    u8 c;
    s32 bit;

    if (prec > 0x1fd) {
        return NULL;
    }
    form.style = 0;
    form.digits = 0x20;
    func_020e5280(&form, v, &dec);
    switch (dec.sig[0]) {
    case '0':
        dec.exp = 0;
        break;
    case 'I': {
        char *q;
        if (dec.sign) {
            q = end - 5;
            if (conv == 'A') {
                __memcpy(q, data_02114028, 5);
            } else {
                __memcpy(q, data_02114030, 5);
            }
        } else {
            q = end - 4;
            if (conv == 'A') {
                __memcpy(q, data_02114038, 4);
            } else {
                __memcpy(q, data_0211403c, 4);
            }
        }
        return q;
    }
    case 'N': {
        char *q;
        if (dec.sign) {
            q = end - 5;
            if (conv == 'A') {
                __memcpy(q, data_02114040, 5);
            } else {
                __memcpy(q, data_02114048, 5);
            }
        } else {
            q = end - 4;
            if (conv == 'A') {
                __memcpy(q, data_02114050, 4);
            } else {
                __memcpy(q, data_02114054, 4);
            }
        }
        return q;
    }
    }

    es.justify = 1;
    es.sign_mode = 1;
    es.pad_zero = 0;
    es.alt = 0;
    es.f4 = 0;
    es.prec = 1;
    es.conv = 'd';
    es.width = 0;

    for (i = 0; i < 4; i++) {
        u8 t = xb[i];
        xb[i] = xb[7 - i];
        xb[7 - i] = t;
    }
    e = (((u32)xb[1] << 17 | (u32)xb[0] << 25) >> 21) & 0x7ff;
    if (e) {
        e = e - 0x3ff;
    } else {
        e = 0;
    }
    p = func_020e1704(e, end, es);
    if (conv == 'a') {
        *--p = 'p';
    } else {
        *--p = 'P';
    }
    bit = prec * 4 + 11;
    for (n = prec; n >= 1; n--) {
        if (bit < 64) {
            s32 idx = bit >> 3;
            u8 *q = &xb[idx];
            s32 sh = 7 - (bit & 7);
            u32 d;
            c = xb[idx] >> sh;
            if ((bit & ~7) != ((bit - 4) & ~7)) {
                c |= (u8)((q[-1] << 8) >> sh);
            }
            d = c & 0xf;
            if (d < 10) {
                c = d + '0';
            } else if (conv == 'a') {
                c = d + 'a' - 10;
            } else {
                c = d + 'A' - 10;
            }
        } else {
            c = '0';
        }
        *--p = c;
        bit -= 4;
    }
    if (prec != 0 || alt) {
        *--p = '.';
    }
    if (func_020e6888(v) != 0.0) {
        *--p = '1';
    } else {
        *--p = '0';
    }
    if (conv == 'a') {
        *--p = 'x';
    } else {
        *--p = 'X';
    }
    *--p = '0';
    if (dec.sign) {
        *--p = '-';
    } else if (sign_mode == 1) {
        *--p = '+';
    } else if (sign_mode == 2) {
        *--p = ' ';
    }
    return p;
}

#pragma thumb reset
