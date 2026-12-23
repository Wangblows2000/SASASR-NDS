// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/Hud.h"
#include "engine/Audio/STAudio.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Memory/Heap.h"
#include "engine/Sprite/BgScreen.h"
#include "engine/Sprite/BgVram.h"
#include "engine/Sprite/ObjVram.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/HUD/HudTimeLimit.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScreenManager.h"
#include "game/Menu/ScriptManager.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Track/TrackTable.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/std/std_string.h"
#ifdef PLATFORM_DC
#include "local_hud.h"
#endif

typedef struct Ent_02006db4 Ent_02006db4;
typedef struct UnkG_0200741c UnkG_0200741c;
typedef struct UnkStruct_020074fc UnkStruct_020074fc;

struct UnkStruct_020074fc {
    u8 unk0[0x11d];
    u8 unk11D;
};

struct UnkG_0200741c {
    u8 pad[0xb08];
    s32 fb08;
};

struct Ent_02006db4 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
};

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);
extern "C" void *_Znam(u32 size);

#pragma thumb on

void GetLocalizedSpriteName(s32 p0, s32 p1) {
    ((s32 (*)(...))STD_CopyString)(p1, p0, p0);
    s32 t0 = ScreenManager_GetLanguageSuffix((ScreenManager *)*(u32 *)((u8 *)&gScreenManager));
    STD_ConcatenateString(p1, t0);
}

#pragma thumb reset

extern "C" {

}

#pragma thumb on
/* Without this the f1c argument is folded into the printf call and the
 * 1 constants are shared with the constructor part. */
#pragma opt_propagation off

static inline Ent_02006db4 *Cur_02006db4(TrackTable *g)
{
    return (Ent_02006db4 *)&g->infos.entries[g->current];
}

Obj_02006db4 *Hud_ctor(Obj_02006db4 *self)
{
    NameHash h1;
    NameHash h2;
    UiTextSource *l;
    Sub4c_02006db4 *sub;
    void **gp;
    s32 n;

    self->f4 = true;
    self->f8 = -1;
    self->fc = -1;
    self->fe = false;
    self->ff = true;
    self->f10 = false;
    self->f18 = 0;
    self->vtbl = Hud_vtable;
    l = &self->l24;
    l->vtable = (void **)UiTextSource_vtable;
    l->text = (const char *)self->f2c;
    self->f40 = 0;
    self->f44 = 0x10;
    self->f48 = _Znam(self->f44 * 4);
    sub = &self->s4c;
    sub->f40 = 0;
    sub->f41 = 0;
    sub->f34 = 0;
    sub->f38 = 0;
    sub->f3c = 0;
    sub->f44 = 0;
    l = &sub->l48;
    l->vtable = (void **)UiTextSource_vtable;
    l->text = (const char *)sub->f50;
    self->f38 = true;
    self->f39 = true;
    self->s4c.owner = self;
    self->f3a = 0;
    self->f3c = 0;
    /* second (dead) reset: emits no code, but it is needed for the match since the
     * compiler splits long basic blocks by statement count */
    self->f3a = 0;
    self->f3c = 0;

    Heap_Push(1);
    gp = &(*(void * *)&gScreenManager);
    self->f18 = UiPackageManager_Load((const char *)gUiPackageManager, data_02103274, (const char *)ScreenManager_GetLanguageSuffix((ScreenManager *)*gp));
    UiPackageManager_FinishLoad(gUiPackageManager, (UnkRes_020655c8 *)self->f18);
    UiSceneManager_LoadScene((UnkMgr_02064a0c *)((u8 *)&gUiSceneManager), 0x81b5abbd, 1, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x6d1ea16e, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x810ae9dc, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x28e9fb04, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x8755e7cb, 1);
    UiSceneManager_SetTextSource((s32)((u8 *)&gUiSceneManager), 0x67eeada2, (s32)&self->l24);
    Heap_Pop();
    ((void (*)(void *))ScreenManager_EnableUi)(*gp);

    h1.hash = NameHash_FromString(&h1, (const s8 *)data_02103288);
    h2.hash = NameHash_FromString(&h2, (const s8 *)data_02103290);
    char name[8] = {0};
    char path[0x40] = {0};

    switch (Cur_02006db4(gTrackTable)->f18) {
    case 1:
        __memcpy(name, data_0210329c, 7);
        break;
    case 6:
        __memcpy(name, data_021032a4, 5);
        break;
    case 5:
        __memcpy(name, data_021032ac, 7);
        break;
    case 4:
        __memcpy(name, data_021032b4, 3);
        break;
    case 3:
        __memcpy(name, data_021032b8, 5);
        break;
    case 7:
        __memcpy(name, data_021032c0, 4);
        break;
    case 2:
        __memcpy(name, data_021032c4, 4);
        break;
    case 0:
        __memcpy(name, data_021032c8, 4);
        break;
    case 8:
        __memcpy(name, data_021032cc, 5);
        break;
    case 9:
        __memcpy(name, data_021032d4, 5);
        break;
    case 10:
        __memcpy(name, data_021032dc, 6);
        break;
    default:
        __memcpy(name, data_021032c8, 4);
        break;
    }

    n = Cur_02006db4(gTrackTable)->f1c;
    OS_SPrintf(path, data_021032e4, name, n);
    self->f1c = BgScreen_Load(path, h1, 2);
    n = Cur_02006db4(gTrackTable)->f1c;
    OS_SPrintf(path, data_021032f8, name, n);
    self->f20 = BgScreen_Load(path, h2, 2);
    (*(u32 *)&gHudRainbow) = 0;
    (*(u32 *)&gHudWinStars) = 0;
    gHudBoostLines = 0;
    self->f11c = -1;
    return self;
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

void UiTextSource_dtor(void) {
}

Hud *Hud_dtor(Hud *self) {
    s32 i;

    self->base.vtable = Hud_vtable;
    BgScreen_UnloadVram(self->tileBg);
    BgScreen_UnloadVram(self->frameBg);
    BgScreen_Unload(self->tileBg);
    BgScreen_Unload(self->frameBg);
    gHudRainbow = 0;
    gHudWinStars = 0;
    gHudBoostLines = 0;
    for (i = 0; i < self->elementCount; i++) {
        HudElement *o = self->elements[i];
        if (o != NULL) {
            o->vtable->deletingDtor(o);
        }
    }
    self->elementCount = 0;
    UiSceneManager_UnloadScene(((u8 *)&gUiSceneManager), 0x81b5abbd);
    UiPackageManager_Unload(gUiPackageManager, (UnkRes_02065740 **)((u8 *)&self->package));
    _ZdaPv(self->elements);
    self->elements = (HudElement **)NULL;
    self->base.vtable = Drawable_vtable;
    RenderList_Remove(gRenderList, (Drawable *)self);
    return self;
}

struct UnkStruct_0200711c_Child {
    virtual void f0();
    virtual void f1();
};

struct UnkStruct_0200711c_Hud_deletingDtor {
    void *vtbl;
    u8 unk4[0x14];
    u8 unk18[4];
    u32 unk1C;
    u32 unk20;
    u8 unk24[0x1c];
    s32 numChildren;
    u32 unk44;
    UnkStruct_0200711c_Child **children;
};

extern "C" {
}

extern "C" UnkStruct_0200711c_Hud_deletingDtor *Hud_deletingDtor(UnkStruct_0200711c_Hud_deletingDtor *self) {
    s32 i;
    self->vtbl = Hud_vtable;
    BgScreen_UnloadVram((BgScreen *)self->unk1C);
    BgScreen_UnloadVram((BgScreen *)self->unk20);
    BgScreen_Unload((BgScreen *)self->unk1C);
    BgScreen_Unload((BgScreen *)self->unk20);
    gHudRainbow = 0;
    gHudWinStars = 0;
    gHudBoostLines = 0;
    for (i = 0; i < self->numChildren; i++) {
        if (self->children[i] != 0) {
            self->children[i]->f1();
        }
    }
    self->numChildren = 0;
    UiSceneManager_UnloadScene(((u8 *)&gUiSceneManager), 0x81b5abbd);
    UiPackageManager_Unload(gUiPackageManager, (UnkRes_02065740 **)self->unk18);
    _ZdaPv(self->children);
    self->children = 0;
    self->vtbl = Drawable_vtable;
    RenderList_Remove(gRenderList, (Drawable *)self);
    _ZdlPv(self);
    return self;
}

void Hud_Enter(Hud *self) {
    s32 i;

    RenderList_Add((s32)gRenderList, (u8 *)self, 3);
    BgScreen_LoadVram((UnkStruct_0203d52c *)self->tileBg, 1);
    BgScreen_LoadVram((UnkStruct_0203d52c *)self->frameBg, 0);
    for (i = 0; i < self->elementCount; i++) {
        self->elements[i]->vtable->Enter(self->elements[i]);
    }
    self->isEntered = 1;
}

void HudElement_Enter(void) {
}

void Hud_SetRacer(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x14) = p1;
}

void Hud_StartCountdown(Hud *self) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD((Hud_StartCountdown(gRace->hud), gRace->hud->countdownFrame = -1));   /* one sound */
#endif
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x5470613e, 0x3e3460a8, 0x86b47265, 0, 1);
    self->countdownFrame = 0;
}

void Hud_PauseCountdown(void) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_PauseCountdown());
#endif
    ((s32 (*)(...))UiSceneManager_PauseAnim)(((u8 *)&gUiSceneManager), 0x5470613e);
}

void Hud_ResumeCountdown(void) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_ResumeCountdown());
#endif
    ((s32 (*)(...))UiSceneManager_ResumeAnim)(((u8 *)&gUiSceneManager), 0x5470613e);
}

void Hud_SetCountdownVisible(s32 p0, s32 p1) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_SetCountdownVisible((s32)gRace->hud, p1));
#endif
    if ((s32)p1 != 0) {
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x5470613e, 1);
        return;
    }
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x5470613e, 1);
}

BOOL Hud_ShowStatusMessage(void *self, u32 a, u32 b) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_ShowStatusMessage(gRace->hud, a, b));
#endif
    if (((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), 0x635df977)) {
        UiSceneManager_SetText((s32)((u8 *)&gUiSceneManager), 0x1ae50aec, a);
        UiSceneManager_SetText((s32)((u8 *)&gUiSceneManager), 0xeaf3bad1, b);
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x635df977, 0x87ea5032, 0xd5af5591, 0, 1);
        return TRUE;
    }
    return FALSE;
}

BOOL Hud_HideStatusMessage(void *self) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_HideStatusMessage(gRace->hud));
#endif
    if (((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), 0x635df977)) {
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x635df977, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        return TRUE;
    }
    return FALSE;
}

void Hud_SetUiVisible(void *unused, BOOL on)
{
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_SetUiVisible(gRace->hud, on));
#endif
    if (on) {
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x635df977, 1);
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x0b8b652e, 1);
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x91081d04, 1);
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0xbc254e16, 1);
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x9bcb8d2b, 1);
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0xcbcd81d2, 1);
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x89d577e9, 1);
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x635b0e5b, 1);
    } else {
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x635df977, 1);
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x0b8b652e, 1);
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0xc60fe87a, 1);
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x91081d04, 1);
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0xbc254e16, 1);
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x9bcb8d2b, 1);
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0xcbcd81d2, 1);
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x89d577e9, 1);
        UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x635b0e5b, 1);
    }
}

void Hud_ShowLapTime(u8 *o, u32 t, u32 best)
{
    if ((*(UnkG_0200741c * *)&gGameData)->fb08 == 0x10) {
        return;
    }
    OS_SPrintf((char *)(o + 0x2c), data_02103310, t / 3600, (t % 3600) / 60, (t % 60) * 100 / 6);
    if (t == best || best == (u32)-1 || best == 0) {
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x635b0e5b, 0xc294600c, 0x63e919ba, 0, 1);
    } else if (t > best) {
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x635b0e5b, 0x54de029f, 0x6ba3b817, 0, 1);
    } else {
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x635b0e5b, 0xed7d937d, 0x8cd55edd, 0, 1);
    }
}

void Hud_ShowAllStarOverlay(void) {
    if ((*(UnkStruct_020074fc * *)&gGameData)->unk11D == 2) {
        UiSceneManager_PlayLoopingAnim(((u8 *)&gUiSceneManager), 0xcbcd81d2, 0xdf46ac5d, 0xdf46ac5d, 0x7f6230ee, 0, -1, 1);
        UiSceneManager_JumpToLabel((s32)((u8 *)&gUiSceneManager), 0x89d577e9, 0x5e391a57, 1);
    } else {
        UiSceneManager_PlayLoopingAnim(((u8 *)&gUiSceneManager), 0x89d577e9, 0xdf46ac5d, 0xdf46ac5d, 0x7f6230ee, 0, -1, 1);
        UiSceneManager_JumpToLabel((s32)((u8 *)&gUiSceneManager), 0xcbcd81d2, 0x5e391a57, 1);
    }
}

void Hud_HideAllStarOverlay(void) {
    UiSceneManager_JumpToLabel((s32)((u8 *)&gUiSceneManager), 0xcbcd81d2, 0x5e391a57, 1);
    UiSceneManager_JumpToLabel((s32)((u8 *)&gUiSceneManager), 0x89d577e9, 0x5e391a57, 1);
}

void Hud_ShowContinuePrompt(void) {
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x9bcb8d2b, 0x87ea5032, 0xd5af5591, 0, 1);
}

void Hud_HideContinuePrompt(void) {
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x9bcb8d2b, 0xd5af5591, 0xfbc94a42, 0, 1);
}

void Hud_SetWrongWay(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x8c) = p1;
}

void Hud_QueueMessage(s32 p0, s32 p1, s32 p2) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_QueueMessage((s32)gRace->hud, p1, p2));
#endif
    s32 v0 = (s32)p2;
    if ((s32)p2 == 0) {
        v0 = (v0 + 0x1);
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x80);
    if (t1 < 4) {
        s32 t2 = (*(u32 *)((u8 *)p0 + 0x84) + t1);
        s32 v3 = t2;
        if (t2 >= 4) {
            v3 = (v3 - 0x4);
        }
        *(u32 *)((u8 *)((s32)p0 + (0xc * v3)) + 0x50) = p1;
        *(u32 *)((u8 *)((s32)p0 + (0xc * v3)) + 0x54) = -1;
        *(u32 *)((u8 *)((s32)p0 + (0xc * v3)) + 0x58) = v0;
        *(u32 *)((u8 *)p0 + 0x80) = (*(u32 *)((u8 *)p0 + 0x80) + 0x1);
    }
}

void Hud_QueueNameMessage(s32 p0, s32 p1, s32 p2, s32 p3) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_QueueNameMessage((s32)gRace->hud, p1, p2, p3));
#endif
    s32 v0 = (s32)p3;
    if ((s32)p3 == 0) {
        v0 = (v0 + 0x1);
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x80);
    if (t1 < 4) {
        s32 t2 = (*(u32 *)((u8 *)p0 + 0x84) + t1);
        s32 v3 = t2;
        if (t2 >= 4) {
            v3 = (v3 - 0x4);
        }
        *(u32 *)((u8 *)((s32)p0 + (v3 * 0xc)) + 0x50) = p1;
        *(u32 *)((u8 *)((s32)p0 + (v3 * 0xc)) + 0x54) = p2;
        *(u32 *)((u8 *)((s32)p0 + (v3 * 0xc)) + 0x58) = v0;
        *(u32 *)((u8 *)p0 + 0x80) = (*(u32 *)((u8 *)p0 + 0x80) + 0x1);
    }
}

void Hud_ShowGateScored(void) {
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0xcf07cd91, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}

void Hud_ShowUseRedGates(void) {
    void *p = ((u8 *)&gUiSceneManager);
    UiSceneManager_SetText((s32)p, 0xa85c06c6, 0x5ce43b7f);
    UiSceneManager_PlayAnim(p, 0x0a443f70, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}

void Hud_ShowUseYellowGates(void) {
    void *p = ((u8 *)&gUiSceneManager);
    UiSceneManager_SetText((s32)p, 0xa85c06c6, 0x12c14a32);
    UiSceneManager_PlayAnim(p, 0x0a443f70, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}

void Hud_ShowUseGreenGates(void) {
    void *p = ((u8 *)&gUiSceneManager);
    UiSceneManager_SetText((s32)p, 0xa85c06c6, 0x1d824f6e);
    UiSceneManager_PlayAnim(p, 0x0a443f70, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}

void Hud_ShowUseAnyGate(void) {
    void *p = ((u8 *)&gUiSceneManager);
    UiSceneManager_SetText((s32)p, 0xa85c06c6, 0x8495152a);
    UiSceneManager_PlayAnim(p, 0x0a443f70, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}

void Hud_HideGateInstruction(void) {
    UiSceneManager_SetAnimProgress(((u8 *)&gUiSceneManager), 0xa443f70, 0xf5fda6b0, 0xf5fda6b0, 0);
}

#pragma thumb reset

static inline HudElement *at(Hud *s, s32 i) {
    return s->elements[i];
}

#pragma thumb on
void Hud_NotifyMessage(Hud *s, s32 arg) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_NotifyMessage(gRace->hud, arg));
#endif
    s32 i;
    for (i = 0; i < s->elementCount; i++) {
        HudElement *o;
        o = at(s, i);
        if (o != NULL) {
            o->vtable->OnMessage(o, arg);
        }
    }
}

void HudElement_OnMessage(void) {
}

#pragma thumb reset

struct UnkObj_0200780c {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void Update();
    u16 mask;
};

#define REG_DISPCNT (*(vu32 *)DSREG(0x04000000))
#define REG_DB_DISPCNT (*(vu32 *)DSREG(0x04001000))
static inline u32 GetPlane(vu32 *r) { return (*r & 0x1f00) >> 8; }
static inline void SetPlane(vu32 *r, u32 v) { *r = (*r & ~0x1f00) | (v << 8); }

#pragma thumb on
extern "C" void Hud_EnableElements(Hud *s) {
    s32 i;
    for (i = 0; i < s->elementCount; i++) {
        UnkObj_0200780c *o = (UnkObj_0200780c *)s->elements[i];
        o->Update();
        s->enabledMask |= o->mask;
    }
    SetPlane(&REG_DB_DISPCNT, GetPlane(&REG_DB_DISPCNT) | 2);
    SetPlane(&REG_DB_DISPCNT, GetPlane(&REG_DB_DISPCNT) | 1);
    SetPlane(&REG_DISPCNT, GetPlane(&REG_DISPCNT) | 1);
    ObjVram_unk_0203f56c();
    BgVram_unk_0203dd70();
}

void HudElement_unk_02007894(void) {
}

void Hud_HideOverlays(void) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_HideOverlays());
#endif
    UiSceneManager_JumpToLabel((s32)((u8 *)&gUiSceneManager), 0xe583eb7e, 0xa82e96e4, 1);
    UiSceneManager_JumpToLabel((s32)((u8 *)&gUiSceneManager), 0x293b2049, 0x1dfa56a4, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x293b2049, 1);
    UiSceneManager_JumpToLabel((s32)((u8 *)&gUiSceneManager), 0xcbcd81d2, 0x5e391a57, 1);
    UiSceneManager_JumpToLabel((s32)((u8 *)&gUiSceneManager), 0x89d577e9, 0x5e391a57, 1);
}
#pragma thumb reset

struct UnkObj_020078fc {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    u16 mask;
    u8 flag;
};

#pragma thumb on
extern "C" void Hud_ShowScreen(Hud *s, s32 idx) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_ShowScreen(gRace->hud, idx));
#endif
    u16 *cnt = &s->hideCount[idx];
    if (*cnt != 0) {
        (*cnt)--;
    }
    if (*cnt == 0) {
        s32 i;
        for (i = 0; i < s->elementCount; i++) {
            UnkObj_020078fc *o = (UnkObj_020078fc *)s->elements[i];
            if ((s->enabledMask & o->mask) && idx == (o->flag ? 1 : 0)) {
                o->f8();
            }
        }
        ObjVram_unk_0203f56c();
        BgVram_unk_0203dd70();
        s->isScreenVisible[idx] = 1;
    }
}
#pragma thumb reset

struct UnkObj_02007960 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    u16 mask;
    u8 flag;
};

#pragma thumb on
extern "C" void Hud_HideScreen(Hud *s, s32 idx) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_HideScreen(gRace->hud, idx));
#endif
    vu16 *cnt = &s->hideCount[idx];
    (*cnt)++;
    if (*cnt == 1) {
        s32 i;
        for (i = 0; i < s->elementCount; i++) {
            UnkObj_02007960 *o = (UnkObj_02007960 *)s->elements[i];
            if ((s->enabledMask & o->mask) && idx == (o->flag ? 1 : 0)) {
                o->f9();
            }
        }
        s->isScreenVisible[idx] = 0;
    }
}
#pragma thumb reset

struct UnkObj_020079b8 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    u16 mask;
    u8 flag;
};

#pragma thumb on
extern "C" void Hud_DisableElement(Hud *s, s32 bit) {
#ifdef PLATFORM_DC
    LOCAL_SECOND_HUD(Hud_DisableElement(gRace->hud, bit));
#endif
    s32 i;
    for (i = 0; i < s->elementCount; i++) {
        UnkObj_020079b8 *o = (UnkObj_020079b8 *)s->elements[i];
        if ((1 << bit) == o->mask) {
            if (s->isScreenVisible[o->flag ? 1 : 0]) {
                o->f9();
            }
            s->enabledMask &= (u16)~(1 << bit);
            return;
        }
    }
}
#pragma thumb reset

struct Item_02007a08 {
    virtual void v0();
    virtual void v1();
    virtual void Update(s32);
    virtual void Draw();
    u16 f4;
    u8 f6;
};

#pragma thumb on

void Hud_Draw(Hud *o, s32 n)
{
    s32 i;
    s32 j;
    Item_02007a08 *it;

#ifdef PLATFORM_DC
    if (LocalHud_Draw(o, n)) {
        return;
    }
#endif
    for (i = 0; i < n; i++) {
        if (o->countdownFrame > -1) {
            o->countdownFrame++;
            switch (*(volatile s16 *)&o->countdownFrame) {
            case 5:
            case 50:
            case 95:
                STAudio_Play((const char *)0x16a53a57, 0, 0);
                break;
            case 140:
                STAudio_Play((const char *)0x1b9358e2, 0, 0);
                o->countdownFrame = -1;
                break;
            }
        }
        if (o->racer != 0 && gGameData != NULL) {
            for (j = 0; j < o->elementCount; j++) {
                it = (Item_02007a08 *)o->elements[j];
                if (it != NULL) {
                    it->Update((s32)o->racer);
                }
            }
        }
        HudMessageQueue_Update((HudMessageQueue *)((u8 *)&o->messages));
    }
    if (o->isEntered) {
        for (j = 0; j < o->elementCount; j++) {
            it = (Item_02007a08 *)o->elements[j];
            if ((o->enabledMask & it->f4) && o->isScreenVisible[it->f6 ? 1 : 0]) {
                it->Draw();
            }
        }
    }
}

void HudElement_Draw(void) {
}

#pragma thumb reset

