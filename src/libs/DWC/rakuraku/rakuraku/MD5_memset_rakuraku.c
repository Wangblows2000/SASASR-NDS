#include <nitro/types.h>

#pragma thumb on
void MD5_memset_rakuraku(s8 *dst, s32 c, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        *dst++ = (s8)c;
    }
}
#pragma thumb reset
