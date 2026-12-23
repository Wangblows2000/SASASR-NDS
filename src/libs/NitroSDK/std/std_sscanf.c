#include <nitro/types.h>
#include "libs/NitroSDK/std/std_sscanf.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on
s32 STD_TSScanf(char *buf, const char *fmt, ...)
{
    s32 r;
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    r = STD_TVSScanf(buf, fmt, ap);
    __builtin_va_end(ap);
    return r;
}

BOOL STDi_IsSpace(s32 c)
{
    BOOL r = FALSE;
    u32 d = c - 9;
    if (d <= 0x17 && (0x80001f & (1 << d))) {
        r = TRUE;
    }
    return r;
}

void STDi_FillBitset(u32 *bm, u32 start, u32 end)
{
    u32 w;
    u32 m;
    u32 me;
    if (start < end) {
        me = (1 << (end & 0x1f)) - 1;
        do {
            w = start >> 5;
            m = ~0u << (start & 0x1f);
            start = (w + 1) << 5;
            if (start > end) {
                m &= me;
            }
            bm[w] |= m;
        } while (start < end);
    }
}
#pragma thumb reset

#define F_NEG 8
#define F_PLUS 2
#define F_L 0x20
#define F_H 0x40
#define F_LL 0x80
#define F_HH 0x100
#define F_UNS 0x1000
#define F_SKIP 0x2000

#define NEXT(T) __builtin_va_arg(ap, T)

static inline void SetBit(u32 *bm, u32 c)
{
    bm[c >> 5] |= 1 << (c & 0x1f);
}

static inline u32 GetBit(const u32 *bm, u32 c)
{
    return (bm[c >> 5] >> (c & 0x1f)) & 1;
}

#pragma thumb on
/* sscanf-style scanner: %[*][width][hh|h|l|ll] with d i o u p x X n c s [set] */
s32 STD_TVSScanf(const char *buf, const char *fmt, __builtin_va_list ap)
{
    const char *start = buf;
    BOOL conv = FALSE;
    u64 val;
    u32 flags;
    s32 digits;
    char *first;
    u32 match;
    BOOL range;
    char *set;
    s32 base;
    s32 count = 0;
    s32 c;
    s32 width;

    while ((c = *fmt) != 0) {
        if (STDi_IsSpace(c)) {
            while (STDi_IsSpace(*fmt)) {
                fmt++;
            }
            while (STDi_IsSpace(*buf)) {
                buf++;
            }
        } else if (c != '%') {
            if (c != *buf) {
                goto end;
            }
            if ((u32)(((u8)c ^ 0x20) - 0xa1) < 0x3c) {
                buf++;
                if (c != *buf) {
                    goto end;
                }
            }
            buf++;
            fmt++;
        } else if (fmt[1] == '%') {
            if (c != *buf) {
                goto end;
            }
            fmt += 2;
        } else {
            val = 0;
            flags = 0;
            width = 0;
            c = *++fmt;
            if (c == '*') {
                flags |= F_SKIP;
                c = *++fmt;
            }
            while (c >= '0' && c <= '9') {
                width = width * 10 + c - '0';
                c = *++fmt;
            }
            switch (c) {
            case 'h':
                c = *++fmt;
                if (c != 'h') {
                    flags |= F_H;
                } else {
                    flags |= F_HH;
                    c = *++fmt;
                }
                break;
            case 'l':
                c = *++fmt;
                if (c != 'l') {
                    flags |= F_L;
                } else {
                    flags |= F_LL;
                    c = *++fmt;
                }
                break;
            }
            switch (c) {
            case 'd':
                base = 10;
                goto num;
            case 'i':
                base = -1;
                goto num;
            case 'o':
                base = 8;
                goto num;
            case 'u':
                base = 10;
                flags |= F_UNS;
                goto num;
            case 'p':
            case 'x':
            case 'X':
                base = 16;
                flags |= F_UNS;
                goto num;
            case 'n':
                if (!(flags & F_SKIP)) {
                    count--;
                }
                fmt++;
                val = buf - start;
                goto store;
            num: {
                c = *buf;
                fmt++;
                while (STDi_IsSpace(c)) {
                    c = *++buf;
                }
                for (;;) {
                    if (c == '+') {
                        flags |= F_PLUS;
                    } else if (c == '-') {
                        flags |= F_NEG;
                    } else {
                        break;
                    }
                    c = *++buf;
                }
                if (base == -1) {
                    if (c != '0') {
                        base = 10;
                    } else if (buf[1] == 'x' || buf[1] == 'X') {
                        base = 16;
                    } else {
                        base = 8;
                    }
                }
                if (base == 16 && c == '0' && (buf[1] == 'x' || buf[1] == 'X')) {
                    buf += 2;
                    c = *buf;
                }
                if (width == 0) {
                    width = 0x7fffffff;
                }
                for (digits = 0; digits < width; digits++) {
                    u32 d = c - '0';
                    if (d >= 10) {
                        if (d - 0x31 < 6) {
                            d -= 0x27;
                        } else {
                            d -= 0x11;
                            if (d < 6) {
                                d += 10;
                            }
                        }
                    }
                    if (d >= base) {
                        break;
                    }
                    c = *++buf;
                    val = val * base + d;
                }
                if (digits == 0) {
                    goto end;
                }
                if (flags & F_NEG) {
                    val = -val;
                }
                conv = TRUE;
            }
            store:
                if (!(flags & F_SKIP)) {
                    count++;
                    if (flags & F_HH) {
                        *NEXT(s8 *) = val;
                    } else if (flags & F_H) {
                        *NEXT(s16 *) = val;
                    } else if (flags & F_LL) {
                        *NEXT(u64 *) = val;
                    } else {
                        *NEXT(s32 *) = val;
                    }
                }
                break;
            case 'c':
            case 's': {
                char *p;
                first = NULL;
                p = NULL;
                fmt++;
                if (!(flags & F_SKIP)) {
                    first = p = NEXT(char *);
                }
                if (c == 's') {
                    if (width == 0) {
                        width = 0x7fffffff;
                    }
                    c = *buf;
                    while (STDi_IsSpace(c)) {
                        c = *++buf;
                    }
                    while (c != 0 && !STDi_IsSpace(c) && width > 0) {
                        if (p != NULL) {
                            *p++ = c;
                        }
                        c = *++buf;
                        width--;
                    }
                    if (p != first) {
                        *p = 0;
                        count++;
                        conv = TRUE;
                    }
                } else {
                    if (width == 0) {
                        width = 1;
                    }
                    while ((c = *buf) != 0 && width > 0) {
                        if (p != NULL) {
                            *p++ = c;
                        }
                        width--;
                        buf++;
                    }
                    if (p != first) {
                        count++;
                        conv = TRUE;
                        if (width > 0) {
                            *p = 0;
                        }
                    }
                }
                break;
            }
            case '[': {
                u32 bm[8];
                u32 prev;
                fmt++;
                set = NULL;
                match = 1;
                prev = 0;
                range = FALSE;
                MIi_CpuClear32(0, bm, sizeof(bm));
                if (*fmt == '^') {
                    fmt++;
                    match = 0;
                }
                if (*fmt == ']') {
                    SetBit(bm, (u8)*fmt);
                    fmt++;
                }
                for (;; fmt++) {
                    c = *fmt;
                    if (c == 0 || c == ']') {
                        if (range) {
                            SetBit(bm, prev);
                            SetBit(bm, '-');
                        }
                        if (*fmt == ']') {
                            fmt++;
                        }
                        break;
                    }
                    if (!range) {
                        if (prev != 0 && c == '-') {
                            range = TRUE;
                        } else {
                            SetBit(bm, (u8)c);
                            prev = (u8)*fmt;
                        }
                    } else {
                        if (prev > (u8)c) {
                            SetBit(bm, prev);
                            SetBit(bm, '-');
                            SetBit(bm, (u8)c);
                        } else {
                            STDi_FillBitset(bm, prev, (u8)c + 1);
                        }
                        range = FALSE;
                        prev = 0;
                    }
                }
                conv = TRUE;
                if (!(flags & F_SKIP)) {
                    count++;
                    set = NEXT(char *);
                }
                if (width == 0) {
                    width = 0x7fffffff;
                }
                c = *buf;
                while (c != 0 && width > 0) {
                    if (match != GetBit(bm, (u8)c)) {
                        break;
                    }
                    if (set != NULL) {
                        *set++ = c;
                    }
                    c = *++buf;
                    width--;
                }
                if (set != NULL) {
                    *set = 0;
                }
                break;
            }
            default:
                goto end;
            }
        }
    }
end:
    return (*buf == 0 && !conv) ? -1 : count;
}
#pragma thumb reset

