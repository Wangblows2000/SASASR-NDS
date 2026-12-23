#include <nitro/types.h>

#pragma thumb on

void CPSi_big_add_part(u16 *a, u32 carry, s32 i, s32 n) {
    while (carry != 0 && i < n) {
        carry += a[i];
        a[i++] = carry;
        carry >>= 16;
    }
}

#pragma thumb reset
