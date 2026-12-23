/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 STAudio_GetManager();
s32 iSAL1_AudioManager_SetMuted();

void AudioManager_Unmute(void) {
    s32 t0 = STAudio_GetManager();
    iSAL1_AudioManager_SetMuted(t0, 0);
}

#pragma thumb reset
