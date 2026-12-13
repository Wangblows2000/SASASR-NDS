#include <nitro/types.h>

#pragma thumb on

s32 func_0208e058(const u8 *s, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (s[i] == 0) {
            break;
        }
    }
    return i;
}

#pragma thumb reset
