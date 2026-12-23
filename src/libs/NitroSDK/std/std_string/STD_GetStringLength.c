#include <nitro/types.h>

#pragma thumb on
s32 STD_GetStringLength(const char *s)
{
    s32 i = 0;
    const u32 *w;
    u32 x;
    while (((u32)s + i) & 3) {
        if (s[i] == 0) {
            return i;
        }
        i++;
    }
    w = (const u32 *)(s + i);
    for (;;) {
        x = *w;
        if (~(((x & 0x7f7f7f7f) + 0x7f7f7f7f) | x | 0x7f7f7f7f)) {
            break;
        }
        w++;
        i += 4;
    }
    while (s[i] != 0) {
        i++;
    }
    return i;
}
#pragma thumb reset
