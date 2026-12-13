#include <nitro/types.h>

#pragma thumb on
void func_0207bec0(u8 *dst, const u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}
#pragma thumb reset
