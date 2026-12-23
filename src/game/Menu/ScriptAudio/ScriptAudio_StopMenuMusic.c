/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gAudioManager[];
s32 AudioManager_StopMusic();

void ScriptAudio_StopMenuMusic(void) {
    AudioManager_StopMusic(*(u32 *)gAudioManager);
}

#pragma thumb reset
