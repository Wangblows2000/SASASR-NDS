// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Menu/NetErrorMenu.h"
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
#include "game/Menu/ScreenManager.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetStatus.h"
#include "game/Network/WfcLink.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Results/RaceResults.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkMgr_w11 UnkMgr_w11;
typedef struct UnkStruct_0205ee58_AudioManager_Pause UnkStruct_0205ee58_AudioManager_Pause;
typedef struct UnkStruct_0205ef24_AudioManager_Resume UnkStruct_0205ef24_AudioManager_Resume;

struct UnkSub_02008e40 {
    void *f0;
    void *f4;
    void Init(void *p) {
        f0 = UiTextSource_vtable;
        f4 = p;
    }
};

struct UnkStruct_02008e40_NetErrorMenu_ctor {
    u32 f0;
    u8 f4;
    u8 f5;
    u32 f8;
    u32 fc;
    u8 f10;
    UnkSub_02008e40 sub;
    u8 buf[4];
};

#pragma thumb on
extern "C" UnkStruct_02008e40_NetErrorMenu_ctor *NetErrorMenu_ctor(UnkStruct_02008e40_NetErrorMenu_ctor *s) {
    UnkSub_02008e40 *sub;
    s->f0 = 0;
    sub = &s->sub;
    s->f4 = 0;
    s->f5 = 0;
    s->f8 = 0;
    s->fc = 0;
    s->f10 = 0;
    sub->Init(s->buf);
    ((void (*)(u32))ScreenManager_EnableUi)((u32)gScreenManager);
    return s;
}

s32 NetErrorMenu_dtor(s32 p0) {
    ((s32 (*)(...))ScreenManager_DisableUi)(*(u32 *)((u8 *)&gScreenManager));
    return (s32)p0;
}

#pragma thumb reset

struct Snd_02008e88 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void Enable(s32);
};

#pragma thumb on

void NetErrorMenu_Open(NetErrorMenu *o)
{
    s32 v;

    if (NetManager_GetWfsShare((u8 *)(*(void * *)data_027e018c))) {
        v = 4;
    } else {
        NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c));
        v = 10;
    }
    o->frontEndEntry = v;
    switch (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c))) {
    case 0:
    default:
        v = 0;
        break;
    case 1:
    case 2:
        v = 1;
        break;
    case 3:
        v = 2;
        break;
    }
    o->frontEndOption = v;
    o->isFatal = NetStatus_GetErrorType() == 7 ? 1 : 0;
    AudioManager_Pause((UnkStruct_0205ee58_AudioManager_Pause *)gAudioManager);
    ((Snd_02008e88 * (*)(void))STAudio_GetManager)()->Enable(1);
    STAudio_Play((const char *)0x46987907, 0, 0);
    o->isExiting = 0;
    o->isOpen = 1;
    o->connection = NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c));
    Hud_DisableElement(gRace->hud, 0);
    Race_SetTimer((s32)gRace, 0, 0);
    Hud_UpdateElements(gRace->hud);
    gScreenFade->suppress = 1;
    Hud_HideScreen(gRace->hud, 0);
    NetErrorMenu_ShowPopup(o);
    Rumble_Stop();
    o->inputDelay = 6;
    if (o->isFatal == 0) {
        o->inputDelay = 0x78;
    }
    if (o->connection != 3) {
        NetStatus_SetIgnoreDisconnects(1);
        NetManager_Stop((u8 *)(*(void * *)data_027e018c));
        o->isDisconnectSent = 1;
    }
}

#pragma thumb reset

struct Disp_02008f88 {
    virtual void v00();
    virtual void v01();
    virtual void Update(s32, s32);
    u8 pad4[0x10 - 4];
    u8 f10;
    u8 f11;
    u8 f12;
};

#pragma thumb on

static inline s32 ChkA(Pad *p)
{
    s32 r;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu))) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), 0);
        r = 0;
    } else {
        return 0;
    }
    if (p->a == 1) {
        r = 1;
    }
    return r;
}

static inline s32 ChkB(Pad *p)
{
    s32 r;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu))) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), 0);
        r = 0;
    } else {
        return 0;
    }
    if (p->start == 1) {
        r = 1;
    }
    return r;
}

static inline void Fade_02008f88(NetErrorMenu *o)
{
    (*(u8 * *)&gRaceResults)[0x34e] = 1;
    RaceResults_StoreRace((*(u8 * *)&gRaceResults), 1);
    o->isExiting = 1;
    ScreenFade_FadeTo((u8 *)(*(Disp_02008f88 * *)&gScreenFade), 0x7fff, 0x1f, 0x1800);
    (*(Disp_02008f88 * *)&gScreenFade)->f12 = 1;
    if ((*(void * *)data_027e018c) != 0) {
        NetStatus_SetIgnoreDisconnects(1);
        if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3 && o->isDisconnectSent == 0) {
            ((void (*)(void *))WfcLink_RequestLeaveMatch)(((u8 * (*)(void *))NetManager_GetWfcLink)((*(void * *)data_027e018c)));
        } else {
            NetManager_Stop((u8 *)(*(void * *)data_027e018c));
            o->isDisconnectSent = 1;
        }
    }
}

void NetErrorMenu_Update(NetErrorMenu *o)
{
    if (o->inputDelay > 0) {
        o->inputDelay--;
        if (o->isFatal == 0 && o->inputDelay == 0) {
            ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0x84aba7e8, 1);
            ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0xa1572318, 1);
        }
    }
    if (o->state == 1 && ((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), 0x4835d131)) {
        o->state = 2;
    } else if (o->state == 5 && ((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), 0x4835d131) && (*(Disp_02008f88 * *)&gScreenFade)->f11 == 0) {
        o->state = 0;
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x9cfb0031, 0x8e57a80f);
        ((void (*)(void *, u32, void *))UiSceneManager_SetTextSource)(((u8 *)&gUiSceneManager), 0x522b6cb5, 0);
    }
    if (o->isOpen == 0) {
        return;
    }
    {
    bool any = ((bool (*)(void *))Pad_IsBJustPressed)(gPad);
    s32 a = ChkA(gPad);
    s32 b = ChkB(gPad);
    if (o->inputDelay != 0) {
        any = 0;
        a = 0;
        b = 0;
    }
    if (o->state == 2 && NetStatus_GetErrorType() != 7) {
        if (a || b || any) {
            STAudio_Play((const char *)0x46987907, 0, 0);
            gFrontEndEntryPoint = o->frontEndEntry;
            gFrontEndEntryOption = o->frontEndOption;
            if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3 && NetStatus_IsMatchError() && ((u8 * (*)(void *))NetManager_GetWfcLink)((*(void * *)data_027e018c))[0x31b6]) {
                ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x9cfb0031, 0x209d78dc);
                ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0xed65f608, 0xefd9e60d);
                ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0x84aba7e8, 1);
                ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0xa1572318, 1);
                ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0x4dc048d1, 1);
                ((void (*)(void *, u32, s32))UiSceneManager_HideObject)(((u8 *)&gUiSceneManager), 0x5d6fa064, 1);
                NetStatus_SetIgnoreDisconnects(1);
                NetManager_Stop((u8 *)(*(void * *)data_027e018c));
                o->state = 3;
            } else {
                Fade_02008f88(o);
                ((void (*)(void *, u32, u32, u32, s32, s32))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
                o->state = 5;
            }
        }
    } else if (o->state == 3) {
        if (NetManager_IsStopped((UnkMgr_w11 *)(*(void * *)data_027e018c), 0)) {
            ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x9cfb0031, 0xca9d0120);
            ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0x84aba7e8, 1);
            ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0xa1572318, 1);
            ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x84aba7e8, 0xa0fa5ea4);
            NetStatus_SetIgnoreDisconnects(0);
            o->inputDelay = 10;
            o->state = 4;
        }
    } else if (o->state == 4 && a) {
        Fade_02008f88(o);
        ((void (*)(void *, u32, u32, u32, s32, s32))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        o->state = 5;
    }
    if (o->state == 0 && (o->isDisconnectSent ? NetManager_IsStopped((UnkMgr_w11 *)(*(void * *)data_027e018c), 0) : 1)) {
        Hud_ShowScreen(gRace->hud, 0);
        NetStatus_SetIgnoreDisconnects(0);
        AudioManager_Resume((UnkStruct_0205ef24_AudioManager_Resume *)(*(void * *)&gAudioManager));
        o->isOpen = 0;
        MainLoop_SetNextState(2);
    }
    }
    (*(Disp_02008f88 * *)&gScreenFade)->Update(1, 0);
}

void NetErrorMenu_ShowPopup(NetErrorMenu *o)
{
    const char *s;

    ((void (*)(void *, u32, s32))UiSceneManager_ShowObject)(((u8 *)&gUiSceneManager), 0x4835d131, 1);
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x4835d131, 0x87ea5032, 0xd5af5591, 0, 1);
    ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x9cfb0031, NetStatus_GetErrorTextKey());
    ((void (*)(void *, u32, void *))UiSceneManager_SetTextSource)(((u8 *)&gUiSceneManager), 0xed65f608, ((u8 *)&o->titleSource));
    if (NetStatus_GetErrorCode() > 0) {
        s = (const char *)UiSceneManager_GetString(((u8 *)&gUiSceneManager), 0x81b5abbd, 0x50ca2ca7);
        OS_SNPrintf(o->title, 0x20, data_021034a8, s, NetStatus_GetErrorCode());
    } else {
        OS_SNPrintf(o->title, 0x20, data_021034b0, UiSceneManager_GetString(((u8 *)&gUiSceneManager), 0x81b5abbd, 0xefd9e60d));
    }
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x4dc048d1, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x5d6fa064, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x84aba7e8, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0xa1572318, 1);
    if (NetStatus_GetErrorType() != 7) {
        ((void (*)(void *, u32, u32))UiSceneManager_SetText)(((u8 *)&gUiSceneManager), 0x84aba7e8, 0xa0fa5ea4);
    }
    o->state = 1;
}

#pragma thumb reset

