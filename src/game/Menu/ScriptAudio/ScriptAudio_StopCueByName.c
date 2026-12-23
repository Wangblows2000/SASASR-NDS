/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Audio_HashString();
s32 STAudio_Stop();

void ScriptAudio_StopCueByName(s32 p0, u8 *p1) {
    Audio_HashString(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    STAudio_Stop();
}

#pragma thumb reset
