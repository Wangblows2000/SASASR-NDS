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
} Spec_020e1e90;

typedef struct {
    u8 style;
    u8 _1;
    s16 digits;
} Form_020e1e90;

typedef struct {
    u8 sign;
    u8 _1;
    s16 exp;
    u8 len;
    u8 sig[32];
} Dec_020e1e90;

extern const u16 data_02102e5c[];
extern const char data_02114028[5];
extern const char data_02114030[5];
extern const char data_02114038[4];
extern const char data_0211403c[4];
extern const char data_02114040[5];
extern const char data_02114048[5];
extern const char data_02114050[4];
extern const char data_02114054[4];

void *__memcpy(void *dst, const void *src, unsigned long n);
void func_020e5280(const Form_020e1e90 *f, double x, Dec_020e1e90 *d);
void func_020e1de0(Dec_020e1e90 *d, int n);

static inline int IsUpper(int c) {
    if (c < 0 || c >= 0x80) {
        return 0;
    }
    return data_02102e5c[c] & 0x200;
}

#pragma thumb on

/* double -> text for %e %f %g, written backwards from end; returns the start */
char *func_020e1e90(double x, char *end, Spec_020e1e90 spec) {
    s32 prec = spec.prec;
    u8 conv = spec.conv;
    u8 alt = spec.alt;
    u8 sign_mode = spec.sign_mode;
    Dec_020e1e90 dec;
    Form_020e1e90 form;
    char *p;
    s32 ints;
    s32 frac;
    s32 n;
    s32 e;
    s32 i;
    s32 sign;
    s32 zeros;
    u8 *q;
    s32 k;

    if (prec > 0x1fd) {
        return NULL;
    }
    form.style = 0;
    form.digits = 0x20;
    func_020e5280(&form, x, &dec);
    q = dec.sig + dec.len;
    while (dec.len > 1 && *--q == '0') {
        dec.len--;
        dec.exp++;
    }
    switch (dec.sig[0]) {
    case '0':
        dec.exp = 0;
        break;
    case 'I':
        if (x < 0.0) {
            p = end - 5;
            if (IsUpper(conv)) {
                __memcpy(p, data_02114028, 5);
            } else {
                __memcpy(p, data_02114030, 5);
            }
        } else {
            p = end - 4;
            if (IsUpper(conv)) {
                __memcpy(p, data_02114038, 4);
            } else {
                __memcpy(p, data_0211403c, 4);
            }
        }
        return p;
    case 'N':
        if (dec.sign) {
            p = end - 5;
            if (IsUpper(conv)) {
                __memcpy(p, data_02114040, 5);
            } else {
                __memcpy(p, data_02114048, 5);
            }
        } else {
            p = end - 4;
            if (IsUpper(conv)) {
                __memcpy(p, data_02114050, 4);
            } else {
                __memcpy(p, data_02114054, 4);
            }
        }
        return p;
    }

    dec.exp += (s16)(dec.len - 1);
    p = end;
    *--p = 0;
    switch (conv) {
    case 'g':
    case 'G':
        if (dec.len > prec) {
            func_020e1de0(&dec, prec);
        }
        if (dec.exp < -4 || dec.exp >= prec) {
            if (alt) {
                prec = prec - 1;
            } else {
                prec = dec.len - 1;
            }
            if (conv == 'g') {
                conv = 'e';
            } else {
                conv = 'E';
            }
            goto efmt;
        }
        if (alt) {
            prec -= dec.exp + 1;
        } else {
            prec = dec.len - (dec.exp + 1);
            if (prec < 0) {
                prec = 0;
            }
        }
        goto ffmt;
    case 'e':
    case 'E':
    efmt:
        if (dec.len > prec + 1) {
            func_020e1de0(&dec, prec + 1);
        }
        e = dec.exp;
        sign = '+';
        if (e < 0) {
            e = -e;
            sign = '-';
        }
        for (n = 0; e != 0 || n < 2; n++) {
            *--p = e % 10 + '0';
            e /= 10;
        }
        *--p = sign;
        *--p = conv;
        if (end - p + prec > 0x1fd) {
            return NULL;
        }
        if (dec.len < prec + 1) {
            for (i = prec + 2 - dec.len; --i != 0;) {
                *--p = '0';
            }
        }
        i = dec.len;
        q = dec.sig + dec.len;
        while (--i != 0) {
            *--p = *--q;
        }
        if (prec != 0 || alt) {
            *--p = '.';
        }
        *--p = dec.sig[0];
        if (dec.sign) {
            *--p = '-';
        } else if (sign_mode == 1) {
            *--p = '+';
        } else if (sign_mode == 2) {
            *--p = ' ';
        }
        break;
    case 'f':
    case 'F':
    ffmt:
        frac = dec.len - dec.exp - 1;
        if (frac < 0) {
            frac = 0;
        }
        if (frac > prec) {
            func_020e1de0(&dec, dec.len - (frac - prec));
            frac = dec.len - dec.exp - 1;
            if (frac < 0) {
                frac = 0;
            }
        }
        ints = dec.exp + 1;
        if (ints < 0) {
            ints = 0;
        }
        if (ints + frac > 0x1fd) {
            return NULL;
        }
        q = dec.sig + dec.len;
        zeros = prec - frac;
        for (k = 0; k < zeros; k++) {
            *--p = '0';
        }
        for (i = 0; i < frac && i < dec.len; i++) {
            *--p = *--q;
        }
        for (; i < frac; i++) {
            *--p = '0';
        }
        if (prec != 0 || alt) {
            *--p = '.';
        }
        if (ints != 0) {
            for (i = 0; i < ints - dec.len; i++) {
                *--p = '0';
            }
            for (; i < ints; i++) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (dec.sign) {
            *--p = '-';
        } else if (sign_mode == 1) {
            *--p = '+';
        } else if (sign_mode == 2) {
            *--p = ' ';
        }
        break;
    }
    return p;
}

#pragma thumb reset
