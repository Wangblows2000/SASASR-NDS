#include <nitro/types.h>
#include "game/Mission/MissionTutorialMode.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Memory/Heap.h"
#include "engine/Model/Model.h"
#include "engine/Movie/Movie.h"
#include "game/Entities/Entity.h"
#include "game/Entities/EntityManager.h"
#include "game/Entities/Trap.h"
#include "game/HUD/Hud.h"
#include "game/Items/Pickup.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScreenManager.h"
#include "game/Menu/ScriptManager.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct G_02036a70 G_02036a70;
typedef struct Owner_02036a70 Owner_02036a70;
typedef struct UnkStruct_0200f778_EntityManager_FindNextByType UnkStruct_0200f778_EntityManager_FindNextByType;
typedef struct UnkStruct_0200f778_Obj UnkStruct_0200f778_Obj;

struct Owner_02036a70 {
    u8 pad0[0x120];
    u8 f120;
};

struct G_02036a70 {
    u8 pad0[0x11d];
    u8 f11d;
};

#pragma thumb on

s32 MissionTutorialMode_ctor(u8 *p0) {
    ((s32 (*)())MissionMode_ctor)();
    *(u32 *)p0 = (u32)MissionTutorialMode_vtable;
    *(u32 *)((u8 *)p0 + 0x214) = 0;
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xbcf) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb10) = 0x1869f;
    return (s32)p0;
}

s32 MissionTutorialMode_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionTutorialMode_vtable;
    *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb98) = 0;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x214);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4), 0);
    }
    return (s32)p0;
}

s32 _ZdlPv();

s32 TutorialHud_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)TutorialHud_vtable;
    if (*(u32 *)((u8 *)p0 + 0x10) != 0) {
        UiSceneManager_UnloadScene(((u8 *)&gUiSceneManager), 0xcf9c784e);
        UiPackageManager_Unload(gUiPackageManager, (UnkRes_02065740 **)((u8 *)p0 + 0x10));
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

s32 MissionTutorialMode_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionTutorialMode_vtable;
    *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb98) = 0;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x214);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4), 0);
    }
    _ZdlPv(p0);
    return (s32)p0;
}

void MissionTutorialMode_Init(void) {
    ((s32 (*)())MissionMode_Init)();
    Hud_AddMissionElements((void *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x4c), 0x10);
}

#pragma thumb reset

void *_Znwm(u32);

#pragma thumb on
static inline NameHash getHash(void) {
    if (!(sPickupTypeHashGuard & 1)) {
        sPickupTypeHash.hash = NameHash_FromString(&sPickupTypeHash, data_021047c8);
        sPickupTypeHashGuard |= 1;
    }
    return sPickupTypeHash;
}

void MissionTutorialMode_Start(UnkStruct_02036788 *o) {
    Entity *u;
    TutorialHud *t;
    u = ((Entity * (*)(void *, u32))EntityManager_FindFirstByType)(data_027e0060, getHash().hash);
    while (u != NULL) {
        u->model->unk_4 = 0;
        u = (Entity *)EntityManager_FindNextByType((UnkStruct_0200f778_EntityManager_FindNextByType *)data_027e0060, (UnkStruct_0200f778_Obj *)u);
    }
    Heap_Push(1);
    t = _Znwm(sizeof(TutorialHud));
    if (t != NULL) {
        t->base.visible = 1;
        t->base.trackSection = -1;
        t->base.listIndex = -1;
        t->base.lightMode = 0;
        t->base.layer = 1;
        t->base.vtable = TutorialHud_vtable;
        t->uiPackage = NULL;
    }
    o->f214 = t;
    t->uiPackage = UiPackageManager_Load(gUiPackageManager, data_021078dc, (const char *)ScreenManager_GetLanguageSuffix((*(void * *)&gScreenManager)));
    UiPackageManager_FinishLoad(gUiPackageManager, t->uiPackage);
    if (!UiSceneManager_LoadScene((UnkMgr_02064a0c *)((u8 *)&gUiSceneManager), 0xcf9c784e, 1, 1)) {
        OS_Terminate();
    }
    RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)t, 3);
    Heap_Pop();
    o->f8->f[0] = 0;
    o->f8->f[1] = 0;
    o->f8->f[2] = 0;
    o->f8->f[3] = 0;
    o->f8->f[4] = 0;
    o->f8->f[6] = 0;
    o->f8->f[5] = 0;
    o->f220 = 0;
    o->f218 = 0;
    o->f21c = 0;
    o->f228 = 0;
    o->f229 = 0;
    o->f224 = 0;
}

s32 TutorialStep_AlwaysDone(void) {
    return 1;
}

s32 TutorialStep_NeverDone(void) {
    return 0;
}

BOOL TutorialStep_IsDriving(u8 *p)
{
    if (*(s32 *)(p + 0x8c4) > kTutorialDriveSpeed)
        return TRUE;
    return FALSE;
}

s32 TutorialStep_IsDrifting(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x85a);
}

BOOL TutorialStep_HasDriftBoost1(u8 *p)
{
    if (*(s32 *)(p + 0x85c) > *(s32 *)(p + 0x720))
        return TRUE;
    return FALSE;
}

BOOL TutorialStep_HasDriftBoost2(u8 *p)
{
    if (*(s32 *)(p + 0x85c) > *(s32 *)(p + 0x724))
        return TRUE;
    return FALSE;
}
#pragma thumb reset

#define ABS_(x) ((x) < 0 ? -(x) : (x))
#define MAX_(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on

static inline fx32 Dist_(const fx32 *a, const fx32 *b) {
    fx32 dx = ABS_(a[0] - b[0]);
    fx32 dy = ABS_(a[1] - b[1]);
    fx32 dz = ABS_(a[2] - b[2]);
    return MAX_(dx, MAX_(dy, dz));
}

BOOL TutorialStep_HasPickup(UnkStruct_02036920 *o) {
    Entity *r;
    r = ((Entity * (*)(void *, u32))EntityManager_FindFirstByType)(data_027e0060, getHash().hash);
    if (r != NULL) {
        while (r != NULL) {
            fx32 d = Dist_(&o->x, &r->position.x);
            if (r->model->unk_4 == 0 && d > 0x64000) {
                r->model->unk_4 = 1;
            }
            r = (Entity *)EntityManager_FindNextByType((UnkStruct_0200f778_EntityManager_FindNextByType *)data_027e0060, (UnkStruct_0200f778_Obj *)r);
        }
    }
    if (o->f938 != 0) return TRUE;
    return FALSE;
}

static inline NameHash getHash_020369c8(void) {
    if (!(sPickupTypeHashGuard & 1)) {
        sPickupTypeHash.hash = NameHash_FromString(&sPickupTypeHash, data_021047c8);
        sPickupTypeHashGuard |= 1;
    }
    return sPickupTypeHash;
}

BOOL TutorialStep_HasUsedPickup(UnkStruct_020369c8 *o) {
    Entity *r;
    r = ((Entity * (*)(void *, u32))EntityManager_FindFirstByType)(data_027e0060, getHash_020369c8().hash);
    if (r != NULL) {
        while (r != NULL) {
            if (r->model->unk_4 == 0) {
                r->model->unk_4 = 1;
            }
            r = (Entity *)EntityManager_FindNextByType((UnkStruct_0200f778_EntityManager_FindNextByType *)data_027e0060, (UnkStruct_0200f778_Obj *)r);
        }
    }
    if (o->f938 == 0) return TRUE;
    return FALSE;
}

void TutorialStep_EnableDrift(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xc6c) = 1;
}

void TutorialStep_EnableDriftBoost1(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xc6e) = 1;
}

void TutorialStep_EnableDriftBoost2And3(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xc6f) = 1;
    *(u8 *)((u8 *)p0 + 0xc70) = 1;
}

void TutorialStep_EnableItemUse(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xc6d) = 1;
}

#pragma thumb reset

static inline TutorialStep *Find_02036a70(u32 key)
{
    TutorialStep *e = kTutorialSteps;
    int i;
    for (i = 0; i < 9; i++, e++) {
        if (e->id == key) {
            return e;
        }
    }
    return NULL;
}

static inline BOOL CanPlay_02036a70(Owner_02036a70 *p)
{
    if (p->f120 == 0) {
        return FALSE;
    }
    if (gScreenFade->isFading != 0) {
        return FALSE;
    }
    if (gScreenFade->level != 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL Done_02036a70(void)
{
    s32 *p = (s32 *)gPad;
    BOOL ret;
    if (((s32 (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu) == 0) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
        ret = FALSE;
    } else {
        return FALSE;
    }
    if (*p == 1) {
        ret = TRUE;
    }
    return ret;
}

static inline void Start_02036a70(MissionTutorialMode *o, void *snd)
{
    if (!UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x985267b3, 0x87ea5032, 0xd5af5591, 0, 1)) {
        OS_Terminate();
    }
    UiSceneManager_HideObject((s32)snd, 0x63525427, 1);
    UiSceneManager_HideObject((s32)snd, 0xaeb4c614, 1);
    o->popupOpen = 1;
    o->popupFrames = 0;
    Race_SetMessagePause(gRace, 1);
}

#pragma thumb on

void MissionTutorialMode_Update(MissionTutorialMode *o)
{
    void *snd = ((u8 *)&gUiSceneManager);
    TutorialStep *e;

    if (o->popupOpen) {
        o->popupFrames++;
        if (o->popupFrames >= 60) {
            if (o->popupFrames == 60) {
                UiSceneManager_ShowObject((s32)snd, 0x63525427, 1);
                UiSceneManager_ShowObject((s32)snd, 0xaeb4c614, 1);
            }
            if (Done_02036a70()) {
                Race_SetMessagePause(gRace, 0);
                if (!UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x985267b3, 0xcf96ea4e, 0x06d2f3e6, 0, 1)) {
                    OS_Terminate();
                }
                o->popupOpen = 0;
                return;
            }
        }
        return;
    } else {
        e = Find_02036a70(o->step);
        if (e != NULL) {
            if (o->stepDone == 0) {
                o->stepFrames++;
                if (o->stepFrames >= e->framesBeforeCheck) {
                    o->stepDone = e->isDone(o->base.localRacer);
                    if (*(volatile u8 *)&o->stepDone != 0) {
                        o->stepFrames = 0;
                    }
                }
                if (o->stepDone == 0) {
                    o->reminderFrames++;
                    if (o->reminderFrames >= 600 && CanPlay_02036a70((Owner_02036a70 *)o->base.localRacer)
                        && (o->step != 8 || o->reminderFrames >= 0x708)
                        && e->textKeys[(*(G_02036a70 * *)&gGameData)->f11d] != 0) {
                        Start_02036a70(o, snd);
                        o->reminderFrames = 0;
                        return;
                    }
                }
            } else if (e->waitForEnd == 0 || o->stepFrames > 0 || !e->isDone(o->base.localRacer)) {
                o->stepFrames++;
                if (o->stepFrames >= e->framesAfterDone && CanPlay_02036a70((Owner_02036a70 *)o->base.localRacer)) {
                    o->step = e->next;
                    e = Find_02036a70(o->step);
                    if (e != NULL) {
                        if (e->onStart) {
                            e->onStart(o->base.localRacer);
                        }
                        if (e->textKeys[(*(G_02036a70 * *)&gGameData)->f11d] != 0 || e->secondTextKey != 0) {
                            u32 b = e->secondTextKey;
                            u32 a = e->textKeys[*(volatile u8 *)&(*(G_02036a70 * *)&gGameData)->f11d];
                            if (a) {
                                UiSceneManager_ShowObject((s32)snd, 0xde9ca6c4, 1);
                                UiSceneManager_SetText((s32)snd, 0xde9ca6c4, a);
                            } else {
                                UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0xde9ca6c4, 1);
                            }
                            if (b) {
                                UiSceneManager_ShowObject((s32)snd, 0xbc08e2bc, 1);
                                UiSceneManager_SetText((s32)snd, 0xbc08e2bc, b);
                            } else {
                                UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0xbc08e2bc, 1);
                            }
                            Start_02036a70(o, snd);
                        }
                        o->stepDone = 0;
                        o->stepFrames = 0;
                        o->reminderFrames = 0;
                    }
                }
            }
        }
    }
}

s32 MissionTutorialMode_IsComplete(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x220) == 8) {
        return 1;
    }
    return 0;
}

void TutorialHud_Draw(void) {
}

s32 TutorialHud_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)TutorialHud_vtable;
    if (*(u32 *)((u8 *)p0 + 0x10) != 0) {
        UiSceneManager_UnloadScene(((u8 *)&gUiSceneManager), 0xcf9c784e);
        UiPackageManager_Unload(gUiPackageManager, (UnkRes_02065740 **)((u8 *)p0 + 0x10));
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    return (s32)p0;
}

#pragma thumb reset

