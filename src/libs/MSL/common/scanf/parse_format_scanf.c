#include <nitro/types.h>

typedef struct UnkSpec_020e2b68 {
    u8 skip;     /* 0x0 */
    u8 hasWidth; /* 0x1 */
    u8 len;      /* 0x2 */
    u8 conv;     /* 0x3 */
    int width;   /* 0x4 */
    u8 set[32];  /* 0x8 */
} UnkSpec_020e2b68;

extern const u16 __ctype_mapC[];
extern const UnkSpec_020e2b68 data_02102f5c;

#define IS_DIGIT_020e2b68(c) ((c) >= 0x80 ? 0 : (__ctype_mapC[c] & 8))
#define SETBIT_020e2b68(set, c) ((set)[(u8)(c) >> 3] |= (u8)(1 << ((c) & 7)))

#pragma thumb on

const u8 *parse_format_scanf(const u8 *s, UnkSpec_020e2b68 *out)
{
    UnkSpec_020e2b68 sp = data_02102f5c;
    u8 c = *++s;
    int more;

    if (c == '%') {
        sp.conv = c;
        *out = sp;
        return s + 1;
    }
    if (c == '*') {
        c = *++s;
        sp.skip = 1;
    }
    if (IS_DIGIT_020e2b68(c)) {
        sp.width = 0;
        do {
            sp.width = (c - '0') + sp.width * 10;
            c = *++s;
        } while (IS_DIGIT_020e2b68(c));
        if (sp.width == 0) {
            sp.conv = 0xff;
            *out = sp;
            return s + 1;
        }
        sp.hasWidth = 1;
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
            sp.len = 7;
            c = *++s;
        }
        break;
    case 'L':
        sp.len = 9;
        break;
    case 'j':
        sp.len = 4;
        break;
    case 't':
        sp.len = 6;
        break;
    case 'z':
        sp.len = 5;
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
        }
        break;
    case 'a':
    case 'A':
    case 'e':
    case 'E':
    case 'f':
    case 'F':
    case 'g':
    case 'G':
        if (sp.len == 1 || sp.len == 2 || (u8)(sp.len + 252) <= 3) {
            sp.conv = 0xff;
        } else if (sp.len == 3) {
            sp.len = 8;
        }
        break;
    case 'p':
        sp.len = 3;
        sp.conv = 'x';
        break;
    case 'c':
        if (sp.len == 3) {
            sp.len = 10;
        } else if (sp.len != 0) {
            sp.conv = 0xff;
        }
        break;
    case 's': {
        int i;
        u8 *p;
        if (sp.len == 3) {
            sp.len = 10;
        } else if (sp.len != 0) {
            sp.conv = 0xff;
        }
        for (i = 32, p = sp.set; i > 0; i--) {
            *p++ = 0xff;
        }
        sp.set[1] = 0xc1;
        sp.set[4] = 0xfe;
        break;
    }
    case '[': {
        int end;
        int inv;
        int ch;
        if (sp.len == 3) {
            sp.len = 10;
        } else if (sp.len != 0) {
            sp.conv = 0xff;
        }
        ch = *++s;
        inv = 0;
        if (ch == '^') {
            ch = *++s;
            inv = 1;
        }
        if (ch == ']') {
            SETBIT_020e2b68(sp.set, ']');
            ch = *++s;
        }
        while (ch != 0 && ch != ']') {
            SETBIT_020e2b68(sp.set, ch);
            if (s[1] == '-' && (end = s[2]) != 0 && end != ']') {
                for (ch++; ch <= end; ch++) {
                    SETBIT_020e2b68(sp.set, ch);
                }
                s += 3;
                ch = *s;
            } else {
                ch = *++s;
            }
        }
        if (ch == 0) {
            sp.conv = 0xff;
        } else if (inv) {
            int i;
            u8 *p;
            for (i = 32, p = sp.set; i > 0; i--) {
                *p = ~*p;
                p++;
            }
        }
        break;
    }
    case 'n':
        break;
    default:
        sp.conv = 0xff;
        break;
    }
    *out = sp;
    return s + 1;
}

#pragma thumb reset
