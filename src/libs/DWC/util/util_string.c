#include <nitro/types.h>
#include "libs/DWC/util/util_string.h"

#pragma thumb on

s32 DWCUtilString_GetLength(const u8 *s, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (s[i] == 0) {
            break;
        }
    }
    return i;
}

s32 DWCUtilString_ToUtf16(u16 *dst, const u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n - 1; i++) {
        u8 c = src[i];
        if (c == 0) {
            break;
        }
        dst[i] = c;
    }
    dst[i] = 0;
    return i;
}

#pragma thumb reset

