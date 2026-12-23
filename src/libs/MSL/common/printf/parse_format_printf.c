#include <nitro/types.h>

typedef struct UnkSpec_020e13d0 {
    u8 just;    /* 0x0 */
    u8 sign;    /* 0x1 */
    u8 hasPrec; /* 0x2 */
    u8 alt;     /* 0x3 */
    u8 len;     /* 0x4 */
    u8 conv;    /* 0x5 */
    u8 pad6[2];
    int width;  /* 0x8 */
    int prec;   /* 0xc */
} UnkSpec_020e13d0;

extern const u16 __ctype_mapC[];

#define IS_DIGIT(c) ((c) < 0x80 ? (__ctype_mapC[c] & 8) : 0)

#pragma thumb on

const u8 *parse_format_printf(const u8 *fmt, char **ap, UnkSpec_020e13d0 *out) {
    UnkSpec_020e13d0 sp;
    const u8 *s;
    u8 c;
    int more;

    sp.just = 1;
    sp.sign = 0;
    sp.hasPrec = 0;
    sp.alt = 0;
    sp.len = 0;
    sp.width = 0;
    sp.prec = 0;
    s = fmt + 1;
    c = *s;
    if (c == '%') {
        sp.conv = c;
        *out = sp;
        return s + 1;
    }
    for (;;) {
        more = 1;
        switch (c) {
        case '-':
            sp.just = 0;
            break;
        case '+':
            sp.sign = 1;
            break;
        case ' ':
            if (sp.sign != 1) {
                sp.sign = 2;
            }
            break;
        case '#':
            sp.alt = 1;
            break;
        case '0':
            if (sp.just != 0) {
                sp.just = 2;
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
        sp.width = *(int *)(*ap - 4);
        if (sp.width < 0) {
            sp.just = 0;
            sp.width = -sp.width;
        }
        c = *++s;
    } else {
        while (IS_DIGIT(c)) {
            sp.width = (c - '0') + sp.width * 10;
            c = *++s;
        }
    }
    if (sp.width > 0x1fd) {
        sp.conv = 0xff;
        *out = sp;
        return s + 1;
    }
    if (c == '.') {
        c = *++s;
        sp.hasPrec = 1;
        if (c == '*') {
            *ap += 4;
            sp.prec = *(int *)(*ap - 4);
            if (sp.prec < 0) {
                sp.hasPrec = 0;
            }
            c = *++s;
        } else {
            while (IS_DIGIT(c)) {
                sp.prec = (c - '0') + sp.prec * 10;
                c = *++s;
            }
        }
    }
    more = 1;
    switch (c) {
    case 'h':
        sp.len = 2;
        if (s[1] == 'h') {
            sp.len = 1;
            c = *++s;
        }
        break;
    case 'l':
        sp.len = 3;
        if (s[1] == 'l') {
            sp.len = 4;
            c = *++s;
        }
        break;
    case 'L':
        sp.len = 9;
        break;
    case 'j':
        sp.len = 6;
        break;
    case 't':
        sp.len = 8;
        break;
    case 'z':
        sp.len = 7;
        break;
    default:
        more = 0;
        break;
    }
    if (more) {
        c = *++s;
    }
    sp.conv = c;
    switch (c) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (sp.len == 9) {
            sp.conv = 0xff;
            break;
        }
        if (sp.hasPrec == 0) {
            sp.prec = 1;
        } else if (sp.just == 2) {
            sp.just = 1;
        }
        break;
    case 'f':
    case 'F':
        if (sp.len == 2 || sp.len == 6 || sp.len == 7 || sp.len == 8 || sp.len == 4) {
            sp.conv = 0xff;
            break;
        }
        if (sp.hasPrec == 0) {
            sp.prec = 6;
        }
        break;
    case 'a':
    case 'A':
        if (sp.hasPrec == 0) {
            sp.prec = 13;
        }
        if (sp.len == 2 || sp.len == 6 || sp.len == 7 || sp.len == 8 || sp.len == 4 || sp.len == 1) {
            sp.conv = 0xff;
            break;
        }
        break;
    case 'g':
    case 'G':
        if (sp.prec == 0) {
            sp.prec = 1;
        }
    case 'e':
    case 'E':
        if (sp.len == 2 || sp.len == 1 || sp.len == 6 || sp.len == 7 || sp.len == 8 || sp.len == 4) {
            sp.conv = 0xff;
            break;
        }
        if (sp.hasPrec == 0) {
            sp.prec = 6;
        }
        break;
    case 'p':
        sp.conv = 'x';
        sp.alt = 1;
        sp.len = 3;
        sp.prec = 8;
        break;
    case 'c':
        if (sp.len == 3) {
            sp.len = 5;
        } else if (sp.hasPrec != 0 || sp.len != 0) {
            sp.conv = 0xff;
            break;
        }
        break;
    case 's':
        if (sp.len == 3) {
            sp.len = 5;
        } else if (sp.len != 0) {
            sp.conv = 0xff;
            break;
        }
        break;
    case 'n':
        if (sp.len == 9) {
            sp.conv = 0xff;
            break;
        }
        break;
    default:
        sp.conv = 0xff;
        break;
    }
    *out = sp;
    return s + 1;
}

#pragma thumb reset
