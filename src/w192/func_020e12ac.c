#include <nitro/types.h>

#pragma thumb on
void *func_020e12ac(void *dst, const void *src, u32 n) {
    const u8 *s;
    u8 *d;

    if ((const u8 *)src >= (u8 *)dst) {
        s = (const u8 *)src;
        d = (u8 *)dst;
        for (; n != 0; n--) {
            *d++ = *s++;
        }
    } else {
        s = (const u8 *)src + n;
        d = (u8 *)dst + n;
        for (; n != 0; n--) {
            *--d = *--s;
        }
    }
    return dst;
}
#pragma thumb reset
