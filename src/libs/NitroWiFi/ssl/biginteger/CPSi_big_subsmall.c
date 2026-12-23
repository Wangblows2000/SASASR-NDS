#include <nitro/types.h>

#pragma thumb on
void CPSi_big_subsmall(u16 *r, const u16 *a, u32 c, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        c = a[i] - c;
        r[i] = c;
        c = (c >> 16) & 1;
        if (c == 0)
            break;
    }
    if (r != a) {
        for (i++; i < n; i++)
            r[i] = a[i];
    }
}
#pragma thumb reset
