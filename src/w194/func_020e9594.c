#include <nitro/types.h>

#pragma thumb on
void *func_020e9594(void *dst, u32 n) {
    u8 *p = (u8 *)dst;
    if (dst != NULL && n != 0) {
        do {
            n--;
            *p++ = 0;
        } while (n != 0);
    }
    return dst;
}
#pragma thumb reset
