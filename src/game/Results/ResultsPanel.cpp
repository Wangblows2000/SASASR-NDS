// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#ifdef PLATFORM_DC
#include "local_session.h"
#endif
#include "game/Results/ResultsPanel.h"
#include "engine/Audio/STAudio.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Memory/Heap.h"
#include "engine/Movie/Movie.h"
#include "engine/Sprite/AnimatedSprite.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/Audio/AudioManager.h"
#include "game/Entities/EntityManager.h"
#include "game/HUD/Hud.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/NetErrorMenu.h"
#include "game/Menu/ScreenManager.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/NetErrorScreen.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/NetStatus.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Results/RaceResults.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/spi/pm.h"

typedef struct G_0200d8b8 G_0200d8b8;
typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkG64_0200da38 UnkG64_0200da38;
typedef struct UnkG_0200d458 UnkG_0200d458;
typedef struct UnkMgr_w11 UnkMgr_w11;
typedef struct UnkObj_0203f118 UnkObj_0203f118;
typedef struct UnkObj_0203f1b8 UnkObj_0203f1b8;
typedef struct UnkSub_0200da38 UnkSub_0200da38;
typedef struct UnkTbl_0200e054 UnkTbl_0200e054;

struct UnkG_0200d458 {
    u8 pad0[0xb10];
    u32 fb10;
};

struct UnkSub_0200da38 {
    u8 pad0[0x3c];
    s32 f3c;
    u8 pad40[0x120 - 0x40];
    s32 f120[5];
};

struct UnkG64_0200da38 {
    u8 pad0[0xacc];
    UnkSub_0200da38 sub;
};

struct UnkTbl_0200e054 { u32 p[6]; };

struct G_0200d8b8 {
    u8 pad[0xb08];
    s32 fb08;
};

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

#pragma thumb on

void ShellSort(char *base, u32 n, u32 size, s32 (*cmp)(const void *, const void *)) {
    u32 total;
    u32 h;
    u32 step;
    u32 i;
    u32 j;
    char *a;
    char *b;
    u32 k;
    char t;

    total = size * n;
    h = 0;
    h += 1;
    while (h < n) {
        h = h * 3 + 1;
    }
    while ((h /= 3) != 0) {
        step = size * h;
        for (i = step; i < total; i += size) {
            j = i - step;
            for (;;) {
                a = base + j;
                b = a + step;
                if (cmp(a, b) <= 0) {
                    break;
                }
                k = size;
                do {
                    t = *a;
                    *a++ = *b;
                    *b++ = t;
                } while (--k != 0);
                if (j < step) {
                    break;
                }
                j -= step;
            }
        }
    }
}

s32 LapTimesPanel_ctor(UnkStruct_0200d418 *p) {
    s32 i;
    s32 j;
    p->f28 = 0;
    for (i = 0; i < 5; i++) {
        p->f40[i] = 0;
        p->f2c[i] = 0;
        for (j = 0; j < 8; j++) {
            p->f74[i][j] = 0;
        }
    }
    for (j = 0; j < 8; j++) {
        p->f54[j] = 0;
    }
    p->f0 = 0;
    return (s32)p;
}

#pragma thumb reset

struct UnkObj_0200d458 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void Show(s32 a);
    u8 pad4[0x10 - 4];
    s32 f10;
    s32 f14;
    u8 pad18[0x24 - 0x18];
    s32 f24;
};

struct UnkStruct_0200d458_LapTimesPanel_Load {
    u8 f0;
    u8 pad1[3];
    u32 f4;
    s32 f8;
    u8 padc[0x20 - 0xc];
    s32 f20;
    s32 f24;
    UnkObj_0200d458 *f28;
    UnkObj_0200d458 *f2c[5];
    UnkObj_0200d458 *f40[5];
    UnkObj_0200d458 *f54[8];
    UnkObj_0200d458 *f74[1][8];
};

#pragma thumb on

static inline void SetPos_0200d458(UnkObj_0200d458 *o, fx32 x, fx32 y)
{
    o->f10 = x;
    o->f14 = y;
}

static inline void MakeRow_0200d458(UnkObj_0200d458 **row, s32 n, s32 m, fx32 y)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        UnkStruct_Handle4 h;
        h.v = NameHash_FromString(&h, (const s8 *)data_02103c38);
        row[i] = ((UnkObj_0200d458 * (*)(const char *, UnkStruct_Handle4, s32))AnimatedSprite_Load)(data_02103c38, h, n);
        Sprite_SetCell((u8 *)row[i], m);
        row[i]->Show(m);
        SetPos_0200d458(row[i], 0x9e000, y);
        row[i]->f24 = m;
    }
}

#ifdef PLATFORM_DC
/* The frame of the race times for the lines of the table: gfx2d_layout.c repeats it for each one. */
static UnkObj_0200d458 *sFrame;
#endif

void LapTimesPanel_Load(UnkStruct_0200d458_LapTimesPanel_Load *self)
{
    char name[64];
    UnkStruct_Handle4 h;
    fx32 y;
    s32 i;
    s32 k;
    u32 j;
    UnkObj_0200d458 *o;

    self->f4 = (*(UnkG_0200d458 * *)&gGameData)->fb10;
    GetLocalizedSpriteName((s32)data_02103c18, (s32)name);
    y = 0xd4000;
    h.v = NameHash_FromString(&h, (const s8 *)name);
    o = ((UnkObj_0200d458 * (*)(const char *, UnkStruct_Handle4, u8))Sprite_Load)(name, h, 2);
    self->f28 = o;
    SetPos_0200d458(o, 0x11000, y);
    Sprite_SetCell((u8 *)self->f28, 0);
    self->f28->Show(0);
    self->f28->f24 = 0;
    for (i = 0; i < 8; i++) {
        UnkStruct_Handle4 h2;
        h2.v = NameHash_FromString(&h2, (const s8 *)data_02103c38);
        self->f54[i] = ((UnkObj_0200d458 * (*)(const char *, UnkStruct_Handle4, s32))AnimatedSprite_Load)(data_02103c38, h2, 2);
        Sprite_SetCell((u8 *)self->f54[i], 0);
        self->f54[i]->Show(0);
        SetPos_0200d458(self->f54[i], 0x9e000, y);
        self->f54[i]->f24 = 0;
    }
    for (k = 2, j = 0; j < self->f4; k++, j++) {
        {
            UnkStruct_Handle4 h3;
            h3.v = NameHash_FromString(&h3, (const s8 *)name);
            self->f2c[j] = ((UnkObj_0200d458 * (*)(const char *, UnkStruct_Handle4, u8))Sprite_Load)(name, h3, 2);
            SetPos_0200d458(self->f2c[j], 0x12000, y + 0x12000);
            Sprite_SetCell((u8 *)self->f2c[j], 1);
            self->f2c[j]->Show(1);
            self->f2c[j]->f24 = 0;
        }
        y += 0x1c000;
        {
            UnkStruct_Handle4 h4;
            h4.v = NameHash_FromString(&h4, (const s8 *)name);
            o = ((UnkObj_0200d458 * (*)(const char *, UnkStruct_Handle4, u8))Sprite_Load)(name, h4, 2);
            self->f40[j] = o;
            SetPos_0200d458(o, 0x11000, y);
            Sprite_SetCell((u8 *)self->f40[j], k);
            self->f40[j]->Show(k);
            self->f40[j]->f24 = 0;
        }
        MakeRow_0200d458(self->f74[j], 2, 0, y);
    }
    self->f20 = self->f8;
    self->f24 = 0;
    self->f0 = 0;
#ifdef PLATFORM_DC
    {
        UnkStruct_Handle4 h5;
        h5.v = NameHash_FromString(&h5, (const s8 *)data_02103374);
        sFrame = ((UnkObj_0200d458 * (*)(const char *, UnkStruct_Handle4, u8))Sprite_Load)(data_02103374, h5, 2);
        SetPos_0200d458(sFrame, 0x2000, 0xc5000);
        Sprite_SetCell((u8 *)sFrame, 0);
        sFrame->Show(0);
        sFrame->f24 = 0;
    }
#endif
}

void LapTimesPanel_dtor(LapTimesPanel *p) {
    s32 i;
    s32 j;
    s32 k;
    if (p->isVisible) {
        LapTimesPanel_Hide((UnkStruct_0200d754 *)p);
    }
    if (p->totalLabel != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)p->totalLabel);
    }
#ifdef PLATFORM_DC
    if (sFrame != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)sFrame);
        sFrame = NULL;
    }
#endif
    for (j = 0; j < 8; j++) {
        if (p->totalDigits[j] != NULL) {
            AnimatedSprite_Unload((UnkObj_0203f1b8 *)p->totalDigits[j]);
        }
    }
    for (i = 0; i < 5; i++) {
        if (p->lapRows[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)p->lapRows[i]);
        }
        if (p->lapLabels[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)p->lapLabels[i]);
        }
        for (k = 0; k < 8; k++) {
            if (p->lapDigits[i][k] != NULL) {
                AnimatedSprite_Unload((UnkObj_0203f1b8 *)p->lapDigits[i][k]);
            }
        }
    }
}

#pragma thumb reset

struct Model_0200d674 {
    virtual void v0(); virtual void v1();
    virtual void Show(); virtual void v3(); virtual void v4();
    virtual void SetFrame(s32, s32);
    virtual void SetMode(s32);
    u8 pad4[0x30 - 4];
    s32 f30;
};

struct Obj_0200d674_LapTimesPanel_Show {
    u8 f0;
    u32 n;
    u32 vals[6];
    u32 f20;
    s32 f24;
    Model_0200d674 *f28;
    Model_0200d674 *a[5];
    Model_0200d674 *b[5];
    Model_0200d674 *c[8];
    Model_0200d674 *d[5][8];
};

#pragma thumb on

void LapTimesPanel_Show(Obj_0200d674_LapTimesPanel_Show *o)
{
    s32 i;
    s32 j;
    s32 k;
    Model_0200d674 *m;
    s32 fr;

    o->f20 = o->vals[0];
    o->f24 = 0;
    for (i = 0; (u32)i < o->n; i++) {
        if (o->f20 > o->vals[i]) {
            o->f20 = o->vals[i];
            o->f24 = i;
        }
    }
    o->f28->Show();
#ifdef PLATFORM_DC
    ((Model_0200d674 *)sFrame)->Show();
#endif
    for (i = 0; i < 8; i++) {
        o->c[i]->Show();
        o->c[i]->SetMode(0);
        o->c[i]->SetFrame(o->c[i]->f30, 0);
        o->c[i]->SetMode(0);
    }
    for (j = 0; (u32)j < o->n; j++) {
        o->a[j]->Show();
        o->b[j]->Show();
        for (k = 0; k < 8; k++) {
            o->d[j][k]->Show();
            o->d[j][k]->SetMode(0);
            m = o->d[j][k];
            fr = m->f30;
            if (j == o->f24) {
                m->SetFrame(fr, 0x1000);
            } else {
                m->SetFrame(fr, 0);
                o->d[j][k]->SetMode(0);
            }
        }
    }
    o->f0 = 1;
}

void LapTimesPanel_Hide(UnkStruct_0200d754 *p) {
    u32 i;
    s32 j;
    s32 k;
    p->f28->vt[3](p->f28);
#ifdef PLATFORM_DC
    ((UnkObj_0200d754 *)sFrame)->vt[3]((UnkObj_0200d754 *)sFrame);
#endif
    for (j = 0; j < 8; j++) {
        p->f54[j]->vt[3](p->f54[j]);
    }
    for (i = 0; i < p->count; i++) {
        p->f2c[i]->vt[3](p->f2c[i]);
        p->f40[i]->vt[3](p->f40[i]);
        for (k = 0; k < 8; k++) {
            p->f74[i][k]->vt[3](p->f74[i][k]);
        }
    }
    p->active = 0;
}

void LapTimesPanel_Draw(LapTimesPanel *p) {
    u32 i;
    s32 j;
    s32 k;
    if (p->isVisible) {
        Sprite_Draw((Obj_0203d2ec *)p->totalLabel);
        for (j = 0; j < 8; j++) {
            Sprite_Draw((Obj_0203d2ec *)p->totalDigits[j]);
        }
        for (i = 0; i < p->lapCount; i++) {
            Sprite_Draw((Obj_0203d2ec *)p->lapRows[i]);
            Sprite_Draw((Obj_0203d2ec *)p->lapLabels[i]);
            for (k = 0; k < 8; k++) {
                Sprite_Draw((Obj_0203d2ec *)p->lapDigits[i][k]);
            }
        }
#ifdef PLATFORM_DC
        Sprite_Draw((Obj_0203d2ec *)sFrame);        /* last: behind the others */
#endif
    }
}

struct UnkStruct_0200d814_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(u32 a);
};

extern "C" void LapTimesPanel_SetTimeDigits(void *self, u32 t, UnkStruct_0200d814_Obj **digits) {
    char buf[0xc];
    s32 vals[8];
    s32 i;

    if (t == (u32)-1) {
        t = 0;
    }
    if (t > 0x57030) {
        t = 0x57030;
    }
    OS_SPrintf(buf, data_02103c60, t / 3600, (t % 3600) / 60, ((t % 60) * 100) / 6);
    for (i = 7; i >= 0; i--) {
        if (buf[i] == ':') {
            vals[i] = 11;
        } else {
            vals[i] = buf[i] - '0';
        }
    }
    for (i = 0; i < 8; i++) {
        Sprite_SetCell((u8 *)digits[i], vals[i]);
        digits[i]->f6(0);
    }
}

#pragma thumb reset

extern "C" {

}

static inline BOOL IsMode2_0200d8b8(void)
{
    return (BOOL)(*(u16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE);
}

#pragma thumb on

Obj_0200d8b8 *ResultsPanel_ctor(Obj_0200d8b8 *o)
{
    NameHash h;
    OSOwnerInfo info;
    s32 i;
    s32 mode;
    void *p;
    const char *name;

    o->f4 = 1;
    o->f8 = -1;
    o->fc = -1;
    o->fe = 0;
    o->ff = 1;
    o->vt = ResultsPanel_vtable;
    o->f98 = 0;
    Heap_Push(1);
    for (i = 0; i < 6; i++) {
        o->ptrs[i] = &o->ents[i];
        o->ents[i].racer = (Racer *)gRacers[i];
        o->ents[i].isFinished = 0;
        o->ents[i].character = 0;
        o->ents[i].raceTime = 0;
    }
    Heap_Pop();
    ((void (*)(void *))ScreenManager_EnableUi)(gScreenManager);
    o->f9c = 0;
    o->f10 = 0;
    mode = (*(G_0200d8b8 * *)&gGameData)->fb08;
    if (mode == 0 || mode == 1 || mode == 12) {
        p = _Znwm(0x114);
        if (p != 0) {
            p = ((void * (*)(void *))LapTimesPanel_ctor)(p);
        }
        o->f10 = p;
        LapTimesPanel_Load((UnkStruct_0200d458_LapTimesPanel_Load *)p);
    } else {
        o->f10 = 0;
    }
    if (IsMode2_0200d8b8()) {
        OS_GetOwnerInfo(&info);
        name = kGameOverSpriteNames[info.language];
        h.hash = NameHash_FromString(&h, (const s8 *)data_02103c70);
        o->fb0 = Sprite_Load(name, h, 2);
    }
    return o;
}

ResultsPanel *ResultsPanel_dtor(ResultsPanel *p) {
    void *o;
    p->unk_0 = ResultsPanel_vtable;
    o = p->lapTimes;
    if (o != NULL) {
        LapTimesPanel_dtor((LapTimesPanel *)o);
        _ZdlPv(o);
    }
    ((void (*)(void *))ScreenManager_DisableUi)(gScreenManager);
    p->unk_0 = Drawable_vtable;
    RenderList_Remove((RenderList *)*(void **)((u8 *)&gRenderList), (Drawable *)p);

    return p;
}

ResultsPanel *ResultsPanel_deletingDtor(ResultsPanel *p) {
    void *o;
    p->unk_0 = ResultsPanel_vtable;
    o = p->lapTimes;
    if (o != NULL) {
        LapTimesPanel_dtor((LapTimesPanel *)o);
        _ZdlPv(o);
    }
    ((void (*)(void *))ScreenManager_DisableUi)(gScreenManager);
    p->unk_0 = Drawable_vtable;
    RenderList_Remove((RenderList *)*(void **)((u8 *)&gRenderList), (Drawable *)p);
    _ZdlPv(p);
    return p;
}

#pragma thumb reset

struct UnkSnd_0200da38 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void Play(u16 id);
    virtual void v25();
    virtual void SetVol(s32 v);
};

#pragma thumb on

static inline void SetPos_0200da38(AnimatedSprite *e, fx32 x, fx32 y)
{
    e->base.x = x;
    e->base.y = y;
}

static inline BOOL IsDL_0200da38(void)
{
    return *(u16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void ResultsPanel_Open(ResultsPanel *self, u32 mode)
{
    BOOL dl;
    s32 rank;
    u32 v;
    s32 n;
    s32 i;
    s32 t;
    u32 j;
    LapTimesPanel *h;

    dl = TRUE;
    self->unk_a8 = 1;
    self->unk_ac = 0;
    NetStatus_SetIgnoreDisconnects(1);
    if (*(u16 *)DSSHARED(0x02fffc40) != 2) {
        dl = FALSE;
    }
    if (dl) {
        NetErrorScreen_SetEnabled(0);
    }
    Hud_HideScreen(gRace->hud, 0);
    i = 0;
    t = (*(UnkG64_0200da38 * *)&gGameData)->sub.f3c;
//V1
    if (t == 0xd || t == 0xe || (u32)t == 0xc) {
//EV1
        rank = mode;
        if (!IsDL_0200da38()) {
            s32 r;
            AudioManager_CancelRevengeMusic((UnkStruct_0205f070 *)(*(void * *)&gAudioManager));
#ifdef PLATFORM_DC
            /* Two people hear one console: the music and the voice are those of a win if either has won. */
            if ((r = (s32)LocalSession_GetWinner()) != 0) {
                ((UnkSnd_0200da38 * (*)(void))STAudio_GetManager)()->Play(0x1c);
                ((UnkSnd_0200da38 * (*)(void))STAudio_GetManager)()->SetVol(0x46);
                Racer_PlayResultVoice((Racer *)r, 1);
            } else {
#endif
            ((UnkSnd_0200da38 * (*)(void))STAudio_GetManager)()->Play(mode == 1 ? 0x1c : 0x1d);
            ((UnkSnd_0200da38 * (*)(void))STAudio_GetManager)()->SetVol(0x46);
            if ((r = (s32)Race_GetLocalRacer(gRace)) != 0) {
                Racer_PlayResultVoice((Racer *)r, mode == 1 ? 1 : 0);
            }
#ifdef PLATFORM_DC
            }
#endif
        }
    } else {
        v = gRacers[ResultList_GetNetPlayer((u8 *)RaceResults_GetCurrent((s32)(*(void * *)&gRaceResults)), i)]->raceTime;
        n = gRace->racerCount;
        rank = n;
        for (; i < n; i++) {
            if (gRacers[i]->raceTime >= v) {
                rank--;
            } else if (gRacers[i]->isFinished == 0) {
                rank--;
            }
        }
        rank++;
        if (!IsDL_0200da38()) {
            s32 r;
            AudioManager_CancelRevengeMusic((UnkStruct_0205f070 *)(*(void * *)&gAudioManager));
            mode &= ~3;
            ((UnkSnd_0200da38 * (*)(void))STAudio_GetManager)()->Play(mode ? 0x1d : 0x1c);
            ((UnkSnd_0200da38 * (*)(void))STAudio_GetManager)()->SetVol(0x46);
            if ((r = (s32)Race_GetLocalRacer(gRace)) != 0) {
                Racer_PlayResultVoice((Racer *)r, mode == 0 ? 1 : 0);
            }
        }
    }
    if (rank > 6) {
        rank = 6;
    } else if (rank < 1) {
        rank = 1;
    }
    if (gRace->modeId == 1) {
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x8d273a4a, 1);
    } else {
        ((void (*)(void *, u32, u32, s32))UiSceneManager_SwapTexture)(((u8 *)&gUiSceneManager), 0x8d273a4a, kResultsPlaceTextures[(u32)(rank - 1)], 1);
        ((void (*)(void *, u32, u32))UiSceneManager_SetTexture)(((u8 *)&gUiSceneManager), 0x8d273a4a, kResultsPlaceTextures[(u32)(rank - 1)]);
    }
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x91081d04, 0x60b1fef3, 0x797fa9cc, 0, 1);
    self->state = 1;
    h = self->lapTimes;
    if (h != 0) {
        h->totalTime = 0;
        for (j = 0; j < h->lapCount; j++) {
            UnkSub_0200da38 *sub = &(*(UnkG64_0200da38 * *)&gGameData)->sub;
            s32 v = j >= 5 ? 0 : sub->f120[j];
            fx32 x;
            s32 k;
            h->lapTimes[j] = v;
            h->totalTime += v;
            LapTimesPanel_SetTimeDigits(h, h->lapTimes[j], (UnkStruct_0200d814_Obj **)h->lapDigits[j]);
            x = h->lapDigits[j][0]->base.x;
            for (k = 0; k < 8; k++) {
                SetPos_0200da38(h->lapDigits[j][k], x, h->lapDigits[j][k]->base.y);
                x += kResultsGlyphWidths[h->lapDigits[j][k]->base.cellIndex] << 12;
            }
        }
        LapTimesPanel_SetTimeDigits(h, h->totalTime, (UnkStruct_0200d814_Obj **)h->totalDigits);
        {
            fx32 x = h->totalDigits[0]->base.x;
            for (i = 0; i < 8; i++) {
                SetPos_0200da38(h->totalDigits[i], x, h->totalDigits[i]->base.y);
                x += kResultsGlyphWidths[h->totalDigits[i]->base.cellIndex] << 12;
            }
        }
        LapTimesPanel_Show((Obj_0200d674_LapTimesPanel_Show *)self->lapTimes);
    }
    RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)self, 3);
}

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
} Sub_0200dcf4_ResultsPanel_Update;

struct UnkStruct_0200dcf4_ResultsPanel_Update {
    u8 pad0[0x10];
    Sub_0200dcf4_ResultsPanel_Update *f10;
    u8 pad14[0x7e];
    u8 f92;
    u8 pad93[9];
    s32 f9c;
    u32 fa0;
    s32 fa4;
    u8 pada8[8];
    Fade_0200dcf4 *fb0;
};

extern "C" {

static inline void SetPos(Fade_0200dcf4 *f, s32 x, s32 y) {
    f->f10 = x;
    f->f14 = y;
}

static inline BOOL IsMode2(void) {
    return (BOOL)(*(u16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE);
}

static inline BOOL CheckDone(void) {
    s32 *p = (*(s32 * *)&gPad);
    if (((s32 (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu)) == 0) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), 0);
    } else {
        return FALSE;
    }
    if (*p == 1) return TRUE;
    return FALSE;
}

void ResultsPanel_Update(UnkStruct_0200dcf4_ResultsPanel_Update *o, s32 flag) {
    BOOL ok;
    s32 v;
    Sub_0200dcf4_ResultsPanel_Update *p;
    int i;

    if (o->f9c == 1) {
        if (((s32 (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), 0x91081d04)) {
            ((void (*)(UnkStruct_0200dcf4_ResultsPanel_Update *, s32))ResultsPanel_SortRacers)(o, *(s32 *)((*(u8 * *)&gRace) + 0x774));
            o->f92 = 1;
            ((void (*)(void *, s32))Hud_HideScreen)(*(void **)((*(u8 * *)&gRace) + 0x4c), 1);
            o->f9c = 2;
            o->fa0 = 0;
        }
    } else if (o->f9c == 2) {
        if (flag == 0) {
            (*(u8 * *)&gRace)[0x78d] = 0;
            if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 0) {
                ((void (*)(void *))Hud_ShowContinuePrompt)(*(void **)((*(u8 * *)&gRace) + 0x4c));
            }
            o->f9c = 3;
        }
    } else if (o->f9c == 3) {
        o->fa0++;
        ok = FALSE;
        if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c))) {
            ok = TRUE;
        } else if (CheckDone()) {
            ok = TRUE;
        }
        ((void (*)(void *, s32))NetSession_ChangeState)((void *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xcf);
        if (NetSession_AreAllInState((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xcf) == 0) {
            ok = FALSE;
        } else {
            if ((*(u8 * *)&gGameData)[0xbd0] != 0) {
                NetManager_Stop((u8 *)(*(void * *)data_027e018c));
            }
            if (IsMode2()) {
                ok = FALSE;
                ((void (*)(Fade_0200dcf4 *, s32))Sprite_SetCell)(o->fb0, 0);
                o->fb0->v6(0);
                SetPos(o->fb0, 0x80000, 0x120000);
                o->fb0->f24 = 0;
                o->fb0->v2();
                o->f9c = 5;
            }
        }
        if (ok) {
            if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 0) {
                ((void (*)(void *))Hud_HideContinuePrompt)(*(void **)((*(u8 * *)&gRace) + 0x4c));
            }
            o->fa4 = 0;
            o->fa0 = 0;
            ((void (*)(Disp_0200dcf4 *, s32, s32, s32))ScreenFade_FadeTo)((*(Disp_0200dcf4 * *)&gScreenFade), 0x7fff, 0x1f, 0x119a);
            (*(Disp_0200dcf4 * *)&gScreenFade)->f12 = 1;
            o->f9c = 4;
        }
    } else if (o->f9c == 4) {
        BOOL ready = TRUE;
        (*(Disp_0200dcf4 * *)&gScreenFade)->v2(1, 0);
        o->fa0++;
        if ((*(u8 * *)&gGameData)[0xbd0] != 0) {
            ready = NetManager_IsStopped((UnkMgr_w11 *)(*(void * *)data_027e018c), 0);
        }
        if (o->fa0 >= 60 && ready) {
            NetStatus_SetIgnoreDisconnects(0);
            ((void (*)(void *, u32, u32, u32, s32, s32))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), 0x91081d04, 0x48ad07d4, 0x797fa9cc, 0, 1);
            o->f92 = 0;
            if (o->f10 != NULL) {
                LapTimesPanel_Hide((UnkStruct_0200d754 *)o->f10);
            }
            ((void (*)(void *, s32))RaceResults_StoreRace)((*(void * *)&gRaceResults), 0);
            Hud_ShowScreen((Hud *)*(void **)((*(u8 * *)&gRace) + 0x4c), 1);
            ((Snd_0200dcf4 * (*)(void))STAudio_GetManager)()->v25(2);
            if (o->fa4 == 1) {
                MainLoop_SetNextState(3);
            } else {
                MainLoop_SetNextState(2);
                v = *(s32 *)((*(u8 * *)&gRace) + 0x778);
                if (v == 15) {
                    gFrontEndEntryPoint = 8;
                } else if ((u32)v <= 1) {
                    gFrontEndEntryPoint = 5;
                } else if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c))) {
                    gFrontEndEntryPoint = 3;
                } else {
                    gFrontEndEntryPoint = 1;
                }
                switch (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c))) {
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

void ResultsPanel_SortRacers(ResultsPanel *p, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        p->entries[i].racer = (Racer *)(*(UnkTbl_0200e054 *)gRacers).p[i];
        p->entries[i].isFinished = *(u8 *)((*(UnkTbl_0200e054 *)gRacers).p[i] + 0xacc);
        p->entries[i].raceTime = *(u32 *)((*(UnkTbl_0200e054 *)gRacers).p[i] + 0xaa8);
        p->entries[i].character = *(u32 *)((*(UnkTbl_0200e054 *)gRacers).p[i] + 0x83c);
    }
    ((void (*)(void *, s32, s32, void *))ShellSort)(p->sorted, n, 4, (void *)ResultsPanel_CompareRaceTime);
    for (i = 0; i < 6; i++) {
        if (p->sorted[i]->isFinished) {
            p->finishedFlags[i] = 1;
        } else {
            p->finishedFlags[i] = 0;
        }
    }
}

s32 ResultsPanel_CompareRaceTime(u8 *p0, u8 *p1) {
    return (*(u32 *)((u8 *)*(u32 *)p0 + 0x8) - *(u32 *)((u8 *)*(u32 *)p1 + 0x8));
}

void ResultsPanel_Draw(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x9c) == 5) {
        Sprite_Draw((Obj_0203d2ec *)*(u32 *)((u8 *)p0 + 0xb0));
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)p0 + 0x9c);
        if (t1 >= 2) {
            ((s32 (*)(...))LapTimesPanel_Draw)(t0, t1);
        }
    }
}

#pragma thumb reset

