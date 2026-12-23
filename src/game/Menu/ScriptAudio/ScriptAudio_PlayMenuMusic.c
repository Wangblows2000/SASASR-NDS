/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gAudioManager[];
s32 AudioManager_PlayMusic();

void ScriptAudio_PlayMenuMusic(void) {
    AudioManager_PlayMusic(*(u32 *)gAudioManager, 0x1e);
}

#pragma thumb reset
