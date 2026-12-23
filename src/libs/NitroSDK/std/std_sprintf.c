#include <nitro/types.h>
#include "libs/NitroSDK/std/std_sprintf.h"

typedef struct FmtOut_w607 FmtOut_w607;

struct FmtOut_w607 {
    u32 rem;
    char *p;
    char *base;
};

#pragma thumb on

void string_put_char(u8 *p0, s32 p1) {
    if (*(u32 *)p0 != 0) {
        *(u8 *)*(u32 *)((u8 *)p0 + 0x4) = p1;
        *(u32 *)p0 = (*(u32 *)p0 - 0x1);
    }
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + 0x1);
}

#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

#pragma thumb on
void string_fill_char(SBuf_w189 *b, char c, s32 n)
{
    u32 i;
    u32 k;
    if (n > 0) {
        k = b->rem;
        if (k > n) {
            k = n;
        }
        for (i = 0; i < k; i++) {
            b->p[i] = c;
        }
        b->rem -= k;
        b->p += n;
    }
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

#pragma thumb on
void string_put_string(SBuf_w189 *b, const char *s, s32 n)
{
    u32 i;
    u32 k;
    if (n > 0) {
        k = b->rem;
        if (k > n) {
            k = n;
        }
        for (i = 0; i < k; i++) {
            b->p[i] = s[i];
        }
        b->rem -= k;
        b->p += n;
    }
}
#pragma thumb reset

#define ARG(ap, T) (*(T *)(((ap) += sizeof(T)) - sizeof(T)))

enum {
    F_SPACE = 0x1,
    F_PLUS = 0x2,
    F_ALT = 0x4,
    F_LEFT = 0x8,
    F_ZERO = 0x10,
    F_LONG = 0x20,
    F_SHORT = 0x40,
    F_LLONG = 0x80,
    F_CHAR = 0x100,
    F_UNSIGNED = 0x1000
};

/* Bounded string formatter (vsnprintf-like); returns the untruncated length. */
#pragma thumb on
s32 STD_TVSNPrintf(char *dst, u32 len, const char *fmt, char *ap)
{
    char digits[24];
    FmtOut_w607 out;
    char prefix[2];
    s32 radix;
    u64 val;
    s32 n;
    s32 nprefix;
    s32 flags;
    s32 width;
    s32 prec;
    const char *start;
    s32 hexoff;
    char c;

    out.base = dst;
    out.rem = len;
    out.p = dst;

    while (*fmt) {
        flags = 0;
        c = *(const s8 *)fmt; /* re-read through s8: the loop test's value is not reused */
        if ((u32)(((u8)c ^ 0x20) - 0xa1) < 0x3c) {
            /* Shift-JIS lead byte: copy both bytes */
            fmt++;
            ((void (*)(FmtOut_w607 *, char))string_put_char)(&out, c);
            if (*fmt) {
                ((void (*)(FmtOut_w607 *, char))string_put_char)(&out, *fmt++);
            }
            continue;
        }
        if (c != '%') {
            fmt++;
            ((void (*)(FmtOut_w607 *, char))string_put_char)(&out, c);
            continue;
        }
        start = fmt;
        width = 0;
        prec = -1;
        radix = 10;
        hexoff = 'a' - 10;

        for (;;) {
            switch (*++fmt) {
            case '+':
                if (fmt[-1] != ' ') {
                    break;
                }
                flags |= F_PLUS;
                continue;
            case ' ':
                flags |= F_SPACE;
                continue;
            case '-':
                flags |= F_LEFT;
                continue;
            case '0':
                flags |= F_ZERO;
                continue;
            }
            break;
        }

        if (*fmt == '*') {
            fmt++;
            width = ARG(ap, s32);
            if (width < 0) {
                width = -width;
                flags |= F_LEFT;
            }
        } else {
            while (*fmt >= '0' && *fmt <= '9') {
                width = width * 10 + *fmt++ - '0';
            }
        }

        if (*fmt == '.') {
            fmt++;
            prec = 0;
            if (*fmt == '*') {
                fmt++;
                prec = ARG(ap, s32);
                if (prec < 0) {
                    prec = -1;
                }
            } else {
                while (*fmt >= '0' && *fmt <= '9') {
                    prec = prec * 10 + *fmt++ - '0';
                }
            }
        }

        switch (*fmt) {
        case 'h':
            if (*++fmt != 'h') {
                flags |= F_SHORT;
            } else {
                fmt++;
                flags |= F_CHAR;
            }
            break;
        case 'l':
            if (*++fmt != 'l') {
                flags |= F_LONG;
            } else {
                fmt++;
                flags |= F_LLONG;
            }
            break;
        }

        switch (*fmt) {
        case 'd':
        case 'i':
            break;
        case 'o':
            radix = 8;
            flags |= F_UNSIGNED;
            break;
        case 'u':
            flags |= F_UNSIGNED;
            break;
        case 'X':
            hexoff = 'A' - 10;
            goto hex;
        case 'p':
            flags |= F_ALT;
            prec = 8;
            goto hex;
        case 'c':
            if (prec >= 0) {
                goto bad;
            }
            {
                s32 ch = ARG(ap, s32);
                if (flags & F_LEFT) {
                    ((void (*)(FmtOut_w607 *, char))string_put_char)(&out, ch);
                    string_fill_char((SBuf_w189 *)&out, ' ', width - 1);
                } else {
                    string_fill_char((SBuf_w189 *)&out, (flags & F_ZERO) ? '0' : ' ', width - 1);
                    ((void (*)(FmtOut_w607 *, char))string_put_char)(&out, ch);
                }
            }
            fmt++;
            continue;
        case 's':
            {
                s32 k = 0;
                const char *s = ARG(ap, const char *);
                if (prec < 0) {
                    while (s[k]) {
                        k++;
                    }
                } else {
                    while (k < prec && s[k]) {
                        k++;
                    }
                }
                width -= k;
                if (flags & F_LEFT) {
                    string_put_string((SBuf_w189 *)&out, s, k);
                    string_fill_char((SBuf_w189 *)&out, ' ', width);
                } else {
                    string_fill_char((SBuf_w189 *)&out, (flags & F_ZERO) ? '0' : ' ', width);
                    string_put_string((SBuf_w189 *)&out, s, k);
                }
            }
            fmt++;
            continue;
        case '%':
            if (start + 1 == fmt) {
                ((void (*)(FmtOut_w607 *, char))string_put_char)(&out, *fmt++);
                continue;
            }
        default:
        bad:
            string_put_string((SBuf_w189 *)&out, start, fmt - start);
            continue;
        case 'x':
        hex:
            radix = 16;
            flags |= F_UNSIGNED;
            break;
        }

        nprefix = 0;
        if (flags & F_LEFT) {
            flags &= ~F_ZERO;
        }
        if (prec < 0) {
            prec = 1;
        } else {
            flags &= ~F_ZERO;
        }

        if (flags & F_UNSIGNED) {
            if (flags & F_CHAR) {
                val = (u8)ARG(ap, u32);
            } else if (flags & F_SHORT) {
                val = (u16)ARG(ap, u32);
            } else if (flags & F_LLONG) {
                val = ARG(ap, u64);
            } else {
                val = ARG(ap, u32);
            }
            flags &= ~(F_PLUS | F_SPACE);
            if (flags & F_ALT) {
                if (radix == 16) {
                    if (val != 0) {
                        prefix[0] = hexoff + ('x' - 'a' + 10);
                        prefix[1] = '0';
                        nprefix = 2;
                    }
                } else if (radix == 8) {
                    prefix[0] = '0';
                    nprefix = 1;
                }
            }
        } else {
            if (flags & F_CHAR) {
                val = (s8)ARG(ap, s32);
            } else if (flags & F_SHORT) {
                val = (s16)ARG(ap, s32);
            } else if (flags & F_LLONG) {
                val = ARG(ap, u64);
            } else {
                val = ARG(ap, s32);
            }
            if ((val >> 32) & 0x80000000) {
                val = ~val + 1;
                prefix[0] = '-';
                nprefix = 1;
            } else if (val != 0 || prec != 0) {
                if (flags & F_PLUS) {
                    prefix[0] = '+';
                    nprefix = 1;
                } else if (flags & F_SPACE) {
                    prefix[0] = ' ';
                    nprefix = 1;
                }
            }
        }

        n = 0;
        switch (radix) {
        case 8:
            while (val != 0) {
                s32 d = val & 7;
                val >>= 3;
                digits[n++] = d + '0';
            }
            break;
        case 10:
            if ((val >> 32) == 0) {
                u32 v = val;
                while (v != 0) {
                    u32 q = v / 10;
                    s32 d = v - q * 10;
                    v = q;
                    digits[n++] = d + '0';
                }
            } else {
                while (val != 0) {
                    u64 q = val / 10;
                    s32 d = val - q * 10;
                    val = q;
                    digits[n++] = d + '0';
                }
            }
            break;
        case 16:
            while (val != 0) {
                s32 d = val & 0xf;
                val >>= 4;
                if (d < 10) {
                    d += '0';
                } else {
                    d += hexoff;
                }
                digits[n++] = d;
            }
            break;
        }

        if (nprefix > 0 && prefix[0] == '0') {
            nprefix = 0;
            digits[n++] = '0';
        }

        {
            s32 zeros = prec - n;
            if (flags & F_ZERO) {
                s32 room = width - n - nprefix;
                if (zeros < room) {
                    zeros = room;
                }
            }
            if (zeros > 0) {
                width -= zeros;
            }
            width -= nprefix + n;
            if (!(flags & F_LEFT)) {
                string_fill_char((SBuf_w189 *)&out, ' ', width);
            }
            while (nprefix > 0) {
                ((void (*)(FmtOut_w607 *, char))string_put_char)(&out, prefix[--nprefix]);
            }
            string_fill_char((SBuf_w189 *)&out, '0', zeros);
            while (n > 0) {
                ((void (*)(FmtOut_w607 *, char))string_put_char)(&out, digits[--n]);
            }
            if (flags & F_LEFT) {
                string_fill_char((SBuf_w189 *)&out, ' ', width);
            }
        }
        fmt++;
    }

    if (out.rem != 0) {
        *out.p = 0;
    } else if (len != 0) {
        out.base[len - 1] = 0;
    }
    return out.p - out.base;
}
#pragma thumb reset

