// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_MemCmp(const u8 *a, const u8 *b, s32 n) {
    s32 d = 0;
    while (n-- > 0 && (d = *a - *b) == 0) {
        a++;
        b++;
    }
    return d;
}

#pragma thumb reset
