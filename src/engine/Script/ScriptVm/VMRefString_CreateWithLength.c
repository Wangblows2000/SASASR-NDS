#include <nitro/types.h>
u8 *VMRefString_Alloc(u32 n);
void memcpy(void *dst, const void *src, u32 n);
#pragma thumb on
u8 *VMRefString_CreateWithLength(const char *src, u32 len) {
    u8 *s = VMRefString_Alloc(len + 1);
    u8 *d = s + 2;
    memcpy(d, src, len);
    d[len] = 0;
    return s;
}
#pragma thumb reset
