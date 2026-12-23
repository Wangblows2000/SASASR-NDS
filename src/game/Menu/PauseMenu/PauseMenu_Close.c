#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    s32 f14;
    s32 f18;
    u32 f1c;
    s32 f20;
    s32 f24[4];
} Obj_02008cc4;

typedef struct {
    u8 pad0[0x12];
    u8 f12;
} Disp_02008cc4;

extern u8 gUiSceneManager[];
extern void *gRaceResults;
extern Disp_02008cc4 *gScreenFade;
extern void *gAudioManager;
extern void *data_027e018c;

void RaceResults_StoreRace(void *, s32);
void ScreenFade_FadeTo(Disp_02008cc4 *, s32, s32, s32);
void AudioManager_StopMusic(void *);
void AudioManager_Update(void *, s32);
void UiSceneManager_HideObject(void *, u32, s32);
void UiSceneManager_ShowObject(void *, u32, s32);
void UiSceneManager_PlayAnim(void *, u32, u32, u32, s32, s32);
s32 NetManager_GetLinkType(void *);

#pragma thumb on

static inline BOOL IsMode2_02008cc4(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

void PauseMenu_Close(Obj_02008cc4 *o, BOOL flag)
{
    if (flag) {
        o->f10 = 0;
        o->f11 = 0;
    } else {
        o->f11 = 1;
        if ((u32)(o->f24[o->f18] - 1) <= 2) {
            RaceResults_StoreRace(gRaceResults, 1);
            ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, 0x1800);
            gScreenFade->f12 = 1;
            AudioManager_StopMusic(gAudioManager);
            AudioManager_Update(gAudioManager, 0);
        }
    }
    if (o->f0 == 2) {
        UiSceneManager_HideObject(gUiSceneManager, 0x32fbc2cf, 1);
        if ((u32)(o->f20 - 1) <= 1) {
            UiSceneManager_PlayAnim(gUiSceneManager, o->f1c, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        } else if (o->f20 == 3) {
            UiSceneManager_PlayAnim(gUiSceneManager, o->f1c, 0xcf96ea4e, 0x01866cd1, 0, 1);
        }
        o->f0 = 3;
    } else {
        UiSceneManager_PlayAnim(gUiSceneManager, 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        o->f4 = 3;
        if (o->f11 == 0) {
            UiSceneManager_ShowObject(gUiSceneManager, o->f1c, 1);
            if (IsMode2_02008cc4()) {
                UiSceneManager_HideObject(gUiSceneManager, 0xee287c7a, 1);
            }
            if ((u32)(o->f20 - 1) <= 1) {
                UiSceneManager_PlayAnim(gUiSceneManager, o->f1c, 0x87ea5032, 0xd5af5591, 0, 1);
            } else if (o->f20 == 3) {
                UiSceneManager_PlayAnim(gUiSceneManager, o->f1c, 0x87ea5032, 0x10c9c71a, 0, 1);
            }
            o->f0 = 1;
            o->f8 = NetManager_GetLinkType(data_027e018c);
            o->fc = 0;
        }
    }
    UiSceneManager_PlayAnim(gUiSceneManager, 0x87b8f6a8, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
}

#pragma thumb reset
