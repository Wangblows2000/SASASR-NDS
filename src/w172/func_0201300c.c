#include <nitro/types.h>

extern u8 data_0211498c[];

#pragma thumb on
void func_0201300c(u32 n, BOOL set)
{
    if ((s32)n < 50) {
        u32 i = n >> 3;
        u8 m = 0x80 >> (n & 7);
        if (set)
            data_0211498c[i] |= m;
        else
            data_0211498c[i] &= (u8)~m;
    }
}
#pragma thumb reset
