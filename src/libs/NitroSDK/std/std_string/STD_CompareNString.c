#include <nitro/types.h>

#pragma thumb on
s32 STD_CompareNString(const u8 *a, const u8 *b, s32 n)
{
    s32 i;
    u32 al;
    u32 x;
    u8 c1, c2;
    if (n != 0) {
        al = (u32)a & 3;
        i = 0;
        if (((((u32)b & 3)) ^ al) == 0) {
            if (al != 0) {
                for (; i + al < 4 && i < n; i++) {
                    c1 = a[i];
                    c2 = b[i];
                    if (c1 != c2 || c1 == 0) {
                        return c1 - c2;
                    }
                }
            }
            for (; i <= n - 4; i += 4) {
                x = *(const u32 *)(a + i);
                if (x != *(const u32 *)(b + i)) {
                    break;
                }
                if (~(((x & 0x7f7f7f7f) + 0x7f7f7f7f) | x | 0x7f7f7f7f)) {
                    break;
                }
            }
        }
        for (; i < n; i++) {
            c1 = a[i];
            c2 = b[i];
            if (c1 != c2 || c1 == 0) {
                return c1 - c2;
            }
        }
    }
    return 0;
}
#pragma thumb reset
