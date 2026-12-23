#include <nitro/types.h>
#include "game/Mission/MissionEndMessages.h"
#include "engine/Audio/STAudio.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Movie/Movie.h"
#include "game/Audio/AudioManager.h"
#include "game/HUD/Hud.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/NetErrorMenu.h"
#include "game/Menu/ScriptRace.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Results/RaceResults.h"

typedef struct UnkObj_0200c688 UnkObj_0200c688;
typedef struct UnkObj_0200c7a4 UnkObj_0200c7a4;

struct UnkObj_0200c688 {
    void (**vt)();
};

struct UnkObj_0200c7a4 {
    void (**vt)();
};

#pragma thumb on

s32 MissionEndMessages_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0xf0;
    return (s32)p0;
}

void MissionEndMessages_dtor(void) {
}

void MissionEndMessages_PlayResult(s32 *p, s32 a, s32 b) {
    s32 id;
    UnkObj_0200c688 *o;
    *p = a;
    AudioManager_CancelRevengeMusic((UnkStruct_0205f070 *)gAudioManager);
    id = 0x1c;
    if (b == 0) {
        id = 0x1d;
    }
    o = (UnkObj_0200c688 *)STAudio_GetManager();
    o->vt[0x60 / 4](o, (u16)id);
    o = (UnkObj_0200c688 *)STAudio_GetManager();
    o->vt[0x68 / 4](o, 0x46);
    {
        void *r = Race_GetLocalRacer(*(void **)((u8 *)&gRace));
        if (r != NULL) {
            Racer_PlayResultVoice(r, b);
        }
    }
    Hud_HideScreen(*(void **)(*(u8 **)((u8 *)&gRace) + 0x4c), 0);
}

void MissionEndMessages_ShowPlace(void *self, s32 n) {
    s32 idx = n - 1;
    UiSceneManager_SwapTexture((s32)((u8 *)&gUiSceneManager), 0x8d273a4a, kMissionPlaceTextures[idx], 1);
    UiSceneManager_SetTexture((s32)((u8 *)&gUiSceneManager), 0x8d273a4a, kMissionPlaceTextures[idx]);
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x91081d04, 0x60b1fef3, 0x797fa9cc, 0, 1);
}

void MissionEndMessages_ShowTimeUp(void) {
    UiSceneManager_SwapTexture((s32)((u8 *)&gUiSceneManager), 0xec7fda0b, 0xd3005e50, 1);
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0xbc254e16, 0x60b1fef3, 0x48ad07d4, 0, 1);
}

void MissionEndMessages_ShowFinish(void) {
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0xbc254e16, 0x60b1fef3, 0x48ad07d4, 0, 1);
}

void MissionEndMessages_Update(MissionEndMessages *p, s32 flag) {
    if (flag == 0) {
        if ((u32)p->framesLeft == 60) {
            ScreenFade_FadeTo((*(u8 * *)&gScreenFade), 0x7fff, 0x1f, 0x119a);
            (*(u8 * *)&gScreenFade)[0x12] = 1;
        } else if ((u32)p->framesLeft < 60) {
            UnkObj_0200c7a4 *o = (UnkObj_0200c7a4 *)(*(u8 * *)&gScreenFade);
            o->vt[2](o, 1, 0);
        }
        if (--(*(u32 *)&p->framesLeft) == 0) {
            UnkObj_0200c7a4 *o;
            RaceResults_StoreRace((u8 *)gRaceResults, 0);
            Hud_ShowScreen(*(void **)(*(u8 **)((u8 *)&gRace) + 0x4c), 1);
            o = (UnkObj_0200c7a4 *)STAudio_GetManager();
            o->vt[0x64 / 4](o, 2);
            MainLoop_SetNextState(2);
            gFrontEndEntryPoint = 6;
            gFrontEndEntryOption = 0;
        }
    }
}

#pragma thumb reset

