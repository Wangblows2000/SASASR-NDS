#include <nitro/types.h>

#pragma thumb on
int func_020e1324(const void *a, const void *b, u32 n) {
    const u8 *p1 = (const u8 *)a;
    const u8 *p2 = (const u8 *)b;

    for (; n != 0; n--) {
        if (*p1++ != *p2++) {
            return (p1[-1] < p2[-1]) ? -1 : 1;
        }
    }
    return 0;
}
#pragma thumb reset
