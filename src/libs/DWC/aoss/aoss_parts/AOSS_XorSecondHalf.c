// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

void AOSS_XorSecondHalf(const char *tmp, u8 *buf, s32 len) {
    s32 i;
    s32 half = len / 2;
    for (i = 0; i < half; i++) {
        buf[half + i] ^= tmp[i];
    }
}

#pragma thumb reset
