#include <nitro/types.h>

s32 STD_GetStringLength(const char *s);

#pragma thumb on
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
#pragma thumb reset
