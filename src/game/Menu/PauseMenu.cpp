// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Menu/PauseMenu.h"
#include "engine/Audio/STAudio.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Input/Pad.h"
#include "engine/Input/Rumble.h"
#include "engine/Movie/Movie.h"
#include "game/Audio/AudioManager.h"
#include "game/HUD/Hud.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/NetErrorMenu.h"
#include "game/Menu/ScreenManager.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Mission/MissionTutorialMode.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetStatus.h"
#include "game/Network/WfcLink.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Results/RaceResults.h"
#include "game/Save/GameData.h"

typedef struct Disp_02008648 Disp_02008648;
typedef struct Game_02008648 Game_02008648;
typedef struct UnkD7c_02008334 UnkD7c_02008334;
typedef struct UnkG_02008c00 UnkG_02008c00;
typedef struct UnkMgr_w11 UnkMgr_w11;
typedef struct UnkStruct_0205ee58_AudioManager_Pause UnkStruct_0205ee58_AudioManager_Pause;
typedef struct UnkStruct_0205ef24_AudioManager_Resume UnkStruct_0205ef24_AudioManager_Resume;
typedef struct VObj_02008648 VObj_02008648;

struct UnkD7c_02008334 {
    u8 pad0[0x338];
    s32 f338;
};

struct UnkG_02008c00 {
    u8 pad0[0x174];
    u8 f174[0xb08 - 0x174];
    s32 fb08;
};

struct VObj_02008648 {
    void **vt;
};

struct Disp_02008648 {
    void **vt;
    u8 pad4[0xd];
    u8 f11;
};

struct Game_02008648 {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[0x10];
    VObj_02008648 *f60;
};

#pragma thumb on
PauseMenu *PauseMenu_ctor(PauseMenu *s) {
    s->keepAudio = 0;
    s->panelState = 0;
    s->confirmState = 0;
    s->connection = 0;
    s->exitState = 0;
    s->isOpen = 0;
    s->isClosing = 0;
    s->inputDelay = 0;
    s->selected = 0;
    s->panelKey = 0;
    s->unk_30 = 0;
    s->unk_38 = 0;
    ((void (*)(u32))ScreenManager_EnableUi)((u32)gScreenManager);
    return s;
}

s32 PauseMenu_dtor(s32 p0) {
    ((s32 (*)(...))ScreenManager_DisableUi)(*(u32 *)((u8 *)&gScreenManager));
    return (s32)p0;
}

#pragma thumb reset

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

#pragma thumb on

static inline BOOL IsMode2_02008334(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

void PauseMenu_Open(PauseMenu *o, s32 a1, u8 a2)
{
    o->keepAudio = a2;
    o->isClosing = 0;
    o->selected = 0;
    o->unk_30 = a1;
    o->isOpen = 1;
    if (o->keepAudio == 0) {
        AudioManager_Pause((UnkStruct_0205ee58_AudioManager_Pause *)gAudioManager);
        ((UnkSnd_02008334 * (*)(void))STAudio_GetManager)()->SetPaused(TRUE);
    }
    STAudio_Play((const char *)0x46987907, 0, 0);
    if (IsMode2_02008334()) {
        o->panelKey = 0x9bd5b581;
        o->optionCount = 1;
        o->options[0] = 0;
    } else {
        switch (*(s32 *)((*(u8 * *)&gGameData) + 0xb08)) {
        case 0:
            if ((*(UnkD7c_02008334 * *)&gRaceResults)->f338 == 4) {
                o->panelKey = 0x9bd5b581;
                o->optionCount = 2;
                o->options[0] = 0;
                o->options[1] = 1;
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
            o->panelKey = 0x6abd0467;
            o->optionCount = 3;
            o->options[0] = 0;
            o->options[1] = 2;
            o->options[2] = 1;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3) {
                o->panelKey = 0x6abd0467;
                o->optionCount = 3;
                o->options[0] = 0;
                o->options[1] = 1;
                o->options[2] = 3;
            } else {
                o->panelKey = 0x9bd5b581;
                o->optionCount = 2;
                o->options[0] = 0;
                o->options[1] = 1;
            }
            break;
        case 16:
            o->panelKey = 0x9bd5b581;
            o->optionCount = 2;
            o->options[0] = 0;
            o->options[1] = 1;
            break;
        }
    }
    ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0x87b8f6a8, 1);
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x87b8f6a8, 0x87ea5032, 0xd5af5591, 0, 1);
    switch (gRace->modeId) {
    case 0:
    case 15:
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xb3c0f266, 0x00cbb147);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x4c1f0774, 0x00cbb147);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xbd1c2a1d, 0x5c0b0281);
        break;
    case 12:
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xb3c0f266, 0x00cbb147);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x272c51a4, 0x8482f001);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x4c1f0774, 0x00cbb147);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xbd1c2a1d, 0x8482f001);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xe57d1dc2, 0x3bfcbe65);
        break;
    case 13:
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xb3c0f266, 0x8eeaa7ce);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x272c51a4, 0x8482f001);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x4c1f0774, 0x8eeaa7ce);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xbd1c2a1d, 0x8482f001);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xe57d1dc2, 0x3bfcbe65);
        break;
    case 14:
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xb3c0f266, 0x9ab799e3);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x272c51a4, 0x8482f001);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x4c1f0774, 0x9ab799e3);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xbd1c2a1d, 0x8482f001);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xe57d1dc2, 0x3bfcbe65);
        break;
    case 1:
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xb3c0f266, 0x4f434424);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x4c1f0774, 0x4f434424);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xbd1c2a1d, 0x8b60eb8f);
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
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xb3c0f266, 0xa0eee2f1);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x4c1f0774, 0xa0eee2f1);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xbd1c2a1d, 0x9c025557);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xe57d1dc2, 0x297b0cb6);
        break;
    case 16:
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xb3c0f266, 0xe7f22f1f);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x272c51a4, 0x8482f001);
        break;
    default:
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xb3c0f266, 0x00cbb147);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x4c1f0774, 0x00cbb147);
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xbd1c2a1d, 0x5c0b0281);
        break;
    }
    Hud_HideScreen(gRace->hud, 0);
    ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), o->panelKey, 1);
    if (IsMode2_02008334())
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0xee287c7a, 1);
    if (o->optionCount == 1 || o->optionCount == 2)
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), o->panelKey, 0x87ea5032, 0xd5af5591, 0, 1);
    else if (o->optionCount == 3)
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), o->panelKey, 0x87ea5032, 0x10c9c71a, 0, 1);
    o->panelState = 1;
    o->connection = NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c));
    o->exitState = 0;
    Rumble_SetPaused(1);
    o->inputDelay = 6;
}

#pragma opt_propagation off

static inline BOOL IsMode2_02008648(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

/* The bool (not BOOL) result matters: it fixes where the FALSE store of `left` is scheduled. */
static inline bool ChkLeft_02008648(Pad *p)
{
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu))) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), 0);
    } else {
        return FALSE;
    }
    if (p->up == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline bool ChkRight_02008648(Pad *p)
{
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu))) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), 0);
    } else {
        return FALSE;
    }
    if (p->down == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline bool ChkA_02008648(Pad *p)
{
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu))) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), 0);
    } else {
        return FALSE;
    }
    if (p->a == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline bool ChkB_02008648(Pad *p)
{
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu))) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), 0);
    } else {
        return FALSE;
    }
    if (p->start == 1) {
        return TRUE;
    }
    return FALSE;
}

void PauseMenu_Update(Obj_02008648 *o)
{
    BOOL touch;
    BOOL left;
    Pad *pa;
    Pad *pb;
    BOOL right;
    BOOL a;
    BOOL b;
    s32 v;
    u32 i;

    if (o->f14 > 0) {
        o->f14--;
    }
    if (o->f0 == 1 && ((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), o->f1c)) {
        ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0x32fbc2cf, 1);
        ((void (*)(void *, u32, u32, s32))UiSceneManager_JumpToLabel)(((u8 *)&gUiSceneManager), 0x32fbc2cf, kPauseCursorPoses[o->f18], 1);
        o->f0 = 2;
    } else if (o->f0 == 3 && ((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), o->f1c)) {
        o->f0 = 0;
    }
    if (o->f4 == 1 && ((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), 0x4835d131)) {
        o->f4 = 2;
    } else if (o->f4 == 3 && ((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), 0x4835d131)) {
        o->f4 = 0;
    }
    if (o->f10 == 0) {
        return;
    }
    left = ChkLeft_02008648(gPad);
    right = ChkRight_02008648(gPad);
    touch = Pad_IsBJustPressed(gPad);
    pa = gPad;
    a = ChkA_02008648(pa);
    pb = gPad;
    b = ChkB_02008648(pb);

    if (o->fc != 0 && o->fc != 3) {
        switch (o->fc) {
        case 1:
            if (o->f24[o->f18] == 3) {
                o->fc = 3;
            } else if (NetManager_IsStopped((UnkMgr_w11 *)(*(void * *)data_027e018c), 0)) {
                o->fc = 3;
                if (o->f8 == 3) {
                    ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x9cfb0031, 0xca9d0120);
                    ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0x84aba7e8, 1);
                    ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0xa1572318, 1);
                    ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x84aba7e8, 0xa0fa5ea4);
                    ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0x4dc048d1, 1);
                    ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0x5d6fa064, 1);
                    o->fc = 2;
                }
            }
            break;
        case 2:
            if (ChkA_02008648(gPad)) {
                o->fc = 3;
            }
            break;
        case 3:
            break;
        }
        if (o->fc == 3) {
            PauseMenu_Close((Obj_02008cc4 *)o, 0);
        }
    } else if (o->f4 == 2) {
        if (a || b) {
            STAudio_Play((const char *)0x46987907, 0, 0);
            PauseMenu_SetFrontEndEntry((PauseMenu *)o);
            o->fc = 1;
            if (o->f24[o->f18] != 3) {
                NetManager_Stop((u8 *)(*(void * *)data_027e018c));
                NetStatus_SetIgnoreDisconnects(1);
                if (o->f8 == 3) {
                    ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x9cfb0031, 0x209d78dc);
                    ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0x84aba7e8, 1);
                    ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0xa1572318, 1);
                    ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0x4dc048d1, 1);
                    ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0x5d6fa064, 1);
                }
            } else {
                NetManager_GetWfcLink((u8 *)(*(void * *)data_027e018c));
                ((void (*)(void))WfcLink_RequestLeaveMatch)();
                NetStatus_SetIgnoreDisconnects(1);
            }
        } else if (touch) {
            STAudio_Play((const char *)0x9fb7a417, 0, 0);
            ((void (*)(void *, u32, u32, u32, s32, s32))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
            o->f4 = 3;
            if (o->f11 == 0) {
                ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), o->f1c, 1);
                if (IsMode2_02008648()) {
                    ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0xee287c7a, 1);
                }
                if ((u32)(o->f20 - 1) <= 1) {
                    ((void (*)(void *, u32, u32, u32, s32, s32))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), o->f1c, 0x87ea5032, 0xd5af5591, 0, 1);
                } else if (o->f20 == 3) {
                    ((void (*)(void *, u32, u32, u32, s32, s32))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), o->f1c, 0x87ea5032, 0x10c9c71a, 0, 1);
                }
                o->f0 = 1;
                o->f8 = NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c));
                o->fc = 0;
            }
        }
    } else if (o->f0 == 2 && o->f14 == 0) {
        if (left && o->f18 > 0) {
            STAudio_Play((const char *)0xfb699f5a, 0, 0);
            o->f18--;
            ((void (*)(void *, u32, u32, s32))UiSceneManager_JumpToLabel)(((u8 *)&gUiSceneManager), 0x32fbc2cf, kPauseCursorPoses[o->f18], 1);
        } else if (right && o->f18 < o->f20 - 1) {
            STAudio_Play((const char *)0xfb699f5a, 0, 0);
            o->f18++;
            ((void (*)(void *, u32, u32, s32))UiSceneManager_JumpToLabel)(((u8 *)&gUiSceneManager), 0x32fbc2cf, kPauseCursorPoses[o->f18], 1);
        } else if (b || touch) {
            STAudio_Play((const char *)0x9fb7a417, 0, 0);
            i = 0;
            do {
                if (o->f24[i] == 0) {
                    o->f18 = i;
                    break;
                }
                i++;
            } while (i < 4);
            PauseMenu_Close((Obj_02008cc4 *)o, 0);
        }
        if (a) {
            STAudio_Play((const char *)0x46987907, 0, 0);
{
                s32 ofs = o->f18 * 4;
                s32 *p = o->f24;
                p = (s32 *)((u8 *)p + ofs);
                v = *p;
            }
            if (v == 1 || v == 3) {
                if (o->f8 == 3 && v == 1) {
                    ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x9cfb0031, 0x04903a60);
                } else {
                    ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x9cfb0031, 0x8e57a80f);
                }
                ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0x4835d131, 1);
                ((void (*)(void *, u32, u32, u32, s32, s32))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), 0x4835d131, 0x87ea5032, 0xd5af5591, 0, 1);
                o->f4 = 1;
                ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0x32fbc2cf, 1);
                if ((u32)(o->f20 - 1) <= 1) {
                    ((void (*)(void *, u32, u32, u32, s32, s32))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), o->f1c, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
                } else if (o->f20 == 3) {
                    ((void (*)(void *, u32, u32, u32, s32, s32))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), o->f1c, 0xcf96ea4e, 0x01866cd1, 0, 1);
                }
                o->f0 = 3;
            } else {
                PauseMenu_Close((Obj_02008cc4 *)o, 0);
            }
        }
    }

    if (o->f11 != 0 && o->f0 == 0 && o->f4 == 0) {
        Hud_ShowScreen((Hud *)(*(Game_02008648 * *)&gRace)->f4c, 0);
        if (((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), o->f1c) && (*(Disp_02008648 * *)&gScreenFade)->f11 == 0) {
            NetStatus_SetIgnoreDisconnects(0);
            AudioManager_Resume((UnkStruct_0205ef24_AudioManager_Resume *)(*(void * *)&gAudioManager));
            o->f11 = 0;
            o->f10 = 0;
            switch (o->f24[o->f18]) {
            case 0: {
                VObj_02008648 *s = (VObj_02008648 *)STAudio_GetManager();
                ((void (*)(VObj_02008648 *, s32))s->vt[28])(s, 0);
                Rumble_SetPaused(0);
                break;
            }
            case 2:
                ((void (*)(VObj_02008648 *))(*(Game_02008648 * *)&gRace)->f60->vt[29])((*(Game_02008648 * *)&gRace)->f60);
                MainLoop_SetNextState(3);
                break;
            case 1:
            case 3:
                (*(u8 * *)&gGameData)[0xbd1] = 1;
                ((void (*)(VObj_02008648 *))(*(Game_02008648 * *)&gRace)->f60->vt[29])((*(Game_02008648 * *)&gRace)->f60);
                MainLoop_SetNextState(2);
                break;
            }
        }
    }
    ((void (*)(Disp_02008648 *, s32, s32))(*(Disp_02008648 * *)&gScreenFade)->vt[2])((*(Disp_02008648 * *)&gScreenFade), 1, 0);
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

void GameMode_OnQuit(void) {
}

static inline void SetMode_02008c00(void)
{
    switch ((*(UnkG_02008c00 * *)&gGameData)->fb08) {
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
        gFrontEndEntryPoint = 6;
        break;
    case 16:
        if (gRace->mode != NULL && ((BOOL (*)(void))MissionTutorialMode_IsComplete)()) {
            SaveData_UnlockChallenge((SaveData *)(*(UnkG_02008c00 * *)&gGameData)->f174, 0x1f);
        }
        gFrontEndEntryPoint = 10;
        break;
    default:
        gFrontEndEntryPoint = 10;
        break;
    }
}
void PauseMenu_SetFrontEndEntry(PauseMenu *o)
{
    if (NetManager_GetWfsShare((u8 *)(*(void * *)data_027e018c))) {
        gFrontEndEntryPoint = 4;
    } else {
        SetMode_02008c00();
    }
    switch (o->connection) {
    case 0:
        gFrontEndEntryOption = 0;
        break;
    case 1:
    case 2:
        gFrontEndEntryOption = 1;
        break;
    case 3:
        gFrontEndEntryOption = 2;
        break;
    }
}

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
            RaceResults_StoreRace((u8 *)gRaceResults, 1);
            ScreenFade_FadeTo((u8 *)gScreenFade, 0x7fff, 0x1f, 0x1800);
            gScreenFade->enabled = 1;
            ((void (*)(void *))AudioManager_StopMusic)(gAudioManager);
            AudioManager_Update(gAudioManager, 0);
        }
    }
    if (o->f0 == 2) {
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x32fbc2cf, 1);
        if ((u32)(o->f20 - 1) <= 1) {
            UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), o->f1c, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        } else if (o->f20 == 3) {
            UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), o->f1c, 0xcf96ea4e, 0x01866cd1, 0, 1);
        }
        o->f0 = 3;
    } else {
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        o->f4 = 3;
        if (o->f11 == 0) {
            ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), o->f1c, 1);
            if (IsMode2_02008cc4()) {
                UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0xee287c7a, 1);
            }
            if ((u32)(o->f20 - 1) <= 1) {
                UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), o->f1c, 0x87ea5032, 0xd5af5591, 0, 1);
            } else if (o->f20 == 3) {
                UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), o->f1c, 0x87ea5032, 0x10c9c71a, 0, 1);
            }
            o->f0 = 1;
            o->f8 = NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c));
            o->fc = 0;
        }
    }
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x87b8f6a8, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
}

#pragma thumb reset

