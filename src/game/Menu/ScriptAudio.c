#include <nitro/types.h>
#include "game/Menu/ScriptAudio.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/STAudio.h"
#include "engine/Script/ScriptVm.h"
#include "game/Audio/AudioManager.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"

#pragma thumb on

void ScriptAudio_PlayCue(s32 p0, u8 *p1) {
    STAudio_Play((const char *)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc)), 0, 0);
}

void ScriptAudio_PlayCueByName(void *o, UnkMsg_0204bb30 *m) {
    u32 h;
    u32 r;
    u8 v;
    h = ((u32 (*)(const char *))Audio_HashString)(m->fc->f0);
    r = ((u32 (*)(const char *))Audio_HashString)(data_0210844c);
    if (h == r) {
        v = (*(u8 * *)&gGameData)[0x11e];
        STAudio_SetVolume(r, v == 0 ? 10000 : (u16)((10 - v) * 300));
    }
    STAudio_Play((const char *)h, 0, 0);
}

void ScriptAudio_PlayMusic(s32 p0, u8 *p1) {
    AudioManager_PlayMusic((void *)*(u32 *)((u8 *)&gAudioManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void ScriptAudio_StopMusic(void) {
    ((s32 (*)())AudioManager_StopMusic)(*(u32 *)((u8 *)&gAudioManager));
}

void ScriptAudio_PlayMenuMusic(void) {
    AudioManager_PlayMusic((void *)*(u32 *)((u8 *)&gAudioManager), 0x1e);
}

void ScriptAudio_StopMenuMusic(void) {
    ((s32 (*)())AudioManager_StopMusic)(*(u32 *)((u8 *)&gAudioManager));
}

void ScriptAudio_StopCueByName(s32 p0, u8 *p1) {
    ((s32 (*)())Audio_HashString)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ((s32 (*)())STAudio_Stop)();
}

void ScriptAudio_IsCuePlayingByName(s32 p0, u8 *p1) {
    ((s32 (*)())Audio_HashString)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    s32 t0 = ((s32 (*)())STAudio_IsPlaying)();
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

