#include <nitro/types.h>

#pragma thumb on

s32 func_0208f72c(const u16 *s) {
    s32 i = 0;
    while (s[i] != 0) {
        i++;
    }
    return i;
}

#pragma thumb reset
