/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 STAudio_GetManager();

void AudioManager_StopMusic(void) {
    s32 t0 = STAudio_GetManager();
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x64))(t0, 0);
}

#pragma thumb reset
