#include <nitro/types.h>

#pragma thumb on

u8 DWCi_BACKUPlConvMaskCidr(const u8 *p) {
    s32 n;
    s32 i;
    s32 j;
    i = 0;
    n = 0;
    for (; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            if ((p[i] >> j) & 1) {
                n++;
            }
        }
    }
    return n;
}

#pragma thumb reset
