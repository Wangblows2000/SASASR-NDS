/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAudioHeapMan_LockActiveHeaps();

void iSAL1_AudioManager_LockActiveHeaps(void) {
    iSAudioHeapMan_LockActiveHeaps();
}

#pragma thumb reset
