// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Disp_02008f88 {
    virtual void v00();
    virtual void v01();
    virtual void Update(s32, s32);
    u8 pad4[0x10 - 4];
    u8 f10;
    u8 f11;
    u8 f12;
};

struct Obj_02008f88 {
    s32 f0;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 pad7;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 pad11[0x3c - 0x11];
    s32 f3c;
    s32 f40;
};

struct Pad_02008f88 {
    s32 f0;
    u8 pad4[0xc];
    s32 f10;
};

struct UnkH_02008f88 {
    u8 pad0[0x4c];
    void *f4c;
};

extern "C" {

extern u8 gUiSceneManager[];
extern void *data_027e018c;
extern Disp_02008f88 *gScreenFade;
extern Pad_02008f88 *gPad;
extern void *gDebugMenu;
extern s32 gFrontEndEntryPoint;
extern s32 gFrontEndEntryOption;
extern u8 *gRaceResults;
extern UnkH_02008f88 *gRace;
extern void *gAudioManager;

void UiSceneManager_ShowObject(void *, u32, s32);
BOOL UiSceneManager_IsAnimFinished(void *, u32);
void UiSceneManager_SetText(void *, u32, u32);
void UiSceneManager_SetTextSource(void *, u32, void *);
void UiSceneManager_HideObject(void *, u32, s32);
void UiSceneManager_PlayAnim(void *, u32, u32, u32, s32, s32);
bool Pad_IsBJustPressed(void *); /* one-byte result: its spill store stays above the next loads, BOOL/s32 sinks below them */
BOOL DebugMenu_IsOpen(void *);
void DebugMenu_IsPadEnabled(void *, s32);
s32 NetStatus_GetErrorType(void);
s32 NetStatus_IsMatchError(void);
void STAudio_Play(u32, s32, s32);
s32 NetManager_GetLinkType(void *);
u8 *NetManager_GetWfcLink(void *);
void NetStatus_SetIgnoreDisconnects(s32);
void NetManager_Stop(void *);
void RaceResults_StoreRace(void *, s32);
void ScreenFade_FadeTo(void *, s32, s32, s32);
void WfcLink_RequestLeaveMatch(void *);
s32 NetManager_IsStopped(void *, s32);
void Hud_ShowScreen(void *, s32);
void AudioManager_Resume(void *);
void MainLoop_SetNextState(s32);
void NetErrorMenu_Update(Obj_02008f88 *o);

}

#pragma thumb on

static inline s32 ChkA(Pad_02008f88 *p)
{
    s32 r;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
        r = 0;
    } else {
        return 0;
    }
    if (p->f0 == 1) {
        r = 1;
    }
    return r;
}

static inline s32 ChkB(Pad_02008f88 *p)
{
    s32 r;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
        r = 0;
    } else {
        return 0;
    }
    if (p->f10 == 1) {
        r = 1;
    }
    return r;
}

static inline void Fade_02008f88(Obj_02008f88 *o)
{
    gRaceResults[0x34e] = 1;
    RaceResults_StoreRace(gRaceResults, 1);
    o->f4 = 1;
    ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, 0x1800);
    gScreenFade->f12 = 1;
    if (data_027e018c != 0) {
        NetStatus_SetIgnoreDisconnects(1);
        if (NetManager_GetLinkType(data_027e018c) == 3 && o->f10 == 0) {
            WfcLink_RequestLeaveMatch(NetManager_GetWfcLink(data_027e018c));
        } else {
            NetManager_Stop(data_027e018c);
            o->f10 = 1;
        }
    }
}

void NetErrorMenu_Update(Obj_02008f88 *o)
{
    if (o->f8 > 0) {
        o->f8--;
        if (o->f6 == 0 && o->f8 == 0) {
            UiSceneManager_ShowObject(gUiSceneManager, 0x84aba7e8, 1);
            UiSceneManager_ShowObject(gUiSceneManager, 0xa1572318, 1);
        }
    }
    if (o->f0 == 1 && UiSceneManager_IsAnimFinished(gUiSceneManager, 0x4835d131)) {
        o->f0 = 2;
    } else if (o->f0 == 5 && UiSceneManager_IsAnimFinished(gUiSceneManager, 0x4835d131) && gScreenFade->f11 == 0) {
        o->f0 = 0;
        UiSceneManager_SetText(gUiSceneManager, 0x9cfb0031, 0x8e57a80f);
        UiSceneManager_SetTextSource(gUiSceneManager, 0x522b6cb5, 0);
    }
    if (o->f5 == 0) {
        return;
    }
    {
    bool any = Pad_IsBJustPressed(gPad);
    s32 a = ChkA(gPad);
    s32 b = ChkB(gPad);
    if (o->f8 != 0) {
        any = 0;
        a = 0;
        b = 0;
    }
    if (o->f0 == 2 && NetStatus_GetErrorType() != 7) {
        if (a || b || any) {
            STAudio_Play(0x46987907, 0, 0);
            gFrontEndEntryPoint = o->f3c;
            gFrontEndEntryOption = o->f40;
            if (NetManager_GetLinkType(data_027e018c) == 3 && NetStatus_IsMatchError() && NetManager_GetWfcLink(data_027e018c)[0x31b6]) {
                UiSceneManager_SetText(gUiSceneManager, 0x9cfb0031, 0x209d78dc);
                UiSceneManager_SetText(gUiSceneManager, 0xed65f608, 0xefd9e60d);
                UiSceneManager_HideObject(gUiSceneManager, 0x84aba7e8, 1);
                UiSceneManager_HideObject(gUiSceneManager, 0xa1572318, 1);
                UiSceneManager_HideObject(gUiSceneManager, 0x4dc048d1, 1);
                UiSceneManager_HideObject(gUiSceneManager, 0x5d6fa064, 1);
                NetStatus_SetIgnoreDisconnects(1);
                NetManager_Stop(data_027e018c);
                o->f0 = 3;
            } else {
                Fade_02008f88(o);
                UiSceneManager_PlayAnim(gUiSceneManager, 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
                o->f0 = 5;
            }
        }
    } else if (o->f0 == 3) {
        if (NetManager_IsStopped(data_027e018c, 0)) {
            UiSceneManager_SetText(gUiSceneManager, 0x9cfb0031, 0xca9d0120);
            UiSceneManager_ShowObject(gUiSceneManager, 0x84aba7e8, 1);
            UiSceneManager_ShowObject(gUiSceneManager, 0xa1572318, 1);
            UiSceneManager_SetText(gUiSceneManager, 0x84aba7e8, 0xa0fa5ea4);
            NetStatus_SetIgnoreDisconnects(0);
            o->f8 = 10;
            o->f0 = 4;
        }
    } else if (o->f0 == 4 && a) {
        Fade_02008f88(o);
        UiSceneManager_PlayAnim(gUiSceneManager, 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        o->f0 = 5;
    }
    if (o->f0 == 0 && (o->f10 ? NetManager_IsStopped(data_027e018c, 0) : 1)) {
        Hud_ShowScreen(gRace->f4c, 0);
        NetStatus_SetIgnoreDisconnects(0);
        AudioManager_Resume(gAudioManager);
        o->f5 = 0;
        MainLoop_SetNextState(2);
    }
    }
    gScreenFade->Update(1, 0);
}

#pragma thumb reset
