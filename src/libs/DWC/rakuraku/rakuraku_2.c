#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

#pragma thumb on
void MD5_memcpy_rakuraku(u8 *dst, const u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

void MD5_memset_rakuraku(s8 *dst, s32 c, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        *dst++ = (s8)c;
    }
}
#pragma thumb reset

