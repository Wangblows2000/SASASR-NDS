#include <nitro/types.h>

#pragma thumb on
void *func_020e1308(const void *src, int c, u32 n) {
    u8 ch = c;
    const u8 *p = (const u8 *)src + n;

    for (; n != 0; n--) {
        if (*--p == ch) {
            return (void *)p;
        }
    }
    return NULL;
}
#pragma thumb reset
