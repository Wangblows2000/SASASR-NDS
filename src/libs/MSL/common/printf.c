#include <nitro/types.h>
#include "libs/MSL/common/printf.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/arm/abort_exit.h"
#include "libs/MSL/common/ansi_fp.h"
#include "libs/MSL/common/direct_io.h"
#include "libs/MSL/common/file_pos.h"
#include "libs/MSL/common/mbstring.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/secure_error.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/wchar_io.h"
#include "libs/MSL/math/s_fabs.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroWiFi/CPS/network.h"

#define IS_DIGIT(c) ((c) < 0x80 ? (__ctype_mapC[c] & 8) : 0)

#pragma thumb on

const u8 *parse_format_printf(const u8 *fmt, char **ap, print_format *out) {
    print_format sp;
    const u8 *s;
    u8 c;
    int more;

    sp.justification_options = 1;
    sp.sign_options = 0;
    sp.precision_specified = 0;
    sp.alternate_form = 0;
    sp.argument_options = 0;
    sp.field_width = 0;
    sp.precision = 0;
    s = fmt + 1;
    c = *s;
    if (c == '%') {
        sp.conversion_char = c;
        *out = sp;
        return s + 1;
    }
    for (;;) {
        more = 1;
        switch (c) {
        case '-':
            sp.justification_options = 0;
            break;
        case '+':
            sp.sign_options = 1;
            break;
        case ' ':
            if (sp.sign_options != 1) {
                sp.sign_options = 2;
            }
            break;
        case '#':
            sp.alternate_form = 1;
            break;
        case '0':
            if (sp.justification_options != 0) {
                sp.justification_options = 2;
            }
            break;
        default:
            more = 0;
            break;
        }
        if (!more) {
            break;
        }
        c = *++s;
    }
    if (c == '*') {
        *ap += 4;
        sp.field_width = *(int *)(*ap - 4);
        if (sp.field_width < 0) {
            sp.justification_options = 0;
            sp.field_width = -sp.field_width;
        }
        c = *++s;
    } else {
        while (IS_DIGIT(c)) {
            sp.field_width = (c - '0') + sp.field_width * 10;
            c = *++s;
        }
    }
    if (sp.field_width > 0x1fd) {
        sp.conversion_char = 0xff;
        *out = sp;
        return s + 1;
    }
    if (c == '.') {
        c = *++s;
        sp.precision_specified = 1;
        if (c == '*') {
            *ap += 4;
            sp.precision = *(int *)(*ap - 4);
            if (sp.precision < 0) {
                sp.precision_specified = 0;
            }
            c = *++s;
        } else {
            while (IS_DIGIT(c)) {
                sp.precision = (c - '0') + sp.precision * 10;
                c = *++s;
            }
        }
    }
    more = 1;
    switch (c) {
    case 'h':
        sp.argument_options = 2;
        if (s[1] == 'h') {
            sp.argument_options = 1;
            c = *++s;
        }
        break;
    case 'l':
        sp.argument_options = 3;
        if (s[1] == 'l') {
            sp.argument_options = 4;
            c = *++s;
        }
        break;
    case 'L':
        sp.argument_options = 9;
        break;
    case 'j':
        sp.argument_options = 6;
        break;
    case 't':
        sp.argument_options = 8;
        break;
    case 'z':
        sp.argument_options = 7;
        break;
    default:
        more = 0;
        break;
    }
    if (more) {
        c = *++s;
    }
    sp.conversion_char = c;
    switch (c) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (sp.argument_options == 9) {
            sp.conversion_char = 0xff;
            break;
        }
        if (sp.precision_specified == 0) {
            sp.precision = 1;
        } else if (sp.justification_options == 2) {
            sp.justification_options = 1;
        }
        break;
    case 'f':
    case 'F':
        if (sp.argument_options == 2 || sp.argument_options == 6 || sp.argument_options == 7 || sp.argument_options == 8 || sp.argument_options == 4) {
            sp.conversion_char = 0xff;
            break;
        }
        if (sp.precision_specified == 0) {
            sp.precision = 6;
        }
        break;
    case 'a':
    case 'A':
        if (sp.precision_specified == 0) {
            sp.precision = 13;
        }
        if (sp.argument_options == 2 || sp.argument_options == 6 || sp.argument_options == 7 || sp.argument_options == 8 || sp.argument_options == 4 || sp.argument_options == 1) {
            sp.conversion_char = 0xff;
            break;
        }
        break;
    case 'g':
    case 'G':
        if (sp.precision == 0) {
            sp.precision = 1;
        }
    case 'e':
    case 'E':
        if (sp.argument_options == 2 || sp.argument_options == 1 || sp.argument_options == 6 || sp.argument_options == 7 || sp.argument_options == 8 || sp.argument_options == 4) {
            sp.conversion_char = 0xff;
            break;
        }
        if (sp.precision_specified == 0) {
            sp.precision = 6;
        }
        break;
    case 'p':
        sp.conversion_char = 'x';
        sp.alternate_form = 1;
        sp.argument_options = 3;
        sp.precision = 8;
        break;
    case 'c':
        if (sp.argument_options == 3) {
            sp.argument_options = 5;
        } else if (sp.precision_specified != 0 || sp.argument_options != 0) {
            sp.conversion_char = 0xff;
            break;
        }
        break;
    case 's':
        if (sp.argument_options == 3) {
            sp.argument_options = 5;
        } else if (sp.argument_options != 0) {
            sp.conversion_char = 0xff;
            break;
        }
        break;
    case 'n':
        if (sp.argument_options == 9) {
            sp.conversion_char = 0xff;
            break;
        }
        break;
    default:
        sp.conversion_char = 0xff;
        break;
    }
    *out = sp;
    return s + 1;
}

/* 32-bit integer -> text, written backwards from end; returns the start */
char *long2str(s32 num, char *end, print_format spec) {
    int n;
    u32 base;
    int digits;
    char *p;
    int neg;

    neg = 0;
    p = end;
    *--p = 0;
    digits = 0;
    if (num == 0 && spec.precision == 0 && !(spec.alternate_form && spec.conversion_char == 'o')) {
        return p;
    }
    switch (spec.conversion_char) {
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
        spec.sign_options = 0;
        break;
    case 'u':
        base = 10;
        spec.sign_options = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        spec.sign_options = 0;
        break;
    }
    do {
        n = (u32)num % base;
        num = (u32)num / base;
        if (n < 10) {
            n += '0';
        } else if (spec.conversion_char == 'x') {
            n += 'a' - 10;
        } else {
            n += 'A' - 10;
        }
        *--p = n;
        digits++;
    } while (num != 0);
    if (base == 8 && spec.alternate_form && *(u8 *)p != '0') {
        *--p = '0';
        digits++;
    }
    if (spec.justification_options == 2) {
        spec.precision = spec.field_width;
        if (neg || spec.sign_options) {
            spec.precision--;
        }
        if (base == 16 && spec.alternate_form) {
            spec.precision -= 2;
        }
    }
    if (end - p + spec.precision > 0x1fd) {
        return NULL;
    }
    while (digits < spec.precision) {
        *--p = '0';
        digits++;
    }
    if (base == 16 && spec.alternate_form) {
        *--p = spec.conversion_char;
        *--p = '0';
    }
    if (neg) {
        *--p = '-';
    } else if (spec.sign_options == 1) {
        *--p = '+';
    } else if (spec.sign_options == 2) {
        *--p = ' ';
    }
    return p;
}

/* 64-bit integer -> text, written backwards from end; returns the start */
char *longlong2str(s64 num, char *end, print_format spec) {
    int n;
    u64 base;
    int digits;
    char *p;
    int neg;

    neg = 0;
    p = end;
    *--p = 0;
    digits = 0;
    if (num == 0 && spec.precision == 0 && !(spec.alternate_form && spec.conversion_char == 'o')) {
        return p;
    }
    switch (spec.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if ((u64)num != 0x8000000000000000ULL) {
                num = -num;
            }
            neg = 1;
        }
        break;
    case 'o':
        base = 8;
        spec.sign_options = 0;
        break;
    case 'u':
        base = 10;
        spec.sign_options = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        spec.sign_options = 0;
        break;
    }
    do {
        n = (u64)num % base;
        num = (u64)num / base;
        if (n < 10) {
            n += '0';
        } else if (spec.conversion_char == 'x') {
            n += 'a' - 10;
        } else {
            n += 'A' - 10;
        }
        *--p = n;
        digits++;
    } while (num != 0);
    if (base == 8 && spec.alternate_form && *(u8 *)p != '0') {
        *--p = '0';
        digits++;
    }
    if (spec.justification_options == 2) {
        spec.precision = spec.field_width;
        if (neg || spec.sign_options) {
            spec.precision--;
        }
        if (base == 16 && spec.alternate_form) {
            spec.precision -= 2;
        }
    }
    if (end - p + spec.precision > 0x1fd) {
        return NULL;
    }
    while (digits < spec.precision) {
        *--p = '0';
        digits++;
    }
    if (base == 16 && spec.alternate_form) {
        *--p = spec.conversion_char;
        *--p = '0';
    }
    if (neg) {
        *--p = '-';
    } else if (spec.sign_options == 1) {
        *--p = '+';
    } else if (spec.sign_options == 2) {
        *--p = ' ';
    }
    return p;
}

#pragma opt_lifetimes off

#define xb ((u8 *)&x)

char *double2hex(double x, char *end, Spec_020e1abc spec) {
    s32 prec = spec.prec;
    u8 conv = spec.conv;
    u8 alt = spec.alt;
    u8 sign_mode = spec.sign_mode;
    double v = x;
    Spec_020e1abc es;
    decimal dec;
    decform form;
    s32 e;
    s32 i;
    s32 n;
    char *p;
    u8 c;
    s32 bit;

    if (prec > 0x1fd) {
        return NULL;
    }
    (*(u8 *)&form.style) = 0;
    form.digits = 0x20;
    __num2dec(&form, v, &dec);
    switch (dec.sig.text[0]) {
    case '0':
        dec.exp = 0;
        break;
    case 'I': {
        char *q;
        if ((*(u8 *)&dec.sign)) {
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
        if ((*(u8 *)&dec.sign)) {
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
    p = ((char * (*)(s32, char *, Spec_020e1abc))long2str)(e, end, es);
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
    if (fabs(v) != 0.0) {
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
    if ((*(u8 *)&dec.sign)) {
        *--p = '-';
    } else if (sign_mode == 1) {
        *--p = '+';
    } else if (sign_mode == 2) {
        *--p = ' ';
    }
    return p;
}

#pragma thumb reset
#pragma opt_lifetimes reset

#pragma thumb on
void round_decimal(decimal *d, int n) {
    u8 *p;
    u8 *q;
    u8 c;
    int carry;

    if (n < 0) {
    zero:
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = '0';
        return;
    }
    if (n >= d->sig.length) {
        return;
    }
    p = (u8 *)((u32)d->sig.text + n) + 1;
    c = *--p - '0';
    if (c == 5) {
        q = d->sig.text + d->sig.length;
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
        d->sig.length = 1;
        d->sig.text[0] = '1';
        return;
    }
    if (n == 0) {
        goto zero;
    }
    d->sig.length = n;
}
#pragma thumb reset

static inline int IsUpper(int c) {
    if (c < 0 || c >= 0x80) {
        return 0;
    }
    return __ctype_mapC[c] & 0x200;
}

#pragma thumb on

/* double -> text for %e %f %g, written backwards from end; returns the start */
char *float2str(double x, char *end, Spec_020e1e90 spec) {
    s32 prec = spec.prec;
    u8 conv = spec.conv;
    u8 alt = spec.alt;
    u8 sign_mode = spec.sign_mode;
    decimal dec;
    decform form;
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
    (*(u8 *)&form.style) = 0;
    form.digits = 0x20;
    __num2dec(&form, x, &dec);
    q = dec.sig.text + dec.sig.length;
    while (dec.sig.length > 1 && *--q == '0') {
        dec.sig.length--;
        dec.exp++;
    }
    switch (dec.sig.text[0]) {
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
        if ((*(u8 *)&dec.sign)) {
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

    dec.exp += (s16)(dec.sig.length - 1);
    p = end;
    *--p = 0;
    switch (conv) {
    case 'g':
    case 'G':
        if (dec.sig.length > prec) {
            round_decimal(&dec, prec);
        }
        if (dec.exp < -4 || dec.exp >= prec) {
            if (alt) {
                prec = prec - 1;
            } else {
                prec = dec.sig.length - 1;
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
            prec = dec.sig.length - (dec.exp + 1);
            if (prec < 0) {
                prec = 0;
            }
        }
        goto ffmt;
    case 'e':
    case 'E':
    efmt:
        if (dec.sig.length > prec + 1) {
            round_decimal(&dec, prec + 1);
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
        if (dec.sig.length < prec + 1) {
            for (i = prec + 2 - dec.sig.length; --i != 0;) {
                *--p = '0';
            }
        }
        i = dec.sig.length;
        q = dec.sig.text + dec.sig.length;
        while (--i != 0) {
            *--p = *--q;
        }
        if (prec != 0 || alt) {
            *--p = '.';
        }
        *--p = dec.sig.text[0];
        if ((*(u8 *)&dec.sign)) {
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
        frac = dec.sig.length - dec.exp - 1;
        if (frac < 0) {
            frac = 0;
        }
        if (frac > prec) {
            round_decimal(&dec, dec.sig.length - (frac - prec));
            frac = dec.sig.length - dec.exp - 1;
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
        q = dec.sig.text + dec.sig.length;
        zeros = prec - frac;
        for (k = 0; k < zeros; k++) {
            *--p = '0';
        }
        for (i = 0; i < frac && i < dec.sig.length; i++) {
            *--p = *--q;
        }
        for (; i < frac; i++) {
            *--p = '0';
        }
        if (prec != 0 || alt) {
            *--p = '.';
        }
        if (ints != 0) {
            for (i = 0; i < ints - dec.sig.length; i++) {
                *--p = '0';
            }
            for (; i < ints; i++) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if ((*(u8 *)&dec.sign)) {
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

#define ARG(T) (*(T *)((ap += sizeof(T)) - sizeof(T)))

#pragma thumb on

s32 __pformatter(UnkWrite_020e2334 write, void *arg, const u8 *fmt, u8 *ap, s32 secure) {
    int written;
    int total;
    s32 num;
    s64 num64;
    double fnum;
    const u8 *start;
    int n;
    u8 *p;
    u8 *q;
    u8 fill;
    u8 pad;
    print_format spec;
    u8 buf[0x200];

    fill = ' ';
    total = 0;
    while (*fmt) {
        if (!(start = strchr(fmt, '%'))) {
            n = strlen(fmt);
            total += n;
            if (n && !write(arg, fmt, n)) {
                return -1;
            }
            break;
        }
        n = start - fmt;
        total += n;
        if (n && !write(arg, fmt, n)) {
            return -1;
        }
        fmt = parse_format_printf(start, (char **)&ap, &spec);
        switch (spec.conversion_char) {
        case 'd':
        case 'i':
            if (spec.argument_options == 3) {
                num = ARG(s32);
            } else if (spec.argument_options == 4) {
                num64 = ARG(s64);
            } else if (spec.argument_options == 6) {
                num64 = ARG(s64);
            } else if (spec.argument_options == 7) {
                num = ARG(u32);
            } else if (spec.argument_options == 8) {
                num = ARG(int);
            } else {
                num = ARG(s32);
            }
            if (spec.argument_options == 2) {
                num = (s16)num;
            }
            if (spec.argument_options == 1) {
                num = (s8)num;
            }
            if (spec.argument_options == 4 || spec.argument_options == 6) {
                if (!(p = longlong2str(num64, buf + 0x200, spec))) {
                    goto error;
                }
            } else {
                if (!(p = long2str(num, buf + 0x200, spec))) {
                    goto error;
                }
            }
            n = buf + 0x200 - 1 - p;
            break;
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (spec.argument_options == 3) {
                num = ARG(u32);
            } else if (spec.argument_options == 4) {
                num64 = ARG(u64);
            } else if (spec.argument_options == 6) {
                num64 = ARG(u64);
            } else if (spec.argument_options == 7) {
                num = ARG(u32);
            } else if (spec.argument_options == 8) {
                num = ARG(s32);
            } else {
                num = ARG(unsigned int);
            }
            if (spec.argument_options == 2) {
                num = (u16)num;
            }
            if (spec.argument_options == 1) {
                num = (u8)num;
            }
            if (spec.argument_options == 4 || spec.argument_options == 6) {
                if (!(p = longlong2str(num64, buf + 0x200, spec))) {
                    goto error;
                }
            } else {
                if (!(p = long2str(num, buf + 0x200, spec))) {
                    goto error;
                }
            }
            n = buf + 0x200 - 1 - p;
            break;
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (spec.argument_options == 9) {
                fnum = ARG(long double);
            } else {
                fnum = ARG(double);
            }
            if (!(p = ((u8 * (*)(double, u8 *, print_format))float2str)(fnum, buf + 0x200, spec))) {
                goto error;
            }
            n = buf + 0x200 - 1 - p;
            break;
        case 'a':
        case 'A':
            if (spec.argument_options == 9) {
                fnum = ARG(long double);
            } else {
                fnum = ARG(double);
            }
            if (!(p = ((u8 * (*)(double, u8 *, print_format))double2hex)(fnum, buf + 0x200, spec))) {
                goto error;
            }
            n = buf + 0x200 - 1 - p;
            break;
        case 's':
            if (spec.argument_options == 5) {
                const u16 *ws = ARG(const u16 *);
                if (secure && ws == NULL) {
                    __msl_runtime_constraint_violation_s(0, 0, (void *)-1);
                    return -1;
                }
                if (ws == NULL) {
                    ws = data_02114058;
                }
                p = buf;
                if (((s32 (*)(u8 *, const u16 *, u32))wcstombs)(p, ws, 0x200) < 0) {
                    goto error;
                }
            } else {
                p = ARG(u8 *);
            }
            if (secure && p == NULL) {
                __msl_runtime_constraint_violation_s(0, 0, (void *)-1);
                return -1;
            }
            if (p == NULL) {
                p = (u8 *)data_0211405c;
            }
            if (spec.alternate_form) {
                n = *p++;
                if (spec.precision_specified && n > spec.precision) {
                    n = spec.precision;
                }
            } else if (spec.precision_specified) {
                n = spec.precision;
                if ((q = memchr(p, 0, n)) != NULL) {
                    n = q - p;
                }
            } else {
                n = strlen(p);
            }
            break;
        case 'n': {
            void *dst = ARG(void *);
            if (secure) {
                __msl_runtime_constraint_violation_s(0, 0, (void *)-1);
                return -1;
            }
            switch (spec.argument_options) {
            case 0:
                *(int *)dst = total;
                break;
            case 2:
                *(s16 *)dst = total;
                break;
            case 3:
                *(s32 *)dst = total;
                break;
            case 6:
                *(s64 *)dst = total;
                break;
            case 7:
                *(u32 *)dst = total;
                break;
            case 8:
                *(s32 *)dst = total;
                break;
            case 4:
                *(s64 *)dst = total;
                break;
            }
            continue;
        }
        case 'c':
            p = buf;
            *p = ARG(int);
            n = 1;
            break;
        case '%':
            p = buf;
            *p = '%';
            n = 1;
            break;
        case 0xff:
        default:
        error:
            n = strlen(start);
            if (n && !write(arg, start, n)) {
                return -1;
            }
            return total + n;
        }
        written = n;
        if (spec.justification_options != 0) {
            fill = (spec.justification_options == 2) ? '0' : ' ';
            if ((*p == '+' || *p == '-' || *p == ' ') && fill == '0') {
                if (!write(arg, p, 1)) {
                    return -1;
                }
                p++;
                n--;
            }
            if (spec.justification_options == 2 && (spec.conversion_char == 'a' || spec.conversion_char == 'A')) {
                if (n < 2) {
                    return -1;
                }
                if (!write(arg, p, 2)) {
                    return -1;
                }
                p += 2;
                n -= 2;
            }
            while (written < spec.field_width) {
                if (!write(arg, &fill, 1)) {
                    return -1;
                }
                written++;
            }
        }
        if (n && !write(arg, p, n)) {
            return -1;
        }
        if (spec.justification_options == 0) {
            while (written < spec.field_width) {
                pad = ' ';
                if (!write(arg, &pad, 1)) {
                    return -1;
                }
                written++;
            }
        }
        total += written;
    }
    return total;
}

s32 __FileWrite(s32 p0, s32 p1, s32 p2) {
    s32 t0 = __fwrite((const void *)p1, 1, p2, (UnkStream_020e0b44 *)p0);
    s32 v1 = (s32)p0;
    if ((s32)p2 != t0) {
        v1 = 0;
    }
    return v1;
}

s32 __StringWrite(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
    s32 v2 = (s32)p2;
    if ((u32)(*(u32 *)((u8 *)p0 + 0x8) + (s32)p2) > (u32)t0) {
        v2 = (t0 - t1);
    }
    ((s32 (*)())memcpy)((*(u32 *)p0 + t1), p1, v2, t1);
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + v2);
    return 1;
}

static inline W192ThreadInfo *W192_GetThread(void) {
    return (*(W192Sys *)&OSi_ThreadInfo).info;
}

s32 printf(const char *fmt, ...) {
    s32 ret;
    char *ap;

    if (fwide((UnkFile_020e49b8 *)&data_02113d64, -1) >= 0) {
        return -1;
    }
    if (!OS_TryLockMutex((W49MutexRaw *)&data_0212ca94)) {
        __cs_id[3] = W192_GetThread()->cur;
        __cs_ref[3] = 1;
    } else if (W192_GetThread()->cur == __cs_id[3]) {
        __cs_ref[3]++;
    } else {
        OS_LockMutex(&data_0212ca94);
        __cs_id[3] = W192_GetThread()->cur;
        __cs_ref[3] = 1;
    }
    ap = (char *)(((u32)&fmt & ~3) + 4);
    ret = ((s32 (*)(void *, void *, const char *, char *, u32))__pformatter)(__FileWrite, &data_02113d64, fmt, ap, 0);
    if (--__cs_ref[3] == 0) {
        OS_UnlockMutex((s32)&data_0212ca94);
    }
    return ret;
}

u32 vsnprintf(char *s, u32 n, const char *fmt, char *ap) {
    __OutStrCtrl out;
    u32 ret;

    out.CharStr = s;
    out.MaxCharCount = n;
    out.CharsWritten = 0;
    ret = ((s32 (*)(void *, void *, const char *, char *, u32))__pformatter)(__StringWrite, &out, fmt, ap, 0);
    if (s != NULL) {
        if (ret < n) {
            s[ret] = 0;
        } else if (n != 0) {
            s[n - 1] = 0;
        }
    }
    return ret;
}

void vsprintf(s32 p0, s32 p1, s32 p2) {
    vsnprintf((char *)p0, -1, (const char *)p1, (char *)p2);
}

u32 sprintf(char *s, const char *fmt, ...) {
    return vsnprintf(s, -1, fmt, (char *)(((u32)&fmt & ~3) + 4));
}
#pragma thumb reset

