/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAudioHeapMan_UnlockActiveHeaps();

void iSAL1_AudioManager_UnlockActiveHeaps(void) {
    iSAudioHeapMan_UnlockActiveHeaps();
}

#pragma thumb reset
