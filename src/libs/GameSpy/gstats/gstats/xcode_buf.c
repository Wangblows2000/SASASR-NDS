#include <nitro/types.h>

#pragma thumb on

extern char *sXcodeKey_gstats;

void xcode_buf(char *buf, s32 len) {
    s32 i = 0;
    char *k = sXcodeKey_gstats;
    for (; i < len; i++) {
        buf[i] ^= *k;
        k++;
        if (*k == 0) {
            k = sXcodeKey_gstats;
        }
    }
}

#pragma thumb reset
