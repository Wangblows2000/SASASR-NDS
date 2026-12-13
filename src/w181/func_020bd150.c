#include <nitro/types.h>

#pragma thumb on

s32 func_020bd150(const s8 *s) {
    const s8 *start = s;
    while (*s != '.' && *s != 0) {
        s++;
    }
    return s - start;
}

#pragma thumb reset
