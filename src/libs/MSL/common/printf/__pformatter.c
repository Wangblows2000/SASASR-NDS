#include <nitro/types.h>

typedef struct UnkSpec_020e2334 {
    u8 just;    /* 0x0 */
    u8 sign;    /* 0x1 */
    u8 hasPrec; /* 0x2 */
    u8 alt;     /* 0x3 */
    u8 len;     /* 0x4 */
    u8 conv;    /* 0x5 */
    u8 pad6[2];
    int width;  /* 0x8 */
    int prec;   /* 0xc */
} UnkSpec_020e2334;

typedef void *(*UnkWrite_020e2334)(void *arg, const u8 *s, u32 n);

#define ARG(T) (*(T *)((ap += sizeof(T)) - sizeof(T)))

extern const u16 data_02114058[];
extern const u8 data_0211405c[];

const u8 *parse_format_printf(const u8 *fmt, u8 **ap, UnkSpec_020e2334 *out);
u8 *long2str(s32 num, u8 *end, UnkSpec_020e2334 spec);
u8 *longlong2str(s64 num, u8 *end, UnkSpec_020e2334 spec);
u8 *double2hex(double x, u8 *end, UnkSpec_020e2334 spec);
u8 *float2str(double x, u8 *end, UnkSpec_020e2334 spec);
s32 wcstombs(u8 *dst, const u16 *src, u32 n);
void *memchr(const void *s, int c, u32 n);
u32 strlen(const u8 *s);
u8 *strchr(const u8 *s, int c);
void __msl_runtime_constraint_violation_s(s32 a, s32 b, s32 c);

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
    UnkSpec_020e2334 spec;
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
        fmt = parse_format_printf(start, &ap, &spec);
        switch (spec.conv) {
        case 'd':
        case 'i':
            if (spec.len == 3) {
                num = ARG(s32);
            } else if (spec.len == 4) {
                num64 = ARG(s64);
            } else if (spec.len == 6) {
                num64 = ARG(s64);
            } else if (spec.len == 7) {
                num = ARG(u32);
            } else if (spec.len == 8) {
                num = ARG(int);
            } else {
                num = ARG(s32);
            }
            if (spec.len == 2) {
                num = (s16)num;
            }
            if (spec.len == 1) {
                num = (s8)num;
            }
            if (spec.len == 4 || spec.len == 6) {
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
            if (spec.len == 3) {
                num = ARG(u32);
            } else if (spec.len == 4) {
                num64 = ARG(u64);
            } else if (spec.len == 6) {
                num64 = ARG(u64);
            } else if (spec.len == 7) {
                num = ARG(u32);
            } else if (spec.len == 8) {
                num = ARG(s32);
            } else {
                num = ARG(unsigned int);
            }
            if (spec.len == 2) {
                num = (u16)num;
            }
            if (spec.len == 1) {
                num = (u8)num;
            }
            if (spec.len == 4 || spec.len == 6) {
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
            if (spec.len == 9) {
                fnum = ARG(long double);
            } else {
                fnum = ARG(double);
            }
            if (!(p = float2str(fnum, buf + 0x200, spec))) {
                goto error;
            }
            n = buf + 0x200 - 1 - p;
            break;
        case 'a':
        case 'A':
            if (spec.len == 9) {
                fnum = ARG(long double);
            } else {
                fnum = ARG(double);
            }
            if (!(p = double2hex(fnum, buf + 0x200, spec))) {
                goto error;
            }
            n = buf + 0x200 - 1 - p;
            break;
        case 's':
            if (spec.len == 5) {
                const u16 *ws = ARG(const u16 *);
                if (secure && ws == NULL) {
                    __msl_runtime_constraint_violation_s(0, 0, -1);
                    return -1;
                }
                if (ws == NULL) {
                    ws = data_02114058;
                }
                p = buf;
                if (wcstombs(p, ws, 0x200) < 0) {
                    goto error;
                }
            } else {
                p = ARG(u8 *);
            }
            if (secure && p == NULL) {
                __msl_runtime_constraint_violation_s(0, 0, -1);
                return -1;
            }
            if (p == NULL) {
                p = (u8 *)data_0211405c;
            }
            if (spec.alt) {
                n = *p++;
                if (spec.hasPrec && n > spec.prec) {
                    n = spec.prec;
                }
            } else if (spec.hasPrec) {
                n = spec.prec;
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
                __msl_runtime_constraint_violation_s(0, 0, -1);
                return -1;
            }
            switch (spec.len) {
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
        if (spec.just != 0) {
            fill = (spec.just == 2) ? '0' : ' ';
            if ((*p == '+' || *p == '-' || *p == ' ') && fill == '0') {
                if (!write(arg, p, 1)) {
                    return -1;
                }
                p++;
                n--;
            }
            if (spec.just == 2 && (spec.conv == 'a' || spec.conv == 'A')) {
                if (n < 2) {
                    return -1;
                }
                if (!write(arg, p, 2)) {
                    return -1;
                }
                p += 2;
                n -= 2;
            }
            while (written < spec.width) {
                if (!write(arg, &fill, 1)) {
                    return -1;
                }
                written++;
            }
        }
        if (n && !write(arg, p, n)) {
            return -1;
        }
        if (spec.just == 0) {
            while (written < spec.width) {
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

#pragma thumb reset
