// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

u32 AOSS_ReadLittleEndian(const u8 *p, s32 n) {
    u32 v = 0;
    const u8 *q = p + (n - 1);
    s32 i;
    for (i = 0; i < n; i++) {
        v = (v << 8) + *q--;
    }
    return v;
}

#pragma thumb reset
