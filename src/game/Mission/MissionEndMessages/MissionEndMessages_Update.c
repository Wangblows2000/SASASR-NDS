// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 *gScreenFade;
extern u8 *gRaceResults;
extern u8 gRace[];
extern s32 gFrontEndEntryPoint;
extern s32 gFrontEndEntryOption;

typedef struct UnkObj_0200c7a4 {
    void (**vt)();
} UnkObj_0200c7a4;

typedef struct {
    u32 f0;
    u32 timer;
} UnkStruct_0200c7a4;

void ScreenFade_FadeTo(void *, s32, s32, s32);
void RaceResults_StoreRace(void *, s32);
void Hud_ShowScreen(void *, s32);
UnkObj_0200c7a4 *STAudio_GetManager(void);
void MainLoop_SetNextState(s32);

void MissionEndMessages_Update(UnkStruct_0200c7a4 *p, s32 flag) {
    if (flag == 0) {
        if (p->timer == 60) {
            ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, 0x119a);
            gScreenFade[0x12] = 1;
        } else if (p->timer < 60) {
            UnkObj_0200c7a4 *o = (UnkObj_0200c7a4 *)gScreenFade;
            o->vt[2](o, 1, 0);
        }
        if (--p->timer == 0) {
            UnkObj_0200c7a4 *o;
            RaceResults_StoreRace(gRaceResults, 0);
            Hud_ShowScreen(*(void **)(*(u8 **)gRace + 0x4c), 1);
            o = STAudio_GetManager();
            o->vt[0x64 / 4](o, 2);
            MainLoop_SetNextState(2);
            gFrontEndEntryPoint = 6;
            gFrontEndEntryOption = 0;
        }
    }
}

#pragma thumb reset
