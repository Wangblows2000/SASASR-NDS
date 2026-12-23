#include <nitro/types.h>
#include "libs/NitroSDK/std/std_string.h"

#pragma thumb on
char *STD_CopyString(char *dst, const char *src)
{
    char *d = dst;
    while (*src != 0) {
        *dst++ = *src++;
    }
    *dst = 0;
    return d;
}

s32 STD_CopyLString(char *dst, const char *src, s32 n)
{
    u32 al = (u32)dst & 3;
    const char *s = src;
    s32 i = 0;
    u32 x;
    if ((((u32)src & 3) ^ al) == 0) {
        if (al != 0) {
            for (; i + al < 4 && i < n - 1; s++, i++) {
                dst[i] = *s;
                if (*s == 0) {
                    goto done;
                }
            }
        }
        for (; i < n - 4; i += 4) {
            x = *(const u32 *)(src + i);
            if (~(((x & 0x7f7f7f7f) + 0x7f7f7f7f) | x | 0x7f7f7f7f)) {
                break;
            }
            *(u32 *)(dst + i) = x;
        }
        s = src + i;
    }
    for (; i < n - 1; i++, s++) {
        dst[i] = *s;
        if (*s == 0) {
            break;
        }
    }
done:
    if (i >= n - 1 && n > 0) {
        dst[i] = 0;
    }
    if (*s != 0) {
        i += STD_GetStringLength(s);
    }
    return i;
}

s32 STD_GetStringLength(const char *s)
{
    s32 i = 0;
    const u32 *w;
    u32 x;
    while (((u32)s + i) & 3) {
        if (s[i] == 0) {
            return i;
        }
        i++;
    }
    w = (const u32 *)(s + i);
    for (;;) {
        x = *w;
        if (~(((x & 0x7f7f7f7f) + 0x7f7f7f7f) | x | 0x7f7f7f7f)) {
            break;
        }
        w++;
        i += 4;
    }
    while (s[i] != 0) {
        i++;
    }
    return i;
}

s32 STD_ConcatenateString(s32 p0, s32 p1) {
    s32 t0 = STD_GetStringLength((const char *)p0);
    STD_CopyString((char *)((s32)p0 + t0), (const char *)p1);
    return (s32)p0;
}

s32 STD_CompareString(const u8 *a, const u8 *b)
{
    u32 i = 0;
    u32 al = (u32)a & 3;
    u32 x;
    u8 c1, c2;
    if (((((u32)b & 3)) ^ al) == 0) {
        if (al != 0) {
            for (; i + al < 4; i++) {
                c1 = a[i];
                c2 = b[i];
                if (c1 != c2 || c1 == 0) {
                    return c1 - c2;
                }
            }
        }
        for (;;) {
            x = *(const u32 *)(a + i);
            if (x != *(const u32 *)(b + i)) {
                break;
            }
            if (~(((x & 0x7f7f7f7f) + 0x7f7f7f7f) | x | 0x7f7f7f7f)) {
                break;
            }
            i += 4;
        }
    }
    for (;;) {
        c1 = a[i];
        c2 = b[i];
        if (c1 != c2 || c1 == 0) {
            return c1 - c2;
        }
        i++;
    }
}

s32 STD_CompareNString(const u8 *a, const u8 *b, s32 n)
{
    s32 i;
    u32 al;
    u32 x;
    u8 c1, c2;
    if (n != 0) {
        al = (u32)a & 3;
        i = 0;
        if (((((u32)b & 3)) ^ al) == 0) {
            if (al != 0) {
                for (; i + al < 4 && i < n; i++) {
                    c1 = a[i];
                    c2 = b[i];
                    if (c1 != c2 || c1 == 0) {
                        return c1 - c2;
                    }
                }
            }
            for (; i <= n - 4; i += 4) {
                x = *(const u32 *)(a + i);
                if (x != *(const u32 *)(b + i)) {
                    break;
                }
                if (~(((x & 0x7f7f7f7f) + 0x7f7f7f7f) | x | 0x7f7f7f7f)) {
                    break;
                }
            }
        }
        for (; i < n; i++) {
            c1 = a[i];
            c2 = b[i];
            if (c1 != c2 || c1 == 0) {
                return c1 - c2;
            }
        }
    }
    return 0;
}
#pragma thumb reset

