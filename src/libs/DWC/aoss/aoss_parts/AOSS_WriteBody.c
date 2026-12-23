// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

void AOSS_WriteBody(s32 mode, AossCipherBody *out, const void *src, s16 *lenp, u16 *flag, void *x) {
    if (mode == 1) {
        *flag = 1;
        AOSS_EncryptBody(src, out->data, *lenp, x, &out->iv, sAossSessionId, 8);
        out->length = ((u16 (*)(u16))AOSS_HToNs)(*lenp);
        *lenp = *lenp + 4;
    } else {
        AOSS_MemCpy((s32)out, (s32)src, *lenp);
    }
}

#pragma thumb reset
