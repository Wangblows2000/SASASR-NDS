#include <nitro/types.h>

#pragma thumb on

extern void *gAudioManager;
extern u8 gRace[];

typedef struct UnkObj_0200c688 {
    void (**vt)();
} UnkObj_0200c688;

void AudioManager_CancelRevengeMusic(void *);
UnkObj_0200c688 *STAudio_GetManager(void);
void *Race_GetLocalRacer(void *);
void Racer_PlayResultVoice(void *, s32);
void Hud_HideScreen(void *, s32);

void MissionEndMessages_PlayResult(s32 *p, s32 a, s32 b) {
    s32 id;
    UnkObj_0200c688 *o;
    *p = a;
    AudioManager_CancelRevengeMusic(gAudioManager);
    id = 0x1c;
    if (b == 0) {
        id = 0x1d;
    }
    o = STAudio_GetManager();
    o->vt[0x60 / 4](o, (u16)id);
    o = STAudio_GetManager();
    o->vt[0x68 / 4](o, 0x46);
    {
        void *r = Race_GetLocalRacer(*(void **)gRace);
        if (r != NULL) {
            Racer_PlayResultVoice(r, b);
        }
    }
    Hud_HideScreen(*(void **)(*(u8 **)gRace + 0x4c), 0);
}

#pragma thumb reset
