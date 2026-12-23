#include <nitro/types.h>

#pragma thumb on

s32 gsiLargeIntCompare(const u32 *a, u32 an, const u32 *b, u32 bn) {
    while (a[an - 1] == 0 && an != 0) {
        an--;
    }
    while (b[bn - 1] == 0 && bn != 0) {
        bn--;
    }
    if (an < bn) {
        return -1;
    }
    if (an > bn) {
        return 1;
    }
    while (an != 0) {
        if (a[an - 1] < b[an - 1]) {
            return -1;
        }
        if (a[an - 1] > b[an - 1]) {
            return 1;
        }
        an--;
    }
    return 0;
}

#pragma thumb reset
