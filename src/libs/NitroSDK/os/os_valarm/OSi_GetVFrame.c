#include <nitro/types.h>
#include "w49/valarm.h"

#pragma thumb on

u32 OSi_GetVFrame(s32 vcount) {
    u32 enabled = OS_DisableInterrupts();
    if (vcount < OSi_UseVAlarm.prevVCount) {
        OSi_UseVAlarm.frameCount++;
    }
    OSi_UseVAlarm.prevVCount = vcount;
    OS_RestoreInterrupts(enabled);
    return OSi_UseVAlarm.frameCount;
}

#pragma thumb reset
