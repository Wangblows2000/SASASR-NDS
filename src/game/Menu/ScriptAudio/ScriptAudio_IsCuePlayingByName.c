/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Audio_HashString();
s32 STAudio_IsPlaying();
s32 ScriptVariant_SetInt();

void ScriptAudio_IsCuePlayingByName(s32 p0, u8 *p1) {
    Audio_HashString(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    s32 t0 = STAudio_IsPlaying();
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
