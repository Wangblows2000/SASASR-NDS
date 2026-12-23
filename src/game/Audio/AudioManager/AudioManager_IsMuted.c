/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 STAudio_GetManager();
s32 iSAL1_AudioManager_IsMuted();

void AudioManager_IsMuted(void) {
    STAudio_GetManager();
    iSAL1_AudioManager_IsMuted();
}

#pragma thumb reset
