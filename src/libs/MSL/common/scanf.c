#include <nitro/types.h>
#include "libs/MSL/common/scanf.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/arm/abort_exit.h"
#include "libs/MSL/arm/msl_math.h"
#include "libs/MSL/common/mbstring.h"
#include "libs/MSL/common/strtold.h"
#include "libs/MSL/common/strtoul.h"

typedef struct UnkSpec_020e2e74 UnkSpec_020e2e74;
typedef struct UnkSrc_020e3678 UnkSrc_020e3678;

struct UnkSpec_020e2e74 {
    u8 skip;     /* 0x0 */
    u8 hasWidth; /* 0x1 */
    u8 len;      /* 0x2 */
    u8 conv;     /* 0x3 */
    int width;   /* 0x4 */
    u8 set[32];  /* 0x8 */
};

struct UnkSrc_020e3678 {
    const u8 *p;
    s32 eof;
};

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

static inline int IsSpace(int c)
{
    return (c < 0 || c >= 0x80) ? 0 : (__ctype_mapC[c] & 0x100);
}

/* Same test on a plain int: keeps the range check as a materialised flag. */
static inline int IsSpaceInt(int c)
{
    BOOL outside = TRUE;
    if (c >= 0 && c < 0x80) {
        outside = FALSE;
    }
    return outside ? 0 : (__ctype_mapC[c] & 0x100);
}
#define NEXT_ARG(ap, T) (*(T *)((ap += 4) - 4))
#define IN_SET(spec, c) ((spec).set[(c) >> 3] & (1 << ((c) & 7)))

#pragma thumb on

s32 __sformatter(UnkReadFn_020e2e74 rd, void *ctx, const u8 *fmt, char *ap, u32 secure)
{
    UnkSpec_020e2e74 spec;
    int num;
    int neg;
    int ovf;
    u8 c;
    int items;
    int conversions;
    int base;
    int ch = 0;
    s32 lval = 0;
    u32 ulval = 0;
    s64 llval = 0;
    u64 ullval = 0;
    double dval;
    char *dst;
    u32 maxElem;
    int terminate;
    int valid;
    int total;
    int fc;

    valid = 0;
    maxElem = 0;
    terminate = 0;
    items = 0;
    conversions = 0;
    total = 0;

    while ((fc = *fmt) != 0) {
        if (IsSpaceInt(fc)) {
            do {
                fc = *++fmt;
            } while (IsSpaceInt(fc));
            if (!terminate) {
                while (IsSpace(c = rd(ctx, 0, 0))) {
                    total++;
                }
                if (c == -1) {
                    if (!secure) {
                        goto exit;
                    }
                    terminate = 1;
                }
                rd(ctx, c, 1);
            }
            continue;
        }
        if (fc != '%' && !terminate) {
            c = rd(ctx, 0, 0);
            if (fc != c) {
                rd(ctx, c, 1);
                terminate = 1;
                if (!secure) {
                    goto exit;
                }
                fmt++;
                continue;
            }
            total++;
            fmt++;
            continue;
        }

        fmt = parse_format_scanf(fmt, (UnkSpec_020e2b68 *)&spec);
        if (!spec.skip && spec.conv != '%') {
            dst = NEXT_ARG(ap, char *);
        } else {
            dst = 0;
        }
        if (spec.conv != 'n' && !terminate) {
            if (rd(ctx, 0, 2)) {
                if (!secure) {
                    goto exit;
                }
                terminate = 1;
            }
        }

        switch (spec.conv) {
        case 'd':
            base = 10;
            goto signed_int;
        case 'i':
            base = 0;
        signed_int:
            if (terminate) {
                lval = 0;
                llval = 0;
            } else {
                if (spec.len == 7 || spec.len == 4) {
                    ullval = __strtoull(base, spec.width, rd, ctx, &num, &neg, &ovf);
                } else {
                    ulval = __strtoul(base, spec.width, rd, ctx, &num, &neg, &ovf);
                }
                if (num == 0) {
                    if (!secure) {
                        goto exit;
                    }
                    terminate = 1;
                    lval = 0;
                    llval = 0;
                } else {
                    total += num;
                    if (spec.len == 7 || spec.len == 4) {
                        llval = neg ? -ullval : ullval;
                    } else {
                        lval = neg ? -ulval : ulval;
                    }
                }
            }
            if (dst) {
                switch (spec.len) {
                case 0: *(int *)dst = lval; break;
                case 1: *(s8 *)dst = lval; break;
                case 2: *(s16 *)dst = lval; break;
                case 3: *(s32 *)dst = lval; break;
                case 4: *(s64 *)dst = llval; break;
                case 5: *(u32 *)dst = lval; break;
                case 6: *(s32 *)dst = lval; break;
                case 7: *(s64 *)dst = llval; break;
                }
                if (!terminate) {
                    items++;
                }
            }
            conversions++;
            break;

        case 'o':
            base = 8;
            goto unsigned_int;
        case 'u':
            base = 10;
            goto unsigned_int;
        case 'x':
        case 'X':
            base = 16;
        unsigned_int:
            if (terminate) {
                ulval = 0;
                ullval = 0;
            } else {
                if (spec.len == 7 || spec.len == 4) {
                    ullval = __strtoull(base, spec.width, rd, ctx, &num, &neg, &ovf);
                } else {
                    ulval = __strtoul(base, spec.width, rd, ctx, &num, &neg, &ovf);
                }
                if (num == 0) {
                    if (!secure) {
                        goto exit;
                    }
                    terminate = 1;
                    ulval = 0;
                    ullval = 0;
                } else {
                    total += num;
                    if (neg) {
                        if (spec.len == 7) {
                            ullval = -ullval;
                        } else {
                            ulval = -ulval;
                        }
                    }
                }
            }
            if (dst) {
                switch (spec.len) {
                case 0: *(u32 *)dst = ulval; break;
                case 1: *(u8 *)dst = ulval; break;
                case 2: *(u16 *)dst = ulval; break;
                case 3: *(u32 *)dst = ulval; break;
                case 4: *(u64 *)dst = ullval; break;
                case 5: *(u32 *)dst = ulval; break;
                case 6: *(u32 *)dst = ulval; break;
                case 7: *(u64 *)dst = ullval; break;
                }
                if (!terminate) {
                    items++;
                }
            }
            conversions++;
            break;

        case 'a':
        case 'A':
        case 'e':
        case 'E':
        case 'f':
        case 'F':
        case 'g':
        case 'G':
            if (terminate) {
                dval = __float_nan;
            } else {
                dval = __strtold(spec.width, rd, ctx, &num, &ovf);
                if (num == 0) {
                    if (!secure) {
                        goto exit;
                    }
                    terminate = 1;
                    dval = __float_nan;
                } else {
                    total += num;
                }
            }
            if (dst) {
                switch (spec.len) {
                case 0: *(float *)dst = dval; break;
                case 8: *(double *)dst = dval; break;
                case 9: *(double *)dst = dval; break;
                }
                if (!terminate) {
                    items++;
                }
            }
            conversions++;
            break;

        case 'c':
            if (!spec.hasWidth) {
                spec.width = 1;
            }
            if (dst) {
                if (secure) {
                    valid = 1;
                    maxElem = NEXT_ARG(ap, u32);
                }
                num = 0;
                if (terminate) {
                    if (maxElem != 0) {
                        *dst = 0;
                    }
                    break;
                }
                char *start = dst;
                while (spec.width-- && (!secure || (valid = (maxElem > num))) && (ch = rd(ctx, 0, 0)) != -1) {
                    c = ch;
                    if (spec.len == 10) {
                        mbtowc(dst, &c, 1);
                        dst += 2;
                    } else {
                        *dst = c;
                        dst++;
                    }
                    num++;
                }
                c = ch;
                if (num == 0 || (secure && !valid)) {
                    if (!secure) {
                        goto exit;
                    }
                    terminate = 1;
                    if (maxElem != 0) {
                        *start = 0;
                    }
                    break;
                }
                total += num;
                items++;
            } else {
                num = 0;
                while (spec.width-- && (ch = rd(ctx, 0, 0)) != -1) {
                    c = ch;
                    num++;
                }
                c = ch;
                if (num == 0) {
                    goto exit;
                }
            }
            conversions++;
            break;

        case '%':
            if (terminate) {
                break;
            }
            while (IsSpace(c = rd(ctx, 0, 0))) {
                total++;
            }
            if (c != '%') {
                rd(ctx, c, 1);
                terminate = 1;
                if (!secure) {
                    goto exit;
                }
                break;
            }
            total++;
            break;

        case 's':
            if (!terminate) {
                for (c = rd(ctx, 0, 0); IsSpace(c); c = rd(ctx, 0, 0)) {
                    total++;
                }
                rd(ctx, c, 1);
            }
            /* fall through */
        case '[':
            if (dst) {
                if (secure) {
                    valid = 1;
                    maxElem = NEXT_ARG(ap, u32) - 1;
                }
                num = 0;
                if (terminate) {
                    if (maxElem != 0) {
                        *dst = 0;
                    }
                    break;
                }
                char *start = dst;
                while (spec.width-- && (!secure || (valid = (maxElem >= num))) && (ch = rd(ctx, 0, 0)) != -1) {
                    c = ch;
                    if (!IN_SET(spec, c)) {
                        break;
                    }
                    if (spec.len == 10) {
                        mbtowc(dst, &c, 1);
                        dst += 2;
                    } else {
                        *dst = c;
                        dst++;
                    }
                    num++;
                }
                c = ch;
                if (num == 0 || (secure && !valid)) {
                    rd(ctx, c, 1);
                    terminate = 1;
                    if (!secure) {
                        goto exit;
                    }
                    if (maxElem != 0) {
                        *start = 0;
                    }
                    break;
                }
                total += num;
                if (spec.len == 10) {
                    *(u16 *)dst = 0;
                } else {
                    *dst = 0;
                }
                items++;
            } else {
                num = 0;
                while (spec.width-- && (ch = rd(ctx, 0, 0)) != -1) {
                    c = ch;
                    if (!IN_SET(spec, c)) {
                        break;
                    }
                    num++;
                }
                c = ch;
                if (num == 0) {
                    rd(ctx, c, 1);
                    break;
                }
                total += num;
            }
            if (spec.width >= 0) {
                rd(ctx, c, 1);
            }
            conversions++;
            break;

        case 'n':
            if (dst) {
                switch (spec.len) {
                case 0: *(int *)dst = total; break;
                case 2: *(s16 *)dst = total; break;
                case 3: *(s32 *)dst = total; break;
                case 1: *(s8 *)dst = total; break;
                case 7: *(s64 *)dst = total; break;
                }
            }
            break;

        case 0xff:
        default:
            goto exit;
        }
    }

exit:
    if (rd(ctx, 0, 2) && conversions == 0) {
        return -1;
    }
    return items;
}

int __StringRead(UnkSrc_020e3634 *src, int c, int action) {
    u8 ch;

    switch (action) {
    case 0:
        ch = *src->p;
        if (ch == 0) {
            src->eof = 1;
            return -1;
        }
        src->p++;
        return ch;
    case 1:
        if (src->eof == 0) {
            src->p--;
        } else {
            src->eof = 0;
        }
        return c;
    case 2:
        return src->eof;
    }
    return 0;
}

s32 vsscanf(const u8 *s, const char *fmt, char *ap) {
    UnkSrc_020e3678 src;

    src.p = s;
    if (s == NULL || *s == 0) {
        return -1;
    }
    src.eof = 0;
    return ((s32 (*)(void *, void *, const char *, char *, u32))__sformatter)(__StringRead, &src, fmt, ap, 0);
}

int sscanf(char *buf, const char *fmt, ...) {
    return vsscanf(buf, fmt, (char *)((u32)&fmt & ~3) + 4);
}

#pragma thumb reset

