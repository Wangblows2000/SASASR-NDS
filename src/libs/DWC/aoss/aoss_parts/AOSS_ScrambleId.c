// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_ScrambleId(u8 *buf, s32 len, const char *key, s32 keylen) {
    char *tmp;
    void *tmp2;
    s32 i;
    tmp = ((void * (*)(u32))AOSS_Alloc)(len / 2);
    if (tmp == NULL) {
        return -1;
    }
    tmp2 = ((void * (*)(u32))AOSS_Alloc)(len);
    if (tmp2 == NULL) {
        AOSS_Free((s32)tmp);
        return -1;
    }
    for (i = 0; i < 2; i++) {
        AOSS_MakeScrambleMask(i, tmp, len, key, keylen);
        AOSS_XorSecondHalf(tmp, buf, len);
        AOSS_SwapHalves((s32)buf, len, (s32)tmp2);
    }
    AOSS_Free((s32)tmp);
    AOSS_Free((s32)tmp2);
    return 0;
}

#pragma thumb reset
