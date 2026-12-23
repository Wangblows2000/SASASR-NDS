#include <nitro/types.h>

#pragma thumb on
s32 STD_CompareString(const u8 *a, const u8 *b)
{
    u32 i = 0;
    u32 al = (u32)a & 3;
    u32 x;
    u8 c1, c2;
    if (((((u32)b & 3)) ^ al) == 0) {
        if (al != 0) {
            for (; i + al < 4; i++) {
                c1 = a[i];
                c2 = b[i];
                if (c1 != c2 || c1 == 0) {
                    return c1 - c2;
                }
            }
        }
        for (;;) {
            x = *(const u32 *)(a + i);
            if (x != *(const u32 *)(b + i)) {
                break;
            }
            if (~(((x & 0x7f7f7f7f) + 0x7f7f7f7f) | x | 0x7f7f7f7f)) {
                break;
            }
            i += 4;
        }
    }
    for (;;) {
        c1 = a[i];
        c2 = b[i];
        if (c1 != c2 || c1 == 0) {
            return c1 - c2;
        }
        i++;
    }
}
#pragma thumb reset
