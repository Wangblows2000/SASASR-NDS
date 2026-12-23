// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_SendRequest(s32 mode, void *a, void *b, void *c) {
    switch (mode) {
    case 0:
        AOSS_SetProgress(2);
        return AOSS_SendInitRequest((s32)a, b, c);
    case 1:
        AOSS_SetProgress(3);
        return AOSS_SendSecurityRequest((s32)a, b, c);
    case 2:
        AOSS_SetProgress(5);
        return AOSS_SendFinishRequest(a, b, c);
    }
    return -1;
}

#pragma thumb reset
