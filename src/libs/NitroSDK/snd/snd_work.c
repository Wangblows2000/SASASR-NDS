#include <nitro/types.h>
#include "libs/NitroSDK/snd/snd_work.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/snd/snd_command.h"

#pragma thumb on

s32 SND_GetPlayerStatus(void) {
    DC_InvalidateRange((void *)(*(u32 *)SNDi_SharedWork + 0x4), 4);
    return *(u32 *)((u8 *)*(u32 *)SNDi_SharedWork + 0x4);
}

s32 SND_GetChannelStatus(void) {
    DC_InvalidateRange((void *)(*(u32 *)SNDi_SharedWork + 0x8), 2);
    return *(u16 *)((u8 *)*(u32 *)SNDi_SharedWork + 0x8);
}

s32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange((void *)(*(u32 *)SNDi_SharedWork), 4);
    return *(u32 *)*(u32 *)SNDi_SharedWork;
}

#pragma thumb reset

/* Sound work area shared with the ARM7: the header words are volatile. */

#pragma thumb on
void SNDi_InitSharedWork(W187SndShared *p) {
    s32 i, j;

    p->x4 = 0;
    p->x8 = 0;
    p->xa = 0;
    p->x0 = 0;
    for (i = 0; i < 16; i++) {
        p->trk[i].x20 = 0;
        for (j = 0; j < 16; j++) {
            p->trk[i].note[j] = -1;
        }
    }
    for (i = 0; i < 16; i++) {
        p->x260[i] = -1;
    }
    DC_FlushRange(p, sizeof(W187SndShared));
}
#pragma thumb reset

