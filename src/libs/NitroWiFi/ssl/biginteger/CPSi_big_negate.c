#include <nitro/types.h>

void CPSi_big_add_small(u16 *r, const u16 *a, u32 c, s32 n);

#pragma thumb on
void CPSi_big_negate(u16 *a, s32 n) {
    s32 i;
    for (i = 0; i < n; i++)
        a[i] = ~a[i];
    CPSi_big_add_small(a, a, 1, n);
}
#pragma thumb reset
