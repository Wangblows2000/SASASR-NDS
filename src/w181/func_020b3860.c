#include <nitro/types.h>

#pragma thumb on

s32 func_020b3860(const s8 *s, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (s[i] == 0) {
            return i + 1;
        }
    }
    return -1;
}

#pragma thumb reset
