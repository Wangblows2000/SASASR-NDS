#include <nitro/types.h>

#pragma thumb on
void *func_020e1294(void *dst, const void *src, u32 n) {
    const u8 *s = (const u8 *)src;
    u8 *d = (u8 *)dst;

    for (; n != 0; n--) {
        *d++ = *s++;
    }
    return dst;
}
#pragma thumb reset
