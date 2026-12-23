#include <nitro/types.h>

#pragma thumb on
s32 CPSi_big_compare(const u16 *a, const u16 *b, s32 n) {
    s32 i;
    for (i = n - 1; i >= 0; i--) {
        if (a[i] > b[i])
            return 1;
        if (a[i] < b[i])
            return -1;
    }
    return 0;
}
#pragma thumb reset
