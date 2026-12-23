#include <nitro/types.h>
#include "w49/valarm.h"

#pragma thumb on

s32 OSi_CompareVCount(W49VAlarm *alarm, u32 frame, s32 vcount) {
    s32 df = frame - alarm->frame;
    s32 dv = vcount - alarm->fire;
    if (df < 0 || (df == 0 && dv < 0)) {
        return 0;
    }
    if (dv < 0) {
        dv += 0x107;
    }
    if (dv <= alarm->delay) {
        return 1;
    }
    return 2;
}

#pragma thumb reset
