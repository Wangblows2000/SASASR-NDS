// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_unk_020771c0(u8 *src, void *dst) {
    AossRecord *t = (AossRecord *)(src + 6);
    s32 n = AOSS_NToHs(t->length);
    if (n <= 0) {
        return -1;
    }
    if (t->type != 0x70) {
        return -1;
    }
    AOSS_MemCpy((s32)dst, (s32)t->data, n);
    return 0;
}

#pragma thumb reset
