// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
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
} Obj_02008648;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[8];
    s32 f10;
    u8 pad14[0x18];
    s32 f2c;
    s32 f30;
} Pad_02008648;

typedef struct {
    void **vt;
} VObj_02008648;

typedef struct {
    void **vt;
    u8 pad4[0xd];
    u8 f11;
} Disp_02008648;

typedef struct {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[0x10];
    VObj_02008648 *f60;
} Game_02008648;

extern "C" {
extern u8 gUiSceneManager[];
extern void *gDebugMenu;
extern Pad_02008648 *gPad;
extern void *data_027e018c;
extern u32 kPauseCursorPoses[];
extern Disp_02008648 *gScreenFade;
extern void *gAudioManager;
extern Game_02008648 *gRace;
extern u8 *gGameData;

BOOL UiSceneManager_IsAnimFinished(void *, u32);
void UiSceneManager_ShowObject(void *, u32, s32);
void UiSceneManager_HideObject(void *, u32, s32);
void UiSceneManager_JumpToLabel(void *, u32, u32, s32);
void UiSceneManager_PlayAnim(void *, u32, u32, u32, s32, s32);
void UiSceneManager_SetText(void *, u32, u32);
BOOL DebugMenu_IsOpen(void *);
void DebugMenu_IsPadEnabled(void *, s32);
BOOL Pad_IsBJustPressed(Pad_02008648 *);
BOOL NetManager_IsStopped(void *, s32);
void STAudio_Play(u32, s32, s32);
void PauseMenu_SetFrontEndEntry(Obj_02008648 *);
void PauseMenu_Close(Obj_02008648 *, BOOL);
void NetManager_Stop(void *);
void NetStatus_SetIgnoreDisconnects(s32);
void NetManager_GetWfcLink(void *);
void WfcLink_RequestLeaveMatch(void);
s32 NetManager_GetLinkType(void *);
void Hud_ShowScreen(void *, s32);
void AudioManager_Resume(void *);
VObj_02008648 *STAudio_GetManager(void);
void Rumble_SetPaused(s32);
void MainLoop_SetNextState(s32);
void PauseMenu_Update(Obj_02008648 *o);
}

#pragma thumb on
#pragma opt_propagation off

static inline BOOL IsMode2_02008648(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

/* The bool (not BOOL) result matters: it fixes where the FALSE store of `left` is scheduled. */
static inline bool ChkLeft_02008648(Pad_02008648 *p)
{
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (p->f2c == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline bool ChkRight_02008648(Pad_02008648 *p)
{
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (p->f30 == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline bool ChkA_02008648(Pad_02008648 *p)
{
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (p->f0 == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline bool ChkB_02008648(Pad_02008648 *p)
{
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (p->f10 == 1) {
        return TRUE;
    }
    return FALSE;
}

void PauseMenu_Update(Obj_02008648 *o)
{
    BOOL touch;
    BOOL left;
    Pad_02008648 *pa;
    Pad_02008648 *pb;
    BOOL right;
    BOOL a;
    BOOL b;
    s32 v;
    u32 i;

    if (o->f14 > 0) {
        o->f14--;
    }
    if (o->f0 == 1 && UiSceneManager_IsAnimFinished(gUiSceneManager, o->f1c)) {
        UiSceneManager_ShowObject(gUiSceneManager, 0x32fbc2cf, 1);
        UiSceneManager_JumpToLabel(gUiSceneManager, 0x32fbc2cf, kPauseCursorPoses[o->f18], 1);
        o->f0 = 2;
    } else if (o->f0 == 3 && UiSceneManager_IsAnimFinished(gUiSceneManager, o->f1c)) {
        o->f0 = 0;
    }
    if (o->f4 == 1 && UiSceneManager_IsAnimFinished(gUiSceneManager, 0x4835d131)) {
        o->f4 = 2;
    } else if (o->f4 == 3 && UiSceneManager_IsAnimFinished(gUiSceneManager, 0x4835d131)) {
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
            } else if (NetManager_IsStopped(data_027e018c, 0)) {
                o->fc = 3;
                if (o->f8 == 3) {
                    UiSceneManager_SetText(gUiSceneManager, 0x9cfb0031, 0xca9d0120);
                    UiSceneManager_ShowObject(gUiSceneManager, 0x84aba7e8, 1);
                    UiSceneManager_ShowObject(gUiSceneManager, 0xa1572318, 1);
                    UiSceneManager_SetText(gUiSceneManager, 0x84aba7e8, 0xa0fa5ea4);
                    UiSceneManager_HideObject(gUiSceneManager, 0x4dc048d1, 1);
                    UiSceneManager_HideObject(gUiSceneManager, 0x5d6fa064, 1);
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
            PauseMenu_Close(o, 0);
        }
    } else if (o->f4 == 2) {
        if (a || b) {
            STAudio_Play(0x46987907, 0, 0);
            PauseMenu_SetFrontEndEntry(o);
            o->fc = 1;
            if (o->f24[o->f18] != 3) {
                NetManager_Stop(data_027e018c);
                NetStatus_SetIgnoreDisconnects(1);
                if (o->f8 == 3) {
                    UiSceneManager_SetText(gUiSceneManager, 0x9cfb0031, 0x209d78dc);
                    UiSceneManager_HideObject(gUiSceneManager, 0x84aba7e8, 1);
                    UiSceneManager_HideObject(gUiSceneManager, 0xa1572318, 1);
                    UiSceneManager_HideObject(gUiSceneManager, 0x4dc048d1, 1);
                    UiSceneManager_HideObject(gUiSceneManager, 0x5d6fa064, 1);
                }
            } else {
                NetManager_GetWfcLink(data_027e018c);
                WfcLink_RequestLeaveMatch();
                NetStatus_SetIgnoreDisconnects(1);
            }
        } else if (touch) {
            STAudio_Play(0x9fb7a417, 0, 0);
            UiSceneManager_PlayAnim(gUiSceneManager, 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
            o->f4 = 3;
            if (o->f11 == 0) {
                UiSceneManager_ShowObject(gUiSceneManager, o->f1c, 1);
                if (IsMode2_02008648()) {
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
    } else if (o->f0 == 2 && o->f14 == 0) {
        if (left && o->f18 > 0) {
            STAudio_Play(0xfb699f5a, 0, 0);
            o->f18--;
            UiSceneManager_JumpToLabel(gUiSceneManager, 0x32fbc2cf, kPauseCursorPoses[o->f18], 1);
        } else if (right && o->f18 < o->f20 - 1) {
            STAudio_Play(0xfb699f5a, 0, 0);
            o->f18++;
            UiSceneManager_JumpToLabel(gUiSceneManager, 0x32fbc2cf, kPauseCursorPoses[o->f18], 1);
        } else if (b || touch) {
            STAudio_Play(0x9fb7a417, 0, 0);
            i = 0;
            do {
                if (o->f24[i] == 0) {
                    o->f18 = i;
                    break;
                }
                i++;
            } while (i < 4);
            PauseMenu_Close(o, 0);
        }
        if (a) {
            STAudio_Play(0x46987907, 0, 0);
{
                s32 ofs = o->f18 * 4;
                s32 *p = o->f24;
                p = (s32 *)((u8 *)p + ofs);
                v = *p;
            }
            if (v == 1 || v == 3) {
                if (o->f8 == 3 && v == 1) {
                    UiSceneManager_SetText(gUiSceneManager, 0x9cfb0031, 0x04903a60);
                } else {
                    UiSceneManager_SetText(gUiSceneManager, 0x9cfb0031, 0x8e57a80f);
                }
                UiSceneManager_ShowObject(gUiSceneManager, 0x4835d131, 1);
                UiSceneManager_PlayAnim(gUiSceneManager, 0x4835d131, 0x87ea5032, 0xd5af5591, 0, 1);
                o->f4 = 1;
                UiSceneManager_HideObject(gUiSceneManager, 0x32fbc2cf, 1);
                if ((u32)(o->f20 - 1) <= 1) {
                    UiSceneManager_PlayAnim(gUiSceneManager, o->f1c, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
                } else if (o->f20 == 3) {
                    UiSceneManager_PlayAnim(gUiSceneManager, o->f1c, 0xcf96ea4e, 0x01866cd1, 0, 1);
                }
                o->f0 = 3;
            } else {
                PauseMenu_Close(o, 0);
            }
        }
    }

    if (o->f11 != 0 && o->f0 == 0 && o->f4 == 0) {
        Hud_ShowScreen(gRace->f4c, 0);
        if (UiSceneManager_IsAnimFinished(gUiSceneManager, o->f1c) && gScreenFade->f11 == 0) {
            NetStatus_SetIgnoreDisconnects(0);
            AudioManager_Resume(gAudioManager);
            o->f11 = 0;
            o->f10 = 0;
            switch (o->f24[o->f18]) {
            case 0: {
                VObj_02008648 *s = STAudio_GetManager();
                ((void (*)(VObj_02008648 *, s32))s->vt[28])(s, 0);
                Rumble_SetPaused(0);
                break;
            }
            case 2:
                ((void (*)(VObj_02008648 *))gRace->f60->vt[29])(gRace->f60);
                MainLoop_SetNextState(3);
                break;
            case 1:
            case 3:
                gGameData[0xbd1] = 1;
                ((void (*)(VObj_02008648 *))gRace->f60->vt[29])(gRace->f60);
                MainLoop_SetNextState(2);
                break;
            }
        }
    }
    ((void (*)(Disp_02008648 *, s32, s32))gScreenFade->vt[2])(gScreenFade, 1, 0);
}

#pragma thumb reset
