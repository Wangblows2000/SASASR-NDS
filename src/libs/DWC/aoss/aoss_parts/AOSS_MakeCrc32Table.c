// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

void AOSS_MakeCrc32Table(s32 unused, u32 *table) {
    u32 c;
    s32 i;
    s32 k;
    for (i = 0; i < 0x100; i++) {
        c = i;
        for (k = 0; k < 8; k++) {
            if (c & 1) {
                c = (c >> 1) ^ 0xedb88320;
            } else {
                c >>= 1;
            }
        }
        *table++ = c;
    }
}

#pragma thumb reset
