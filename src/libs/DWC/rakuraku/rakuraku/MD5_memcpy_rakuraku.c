#include <nitro/types.h>

#pragma thumb on
void MD5_memcpy_rakuraku(u8 *dst, const u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}
#pragma thumb reset
