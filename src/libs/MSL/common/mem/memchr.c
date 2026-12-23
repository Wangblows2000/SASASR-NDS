#include <nitro/types.h>

#pragma thumb on
void *memchr(const void *src, int c, u32 n) {
    const u8 *p = (const u8 *)src;
    u8 ch = c;

    for (; n != 0; n--) {
        if (*p++ == ch) {
            return (void *)(p - 1);
        }
    }
    return NULL;
}
#pragma thumb reset
