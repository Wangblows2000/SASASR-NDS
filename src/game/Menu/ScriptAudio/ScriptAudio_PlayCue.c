/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 STAudio_Play();

void ScriptAudio_PlayCue(s32 p0, u8 *p1) {
    STAudio_Play(*(u32 *)*(u32 *)((u8 *)p1 + 0xc), 0, 0);
}

#pragma thumb reset
