#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_CheckPrintable(const u8 *s, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        u8 c = *s++;
        if (c < 0x20 || c > 0x7f) {
            return -1;
        }
    }
    return 0;
}

#pragma thumb reset
