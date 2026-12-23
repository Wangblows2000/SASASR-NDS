// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

u32 AOSS_UpdateCrc32(u32 crc, const u8 *p, s32 len, s32 ready, u32 *table) {
    s32 i;
    if (ready == 0) {
        AOSS_MakeCrc32Table(ready, table);
    }
    for (i = 0; i < len; i++) {
        crc = (crc >> 8) ^ table[(u8)(p[i] ^ crc)];
    }
    return crc;
}

#pragma thumb reset
