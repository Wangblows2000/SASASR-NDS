// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Disp_0200dcf4 {
    virtual void v0();
    virtual void v1();
    virtual void v2(int, int);
    u8 pad4[0xe];
    u8 f12;
};

struct Fade_0200dcf4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(int);
    u8 pad4[0xc];
    s32 f10;
    s32 f14;
    u8 pad18[0xc];
    s32 f24;
};

struct Item_0200dcf4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(int);
};

struct Snd_0200dcf4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25(int);
};

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x4c];
    Item_0200dcf4 *tab[1][8];
} Sub_0200dcf4;

typedef struct {
    u8 pad0[0x10];
    Sub_0200dcf4 *f10;
    u8 pad14[0x7e];
    u8 f92;
    u8 pad93[9];
    s32 f9c;
    u32 fa0;
    s32 fa4;
    u8 pada8[8];
    Fade_0200dcf4 *fb0;
} UnkStruct_0200dcf4;

extern "C" {
extern void *data_027e018c;
extern u8 *gRace;
extern u8 *gGameData;
extern u8 gUiSceneManager[];
extern s32 *gPad;
extern void *gDebugMenu;
extern Disp_0200dcf4 *gScreenFade;
extern void *gRaceResults;
extern s32 gFrontEndEntryPoint;
extern s32 gFrontEndEntryOption;
s32 UiSceneManager_IsAnimFinished(void *, u32);
void ResultsPanel_SortRacers(UnkStruct_0200dcf4 *, s32);
void Hud_HideScreen(void *);
s32 NetManager_GetLinkType(void *);
void Hud_ShowContinuePrompt(void *);
void Hud_HideContinuePrompt(void *);
s32 DebugMenu_IsOpen(void *);
void DebugMenu_IsPadEnabled(void *, s32);
void *NetManager_GetSession(void *);
void NetSession_ChangeState(void *, s32);
s32 NetSession_AreAllInState(void *, s32);
void NetManager_Stop(void *);
void Sprite_SetCell(Fade_0200dcf4 *, s32);
void ScreenFade_FadeTo(Disp_0200dcf4 *, s32, s32, s32);
s32 NetManager_IsStopped(void *, s32);
void NetStatus_SetIgnoreDisconnects(s32);
void UiSceneManager_PlayAnim(void *, u32, u32, u32, s32, s32);
void LapTimesPanel_Hide(Sub_0200dcf4 *);
void RaceResults_StoreRace(void *, s32);
void Hud_ShowScreen(void *, s32);
Snd_0200dcf4 *STAudio_GetManager(void);
void MainLoop_SetNextState(s32);
void PM_ForceToPowerOff(void);

static inline void SetPos(Fade_0200dcf4 *f, s32 x, s32 y) {
    f->f10 = x;
    f->f14 = y;
}

static inline BOOL IsMode2(void) {
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

static inline BOOL CheckDone(void) {
    s32 *p = gPad;
    if (DebugMenu_IsOpen(gDebugMenu) == 0) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (*p == 1) return TRUE;
    return FALSE;
}

void ResultsPanel_Update(UnkStruct_0200dcf4 *o, s32 flag) {
    BOOL ok;
    s32 v;
    Sub_0200dcf4 *p;
    int i;

    if (o->f9c == 1) {
        if (UiSceneManager_IsAnimFinished(gUiSceneManager, 0x91081d04)) {
            ResultsPanel_SortRacers(o, *(s32 *)(gRace + 0x774));
            o->f92 = 1;
            Hud_HideScreen(*(void **)(gRace + 0x4c));
            o->f9c = 2;
            o->fa0 = 0;
        }
    } else if (o->f9c == 2) {
        if (flag == 0) {
            gRace[0x78d] = 0;
            if (NetManager_GetLinkType(data_027e018c) == 0) {
                Hud_ShowContinuePrompt(*(void **)(gRace + 0x4c));
            }
            o->f9c = 3;
        }
    } else if (o->f9c == 3) {
        o->fa0++;
        ok = FALSE;
        if (NetManager_GetLinkType(data_027e018c)) {
            ok = TRUE;
        } else if (CheckDone()) {
            ok = TRUE;
        }
        NetSession_ChangeState(NetManager_GetSession(data_027e018c), 0xcf);
        if (NetSession_AreAllInState(NetManager_GetSession(data_027e018c), 0xcf) == 0) {
            ok = FALSE;
        } else {
            if (gGameData[0xbd0] != 0) {
                NetManager_Stop(data_027e018c);
            }
            if (IsMode2()) {
                ok = FALSE;
                Sprite_SetCell(o->fb0, 0);
                o->fb0->v6(0);
                SetPos(o->fb0, 0x80000, 0x120000);
                o->fb0->f24 = 0;
                o->fb0->v2();
                o->f9c = 5;
            }
        }
        if (ok) {
            if (NetManager_GetLinkType(data_027e018c) == 0) {
                Hud_HideContinuePrompt(*(void **)(gRace + 0x4c));
            }
            o->fa4 = 0;
            o->fa0 = 0;
            ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, 0x119a);
            gScreenFade->f12 = 1;
            o->f9c = 4;
        }
    } else if (o->f9c == 4) {
        BOOL ready = TRUE;
        gScreenFade->v2(1, 0);
        o->fa0++;
        if (gGameData[0xbd0] != 0) {
            ready = NetManager_IsStopped(data_027e018c, 0);
        }
        if (o->fa0 >= 60 && ready) {
            NetStatus_SetIgnoreDisconnects(0);
            UiSceneManager_PlayAnim(gUiSceneManager, 0x91081d04, 0x48ad07d4, 0x797fa9cc, 0, 1);
            o->f92 = 0;
            if (o->f10 != NULL) {
                LapTimesPanel_Hide(o->f10);
            }
            RaceResults_StoreRace(gRaceResults, 0);
            Hud_ShowScreen(*(void **)(gRace + 0x4c), 1);
            STAudio_GetManager()->v25(2);
            if (o->fa4 == 1) {
                MainLoop_SetNextState(3);
            } else {
                MainLoop_SetNextState(2);
                v = *(s32 *)(gRace + 0x778);
                if (v == 15) {
                    gFrontEndEntryPoint = 8;
                } else if ((u32)v <= 1) {
                    gFrontEndEntryPoint = 5;
                } else if (NetManager_GetLinkType(data_027e018c)) {
                    gFrontEndEntryPoint = 3;
                } else {
                    gFrontEndEntryPoint = 1;
                }
                switch (NetManager_GetLinkType(data_027e018c)) {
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
            o->f9c = 0;
        }
    } else if (o->f9c == 5) {
        if (CheckDone()) {
            PM_ForceToPowerOff();
        }
    }
    p = o->f10;
    if (p != NULL && o->f9c >= 2) {
        for (i = 0; i < 8; i++) {
            p->tab[p->f24][i]->v8(0x1000);
        }
    }
}
}

#pragma thumb reset
