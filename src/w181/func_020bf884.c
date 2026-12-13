#include <nitro/types.h>

#pragma thumb on

s32 func_020bf884(const u16 *a, s32 n) {
    while (n != 0 && a[n - 1] == 0) {
        n--;
    }
    return n;
}

#pragma thumb reset
