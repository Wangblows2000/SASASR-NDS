#include <nitro/types.h>

typedef int (*UnkReadFn_020e2e74)(void *ctx, int ch, int op);

typedef struct {
    u8 skip;     /* 0x0 */
    u8 hasWidth; /* 0x1 */
    u8 len;      /* 0x2 */
    u8 conv;     /* 0x3 */
    int width;   /* 0x4 */
    u8 set[32];  /* 0x8 */
} UnkSpec_020e2e74;

extern const u16 data_02102e5c[];
extern float data_02113e00;

const u8 *func_020e2b68(const u8 *s, UnkSpec_020e2e74 *out);
u32 func_020e4450(int base, int maxWidth, UnkReadFn_020e2e74 rd, void *ctx, int *nread, int *neg, int *ovf);
u64 func_020e4748(int base, int maxWidth, UnkReadFn_020e2e74 rd, void *ctx, int *nread, int *neg, int *ovf);
double func_020e3a6c(int maxWidth, UnkReadFn_020e2e74 rd, void *ctx, int *nread, int *ovf);
s32 func_020e11ec(void *a, const void *b, u32 n);

static inline int IsSpace(int c)
{
    return (c < 0 || c >= 0x80) ? 0 : (data_02102e5c[c] & 0x100);
}

/* Same test on a plain int: keeps the range check as a materialised flag. */
static inline int IsSpaceInt(int c)
{
    BOOL outside = TRUE;
    if (c >= 0 && c < 0x80) {
        outside = FALSE;
    }
    return outside ? 0 : (data_02102e5c[c] & 0x100);
}
#define NEXT_ARG(ap, T) (*(T *)((ap += 4) - 4))
#define IN_SET(spec, c) ((spec).set[(c) >> 3] & (1 << ((c) & 7)))

#pragma thumb on

s32 func_020e2e74(UnkReadFn_020e2e74 rd, void *ctx, const u8 *fmt, char *ap, u32 secure)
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

        fmt = func_020e2b68(fmt, &spec);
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
                    ullval = func_020e4748(base, spec.width, rd, ctx, &num, &neg, &ovf);
                } else {
                    ulval = func_020e4450(base, spec.width, rd, ctx, &num, &neg, &ovf);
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
                    ullval = func_020e4748(base, spec.width, rd, ctx, &num, &neg, &ovf);
                } else {
                    ulval = func_020e4450(base, spec.width, rd, ctx, &num, &neg, &ovf);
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
                dval = data_02113e00;
            } else {
                dval = func_020e3a6c(spec.width, rd, ctx, &num, &ovf);
                if (num == 0) {
                    if (!secure) {
                        goto exit;
                    }
                    terminate = 1;
                    dval = data_02113e00;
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
                        func_020e11ec(dst, &c, 1);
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
                        func_020e11ec(dst, &c, 1);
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

#pragma thumb reset
