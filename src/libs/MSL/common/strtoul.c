#include <nitro/types.h>
#include "libs/MSL/common/strtoul.h"
#include "engine/Audio/AudioUtil.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/scanf.h"

typedef struct UnkSrc_020e4670 UnkSrc_020e4670;
typedef struct UnkSrc_020e46cc UnkSrc_020e46cc;

struct UnkSrc_020e46cc {
    const u8 *p;
    s32 eof;
};

struct UnkSrc_020e4670 {
    const u8 *p;
    s32 eof;
};

#pragma thumb on
u32 __strtoul(int base, int maxWidth, UnkReadFn_020e4450 rd, void *ctx, int *nread, int *neg, int *ovf)
{
    int spaces;
    u32 value;
    u32 limit;
    int state;
    int count;
    int c;

    spaces = 0;
    value = 0;
    limit = 0;
    *ovf = 0;
    *neg = 0;
    state = 1;
    count = 0;

    if (base < 0 || base == 1 || base > 36 || maxWidth < 1) {
        state = 0x40;
    } else {
        count++;
        c = rd(ctx, 0, 0);
    }
    if (base != 0)
        limit = 0xffffffffU / base;

    while (count <= maxWidth && c != -1 && !(state & 0x60)) {
        switch (state) {
        case 1:
            if (((u32)c >= 0x80 ? 0 : (__ctype_mapC[c] & 0x100))) {
                c = rd(ctx, 0, 0);
                spaces++;
                break;
            }
            if (c == '+') {
                count++;
                c = rd(ctx, 0, 0);
            } else if (c == '-') {
                count++;
                c = rd(ctx, 0, 0);
                *neg = 1;
            }
            state = 2;
            break;
        case 2:
            if ((base == 0 || base == 16) && c == '0') {
                state = 4;
                goto next;
            }
            state = 8;
            break;
        case 4:
            if (c == 'X' || c == 'x') {
                base = 16;
                state = 8;
                goto next;
            }
            if (base == 0)
                base = 8;
            state = 0x10;
            break;
        case 8:
        case 0x10:
            if (base == 0)
                base = 10;
            if (limit == 0)
                limit = 0xffffffffU / base;
            if (((u32)c >= 0x80 ? 0 : (__ctype_mapC[c] & 8))) {
                c -= '0';
                if (c >= base) {
                    if (state == 0x10)
                        state = 0x20;
                    else
                        state = 0x40;
                    c += '0';
                    break;
                }
            } else if (!((u32)c >= 0x80 ? 0 : (__ctype_mapC[c] & 1))
                       || ((u32)c >= 0x80 ? c : __upper_mapC[c]) - 0x37 >= base) {
                if (state == 0x10)
                    state = 0x20;
                else
                    state = 0x40;
                break;
            } else {
                c = ((c < 0 || c >= 0x80) ? c : __upper_mapC[c]) - 0x37;
            }
            if (value > limit)
                *ovf = 1;
            value *= base;
            if ((u32)c > 0xffffffffU - value)
                *ovf = 1;
            value += c;
            state = 0x10;
        next:
            count++;
            c = rd(ctx, 0, 0);
            break;
        }
    }

    if (!(state & 0x34)) {
        value = 0;
        *nread = 0;
    } else {
        *nread = count - 1 + spaces;
    }
    rd(ctx, c, 1);
    return value;
}

u32 strtoul(const char *s, char **end, int base) {
    int count;
    int neg;
    int ovf;
    UnkSrc_020e4670 src;
    u32 v;

    src.eof = 0;
    src.p = (const u8 *)s;
    v = ((u32 (*)(int, u32, int (*)(UnkSrc_020e4670 *, int, int), UnkSrc_020e4670 *, int *, int *, int *))__strtoul)(base, 0x7fffffff, ((int (*)(UnkSrc_020e4670 *, int, int))__StringRead), &src, &count, &neg, &ovf);
    if (end) {
        *end = (char *)s + count;
    }
    if (ovf) {
        v = (u32)-1;
        errno = 0x22;
    } else if (neg) {
        v = -v;
    }
    return v;
}

s32 strtol(const char *s, char **end, int base) {
    int count;
    int neg;
    int ovf;
    UnkSrc_020e46cc src;
    u32 v;

    src.eof = 0;
    src.p = (const u8 *)s;
    v = ((u32 (*)(int, u32, int (*)(UnkSrc_020e46cc *, int, int), UnkSrc_020e46cc *, int *, int *, int *))__strtoul)(base, 0x7fffffff, ((int (*)(UnkSrc_020e46cc *, int, int))__StringRead), &src, &count, &neg, &ovf);
    if (end) {
        *end = (char *)s + count;
    }
    if (ovf || (!neg && v > 0x7fffffff) || (neg && v > 0x80000000)) {
        v = neg ? 0x80000000 : 0x7fffffff;
        errno = 0x22;
        return v;
    }
    if (neg) {
        v = -v;
    }
    return v;
}

u64 __strtoull(int base, int maxWidth, UnkReadFn_020e4748 rd, void *ctx, int *nread, int *neg, int *ovf)
{
    int spaces;
    u64 value;
    u64 limit;
    int state;
    int count;
    int c;

    spaces = 0;
    value = 0;
    limit = 0;
    *ovf = 0;
    *neg = 0;
    state = 1;
    count = 0;

    if (base < 0 || base == 1 || base > 36 || maxWidth < 1) {
        state = 0x40;
    } else {
        count++;
        c = rd(ctx, 0, 0);
    }
    if (base != 0)
        limit = 0xffffffffffffffffULL / base;

    while (count <= maxWidth && c != -1 && !(state & 0x60)) {
        switch (state) {
        case 1:
            if (((u32)c >= 0x80 ? 0 : (__ctype_mapC[c] & 0x100))) {
                c = rd(ctx, 0, 0);
                spaces++;
                break;
            }
            if (c == '+') {
                count++;
                c = rd(ctx, 0, 0);
            } else if (c == '-') {
                count++;
                c = rd(ctx, 0, 0);
                *neg = 1;
            }
            state = 2;
            break;
        case 2:
            if ((base == 0 || base == 16) && c == '0') {
                state = 4;
                goto next;
            }
            state = 8;
            break;
        case 4:
            if (c == 'X' || c == 'x') {
                base = 16;
                state = 8;
                goto next;
            }
            if (base == 0)
                base = 8;
            state = 0x10;
            break;
        case 8:
        case 0x10:
            if (base == 0)
                base = 10;
            if (limit == 0)
                limit = 0xffffffffffffffffULL / base;
            if (((u32)c >= 0x80 ? 0 : (__ctype_mapC[c] & 8))) {
                c -= '0';
                if (c >= base) {
                    if (state == 0x10)
                        state = 0x20;
                    else
                        state = 0x40;
                    c += '0';
                    break;
                }
            } else if (!((u32)c >= 0x80 ? 0 : (__ctype_mapC[c] & 1))
                       || ((u32)c >= 0x80 ? c : __upper_mapC[c]) - 0x37 >= base) {
                if (state == 0x10)
                    state = 0x20;
                else
                    state = 0x40;
                break;
            } else {
                c = ((c < 0 || c >= 0x80) ? c : __upper_mapC[c]) - 0x37;
            }
            if (value > limit)
                *ovf = 1;
            value *= base;
            if (c > 0xffffffffffffffffULL - value)
                *ovf = 1;
            value += c;
            state = 0x10;
        next:
            count++;
            c = rd(ctx, 0, 0);
            break;
        }
    }

    if (!(state & 0x34)) {
        value = 0;
        *nread = 0;
    } else {
        *nread = count - 1 + spaces;
    }
    rd(ctx, c, 1);
    return value;
}

void atoi(s32 p0) {
    strtol((const char *)p0, 0, 0xa);
}

#pragma thumb reset

