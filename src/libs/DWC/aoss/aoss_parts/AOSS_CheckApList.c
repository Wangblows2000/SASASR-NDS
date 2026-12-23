// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_CheckApList(UnkStruct_0207693c *c) {
    s32 ret;
    s32 n;
    s32 hits;
    s32 i;
    ret = 0;
    hits = 0;
    n = c->count;
    if (n == 0) {
        return 5;
    }
    if ((u32)n > 0x40) {
        n = 0x40;
    }
    for (i = 0; i < n; i++) {
        if ((c->e[i].flags & 1) && c->e[i].id == AOSS_StrLen(data_0210d4d0)) {
            if (AOSS_MemCmp(c->e[i].name, data_0210d4d0, AOSS_StrLen(data_0210d4d0)) == 0) {
                hits++;
            }
        }
    }
    if (hits > 1) {
        ret = 4;
    }
    if (hits == 0) {
        ret = 5;
    }
    return ret;
}

#pragma thumb reset
