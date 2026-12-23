// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkSnd_02008334 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void SetPaused(BOOL on);
};

typedef struct {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    s32 fc;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    s32 f14;
    s32 f18;
    u32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    u8 f34;
} UnkObj_02008334;

typedef struct {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[0x778 - 0x50];
    s32 f778;
} UnkG6c_02008334;

typedef struct {
    u8 pad0[0x338];
    s32 f338;
} UnkD7c_02008334;

extern "C" {
extern u8 gUiSceneManager[];
extern void *gAudioManager;
extern u8 *gGameData;
extern UnkD7c_02008334 *gRaceResults;
extern void *data_027e018c;
extern UnkG6c_02008334 *gRace;

void AudioManager_Pause(void *);
UnkSnd_02008334 *STAudio_GetManager(void);
void STAudio_Play(u32, s32, s32);
void UiSceneManager_ShowObject(void *, u32, s32);
void UiSceneManager_HideObject(void *, u32, s32);
void UiSceneManager_PlayAnim(void *, u32, u32, u32, s32, s32);
void UiSceneManager_SetText(void *, u32, u32);
s32 NetManager_GetLinkType(void *);
void Hud_HideScreen(void *, s32);
void Rumble_SetPaused(s32);
void PauseMenu_Open(UnkObj_02008334 *o, s32 a1, u8 a2);
}

#pragma thumb on

static inline BOOL IsMode2_02008334(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

void PauseMenu_Open(UnkObj_02008334 *o, s32 a1, u8 a2)
{
    o->f34 = a2;
    o->f11 = 0;
    o->f18 = 0;
    o->f30 = a1;
    o->f10 = 1;
    if (o->f34 == 0) {
        AudioManager_Pause(gAudioManager);
        STAudio_GetManager()->SetPaused(TRUE);
    }
    STAudio_Play(0x46987907, 0, 0);
    if (IsMode2_02008334()) {
        o->f1c = 0x9bd5b581;
        o->f20 = 1;
        o->f24 = 0;
    } else {
        switch (*(s32 *)(gGameData + 0xb08)) {
        case 0:
            if (gRaceResults->f338 == 4) {
                o->f1c = 0x9bd5b581;
                o->f20 = 2;
                o->f24 = 0;
                o->f28 = 1;
                break;
            }
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            o->f1c = 0x6abd0467;
            o->f20 = 3;
            o->f24 = 0;
            o->f28 = 2;
            o->f2c = 1;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            if (NetManager_GetLinkType(data_027e018c) == 3) {
                o->f1c = 0x6abd0467;
                o->f20 = 3;
                o->f24 = 0;
                o->f28 = 1;
                o->f2c = 3;
            } else {
                o->f1c = 0x9bd5b581;
                o->f20 = 2;
                o->f24 = 0;
                o->f28 = 1;
            }
            break;
        case 16:
            o->f1c = 0x9bd5b581;
            o->f20 = 2;
            o->f24 = 0;
            o->f28 = 1;
            break;
        }
    }
    UiSceneManager_ShowObject(gUiSceneManager, 0x87b8f6a8, 1);
    UiSceneManager_PlayAnim(gUiSceneManager, 0x87b8f6a8, 0x87ea5032, 0xd5af5591, 0, 1);
    switch (gRace->f778) {
    case 0:
    case 15:
        UiSceneManager_SetText(gUiSceneManager, 0xb3c0f266, 0x00cbb147);
        UiSceneManager_SetText(gUiSceneManager, 0x4c1f0774, 0x00cbb147);
        UiSceneManager_SetText(gUiSceneManager, 0xbd1c2a1d, 0x5c0b0281);
        break;
    case 12:
        UiSceneManager_SetText(gUiSceneManager, 0xb3c0f266, 0x00cbb147);
        UiSceneManager_SetText(gUiSceneManager, 0x272c51a4, 0x8482f001);
        UiSceneManager_SetText(gUiSceneManager, 0x4c1f0774, 0x00cbb147);
        UiSceneManager_SetText(gUiSceneManager, 0xbd1c2a1d, 0x8482f001);
        UiSceneManager_SetText(gUiSceneManager, 0xe57d1dc2, 0x3bfcbe65);
        break;
    case 13:
        UiSceneManager_SetText(gUiSceneManager, 0xb3c0f266, 0x8eeaa7ce);
        UiSceneManager_SetText(gUiSceneManager, 0x272c51a4, 0x8482f001);
        UiSceneManager_SetText(gUiSceneManager, 0x4c1f0774, 0x8eeaa7ce);
        UiSceneManager_SetText(gUiSceneManager, 0xbd1c2a1d, 0x8482f001);
        UiSceneManager_SetText(gUiSceneManager, 0xe57d1dc2, 0x3bfcbe65);
        break;
    case 14:
        UiSceneManager_SetText(gUiSceneManager, 0xb3c0f266, 0x9ab799e3);
        UiSceneManager_SetText(gUiSceneManager, 0x272c51a4, 0x8482f001);
        UiSceneManager_SetText(gUiSceneManager, 0x4c1f0774, 0x9ab799e3);
        UiSceneManager_SetText(gUiSceneManager, 0xbd1c2a1d, 0x8482f001);
        UiSceneManager_SetText(gUiSceneManager, 0xe57d1dc2, 0x3bfcbe65);
        break;
    case 1:
        UiSceneManager_SetText(gUiSceneManager, 0xb3c0f266, 0x4f434424);
        UiSceneManager_SetText(gUiSceneManager, 0x4c1f0774, 0x4f434424);
        UiSceneManager_SetText(gUiSceneManager, 0xbd1c2a1d, 0x8b60eb8f);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        UiSceneManager_SetText(gUiSceneManager, 0xb3c0f266, 0xa0eee2f1);
        UiSceneManager_SetText(gUiSceneManager, 0x4c1f0774, 0xa0eee2f1);
        UiSceneManager_SetText(gUiSceneManager, 0xbd1c2a1d, 0x9c025557);
        UiSceneManager_SetText(gUiSceneManager, 0xe57d1dc2, 0x297b0cb6);
        break;
    case 16:
        UiSceneManager_SetText(gUiSceneManager, 0xb3c0f266, 0xe7f22f1f);
        UiSceneManager_SetText(gUiSceneManager, 0x272c51a4, 0x8482f001);
        break;
    default:
        UiSceneManager_SetText(gUiSceneManager, 0xb3c0f266, 0x00cbb147);
        UiSceneManager_SetText(gUiSceneManager, 0x4c1f0774, 0x00cbb147);
        UiSceneManager_SetText(gUiSceneManager, 0xbd1c2a1d, 0x5c0b0281);
        break;
    }
    Hud_HideScreen(gRace->f4c, 0);
    UiSceneManager_ShowObject(gUiSceneManager, o->f1c, 1);
    if (IsMode2_02008334())
        UiSceneManager_HideObject(gUiSceneManager, 0xee287c7a, 1);
    if (o->f20 == 1 || o->f20 == 2)
        UiSceneManager_PlayAnim(gUiSceneManager, o->f1c, 0x87ea5032, 0xd5af5591, 0, 1);
    else if (o->f20 == 3)
        UiSceneManager_PlayAnim(gUiSceneManager, o->f1c, 0x87ea5032, 0x10c9c71a, 0, 1);
    o->f0 = 1;
    o->f8 = NetManager_GetLinkType(data_027e018c);
    o->fc = 0;
    Rumble_SetPaused(1);
    o->f14 = 6;
}

#pragma thumb reset
