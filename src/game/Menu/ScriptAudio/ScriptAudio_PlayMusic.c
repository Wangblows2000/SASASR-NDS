/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gAudioManager[];
s32 AudioManager_PlayMusic();

void ScriptAudio_PlayMusic(s32 p0, u8 *p1) {
    AudioManager_PlayMusic(*(u32 *)gAudioManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
