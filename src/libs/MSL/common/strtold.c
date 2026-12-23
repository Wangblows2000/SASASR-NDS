#include <nitro/types.h>
#include "libs/MSL/common/strtold.h"
#include "engine/Audio/AudioUtil.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/arm/msl_math.h"
#include "libs/MSL/common/ansi_fp.h"
#include "libs/MSL/common/scanf.h"
#include "libs/MSL/math/s_fabs.h"

typedef struct UnkSrc_020e43f0 UnkSrc_020e43f0;

struct UnkSrc_020e43f0 {
    const u8 *p;
    s32 eof;
};

static inline int IsType(int c, int mask) { return (c < 0 || c >= 0x80) ? 0 : (__ctype_mapC[c] & mask); }
static inline int ToUpper(int c) { return (c < 0 || c >= 0x80) ? c : __upper_mapC[c]; }

#define IS_SPACE(c) IsType(c, 0x100)
#define IS_DIGIT(c) IsType(c, 8)
#define IS_ALPHA(c) IsType(c, 1)
#define IS_XDIGIT(c) IsType(c, 0x400)
#define FETCH() (count++, rd(ctx, 0, 0))

#pragma thumb on

double __strtold(int maxWidth, UnkReadFn_020e3a6c rd, void *ctx, int *nread, int *ovf)
{
    int hexState = 0;
    int state = 1;
    int count = 0;
    int spaces = 0;
    int c;
    decimal d = {0};
    int sign = 0;
    int expSign = 0;
    int exp = 0;
    int expAdj = 0;
    int sawSign = 0;
    u8 *p;
    u32 maxDigits;
    s32 hexExp = 0;
    int hexExpSign = 0;
    u32 digits = 0;
    int nib;
    u8 mant[8];
    double v;
    u8 b;
    u8 h;

    *ovf = 0;
    c = FETCH();

    while (count <= maxWidth && c != -1 && !(state & 0x1800)) {
        switch (state) {
        case 1:
            if (IS_SPACE(c)) {
                c = rd(ctx, 0, 0);
                spaces++;
                break;
            }
            switch (ToUpper(c)) {
            case '-':
                sign = 1;
                /* fall through */
            case '+':
                c = FETCH();
                sawSign = 1;
                break;
            case 'I':
                c = FETCH();
                state = 0x4000;
                break;
            case 'N':
                c = FETCH();
                state = 0x2000;
                break;
            default:
                state = 2;
                break;
            }
            break;

        case 0x4000: {
            int i = 1;
            UnkInf_020e3a6c model = data_02102f8c;
            while (i < 8 && model.s[i] == ToUpper(c)) {
                i++;
                c = FETCH();
            }
            if (i == 3 || i == 8) {
                v = sign ? -__float_huge : __float_huge;
                *nread = spaces + i + sawSign;
                return v;
            }
            state = 0x1000;
            break;
        }

        case 0x2000: {
            int i = 1;
            int j = 0;
            UnkNan_020e3a6c model = data_02102f84;
            char buf[32] = {0};
            while (i < 4 && model.s[i] == ToUpper(c)) {
                i++;
                c = FETCH();
            }
            if (i == 3 || i == 4) {
                if (i == 4) {
                    while (j < 32 && (IS_DIGIT(c) || IS_ALPHA(c) || c == '.')) {
                        buf[j++] = c;
                        c = FETCH();
                    }
                    if (c != ')') {
                        state = 0x1000;
                        break;
                    }
                    j++;
                }
                buf[j] = 0;
                if (sign) {
                    v = -((double (*)(const char *))nan)(buf);
                } else {
                    v = ((double (*)(const char *))nan)(buf);
                }
                *nread = spaces + i + j + sawSign;
                return v;
            }
            state = 0x1000;
            break;
        }

        case 2:
            if (c == '.') {
                state = 0x10;
                c = FETCH();
                break;
            }
            if (!IS_DIGIT(c)) {
                state = 0x1000;
                break;
            }
            if (c == '0') {
                c = FETCH();
                if (ToUpper(c) == 'X') {
                    state = 0x8000;
                    hexState = 1;
                } else {
                    state = 4;
                }
                break;
            }
            state = 8;
            break;

        case 4:
            if (c == '0') {
                c = FETCH();
                break;
            }
            state = 8;
            break;

        case 8:
            if (!IS_DIGIT(c)) {
                if (c == '.') {
                    state = 0x20;
                    c = FETCH();
                } else {
                    state = 0x40;
                }
                break;
            }
            if (d.sig.length < 20) {
                d.sig.text[d.sig.length++] = c;
            } else {
                expAdj++;
            }
            c = FETCH();
            break;

        case 0x10:
            if (!IS_DIGIT(c)) {
                state = 0x1000;
                break;
            }
            state = 0x20;
            break;

        case 0x20:
            if (!IS_DIGIT(c)) {
                state = 0x40;
                break;
            }
            if (d.sig.length < 20) {
                if (c != '0' || d.sig.length != 0) {
                    d.sig.text[d.sig.length++] = c;
                }
                expAdj--;
            }
            c = FETCH();
            break;

        case 0x40:
            if (ToUpper(c) == 'E') {
                state = 0x80;
                c = FETCH();
                break;
            }
            state = 0x800;
            break;

        case 0x80:
            if (c == '+') {
                c = FETCH();
            } else if (c == '-') {
                c = FETCH();
                expSign = 1;
            }
            state = 0x100;
            break;

        case 0x100:
            if (!IS_DIGIT(c)) {
                state = 0x1000;
                break;
            }
            if (c == '0') {
                state = 0x200;
                c = FETCH();
                break;
            }
            state = 0x400;
            break;

        case 0x200:
            if (c == '0') {
                c = FETCH();
                break;
            }
            state = 0x400;
            break;

        case 0x400:
            if (!IS_DIGIT(c)) {
                state = 0x800;
                break;
            }
            exp = exp * 10 + (c - '0');
            if (exp > 308) {
                *ovf = 1;
            }
            c = FETCH();
            break;

        case 0x8000:
            switch (hexState) {
            case 1:
                p = mant;
                __builtin__clear(p, 8);
                digits = 0;
                maxDigits = 14;
                nib = 0;
                hexState = 2;
                c = FETCH();
                break;
            case 2:
                if (c == '0') {
                    c = FETCH();
                    break;
                }
                hexState = 4;
                break;
            case 4:
                if (!IS_XDIGIT(c)) {
                    if (c == '.') {
                        hexState = 8;
                        c = FETCH();
                        break;
                    }
                    hexState = 0x10;
                    break;
                }
                if (digits < maxDigits) {
                    digits++;
                    b = p[nib / 2];
                    c = ToUpper(c);
                    h = c >= 'A' ? c - 0x37 : c - '0';
                    if (nib % 2 != 0) {
                        b |= h;
                    } else {
                        b |= (u8)(h << 4);
                    }
                    p[nib++ / 2] = b;
                    c = FETCH();
                } else {
                    c = FETCH();
                }
                break;
            case 8:
                if (!IS_XDIGIT(c)) {
                    hexState = 0x10;
                    break;
                }
                if (digits < maxDigits) {
                    b = p[nib / 2];
                    c = ToUpper(c);
                    h = c >= 'A' ? c - 0x37 : c - '0';
                    if (nib % 2 != 0) {
                        b |= h;
                    } else {
                        b |= (u8)(h << 4);
                    }
                    p[nib++ / 2] = b;
                    c = FETCH();
                } else {
                    c = FETCH();
                }
                break;
            case 0x10:
                if (ToUpper(c) == 'P') {
                    hexState = 0x20;
                    c = FETCH();
                    break;
                }
                state = 0x800;
                break;
            case 0x20:
                if (c == '-') {
                    hexExpSign = 1;
                } else if (c != '+') {
                    rd(ctx, c, 1);
                    count--;
                }
                hexState = 0x40;
                c = FETCH();
                break;
            case 0x40:
                if (!IS_DIGIT(c)) {
                    state = 0x1000;
                    break;
                }
                if (c == '0') {
                    hexState = 0x80;
                    c = FETCH();
                    break;
                }
                hexState = 0x100;
                break;
            case 0x80:
                if (c == '0') {
                    c = FETCH();
                    break;
                }
                hexState = 0x100;
                break;
            case 0x100:
                if (!IS_DIGIT(c)) {
                    state = 0x800;
                    break;
                }
                hexExp = hexExp * 10 + (c - '0');
                if (exp > 32767) {
                    *ovf = 1;
                }
                c = FETCH();
                break;
            }
            break;
        }
    }

    if (state != 0x8000 ? !(state & 0xe2c) : !(count - 1 > 2 && (hexState & 0x18e))) {
        *nread = 0;
    } else {
        *nread = count - 1 + spaces;
    }
    rd(ctx, c, 1);

    if (hexState == 0) {
        int n;
        u8 *q;

        if (expSign) {
            exp = -exp;
        }
        n = d.sig.length;
        q = &d.sig.text[n];
        while (n-- && *--q == '0') {
            expAdj++;
        }
        d.sig.length = n + 1;
        if (d.sig.length == 0) {
            d.sig.text[d.sig.length++] = '0';
        }
        if (exp < -308 || exp > 308) {
            if (*ovf == 0 && d.sig.text[0] == '0' && d.sig.text[1] == 0) {
                return 0.0;
            }
            *ovf = 1;
        }
        exp += expAdj;
        if (*ovf) {
            if (expSign) {
                return 0.0;
            }
            return sign ? -__double_huge : __double_huge;
        }
        d.exp = exp;
        v = __dec2num(&d);
        if (0.0 != v && v < 2.2250738585072014e-308) {
            *ovf = 1;
        } else if (v > 1.7976931348623157e308) {
            *ovf = 1;
            v = __double_huge;
        }
        if (sign && (state & 0xe2c)) {
            v = -v;
        }
        return v;
    } else {
        double r;
        u32 i;
        u32 bit;
        u32 pos;
        u32 e;
        int k;
        u8 *out = (u8 *)&r;

        if (hexExpSign) {
            hexExp = -hexExp;
        }
        hexExp += digits * 4;
        for (i = 0; i < 4 && !((0x80 >> i) & mant[0]); i++) {
            hexExp--;
        }
        hexExp--;
        i++;
        if (i != 0) {
            u8 carry = 0;
            p = &mant[7];
            while (p >= mant) {
                b = *p;
                *p = (b << i) | carry;
                carry = b >> (8 - i);
                p--;
            }
        }
        __builtin__clear(out, 8);
        pos = 12;
        for (bit = 0; bit < 52; bit += 8) {
            b = mant[bit >> 3];
            u32 s;
            if (bit + 8 > 52) {
                b &= (u8)(0xff << (52 - bit));
            }
            s = pos & 7;
            out[pos >> 3] |= (u8)(b >> s);
            pos += 8;
            out[pos >> 3] |= (u8)(b << (8 - s));
        }
        hexExp += exp + 0x3ff;
        if (hexExp & ~0x7ff) {
            *ovf = 1;
            return 0.0;
        }
        e = hexExp << 21;
        out[0] |= (u8)(e >> 25);
        out[1] |= (u8)(e >> 17);
        if (sign) {
            out[0] |= 0x80;
        }
        for (k = 0; k < 4; k++) {
            u8 t = out[k];
            out[k] = out[7 - k];
            out[7 - k] = t;
        }
        return *(double *)out;
    }
}

double strtod(const char *s, char **end) {
    int count;
    int ovf;
    UnkSrc_020e43f0 src;
    double v;

    src.eof = 0;
    src.p = (const u8 *)s;
    v = ((double (*)(u32, int (*)(UnkSrc_020e43f0 *, int, int), UnkSrc_020e43f0 *, int *, int *))__strtold)(0x7fffffff, ((int (*)(UnkSrc_020e43f0 *, int, int))__StringRead), &src, &count, &ovf);
    if (end) {
        *end = (char *)s + count;
    }
    fabs(v);
    if (ovf) {
        errno = 0x22;
    }
    return v;
}

void atof(s32 p0) {
    strtod((const char *)p0, 0);
}

#pragma thumb reset

