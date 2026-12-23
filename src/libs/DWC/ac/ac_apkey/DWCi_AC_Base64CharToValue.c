#include <nitro/types.h>

#pragma thumb on

static inline s32 rangeOff(u32 c, u32 lo) {
    return c - lo;
}

s32 DWCi_AC_Base64CharToValue(u32 c) {
    if (c >= 'A' && c <= 'Z') {
        return rangeOff(c, 'A');
    }
    if (c >= 'a' && c <= 'z') {
        return rangeOff(c, 'a') + 26;
    }
    if (c >= '0' && c <= '9') {
        return rangeOff(c, '0') + 52;
    }
    if (c == '+') {
        return 62;
    }
    if (c == '/') {
        return 63;
    }
    return -(c != '=');
}

#pragma thumb reset
