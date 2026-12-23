// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Entities/Gate.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelData.h"
#include "engine/Resource/AssetCache.h"
#include "game/Entities/Entity.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/Racer/PlayerController.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkTab_021041d0 UnkTab_021041d0;

struct UnkTab_021041d0 {
    u32 f0;
    u32 f4;
    u32 neg10;
    u32 neg5;
    u32 p15;
    u32 p10;
    u32 p5;
    u32 p2;
    u32 catC;
    u32 a2;
    u32 a1;
    u32 a0;
    u32 b2;
    u32 b0;
    u32 b1;
    u32 catB;
    u32 catA;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 Gate_Init(u8 *p0) {
    ((s32 (*)(...))Entity_Init)();
    *(u32 *)((u8 *)p0 + 0x64) = 0;
    *(u32 *)((u8 *)p0 + 0x60) = 0;
    return 1;
}

s32 Gate_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)Gate_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    Entity_dtorBase(p0);
    return (s32)p0;
}

s32 Gate_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Gate_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    Entity_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

void Gate_SetBoolProperty(Gate *o, UnkHash_02017154 h, u8 v)
{
    if (h.v == (*(GateTuning *)&sGateTuning).clampToGround.hash) {
        o->clampToGround = v;
    }
}

void Gate_SetEnumProperty(Gate *o, UnkHash_0201716c cat, UnkHash_0201716c val) {
    if (cat.v == (*(UnkTab_021041d0 *)&sGateTuning).catA) {
        if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).a0) {
            o->colour = 0;
        } else if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).a1) {
            o->colour = 1;
        } else if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).a2) {
            o->colour = 2;
        }
    } else if (cat.v == (*(UnkTab_021041d0 *)&sGateTuning).catB) {
        if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).b0) {
            o->size = 0;
        } else if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).b2) {
            o->size = 2;
        } else if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).b1) {
            o->size = 1;
        }
    } else if (cat.v == (*(UnkTab_021041d0 *)&sGateTuning).catC) {
        if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).p2) {
            o->timeBonus = 2;
        } else if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).p5) {
            o->timeBonus = 5;
        } else if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).p10) {
            o->timeBonus = 10;
        } else if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).p15) {
            o->timeBonus = 15;
        } else if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).neg5) {
            o->timeBonus = -5;
        } else if (val.v == (*(UnkTab_021041d0 *)&sGateTuning).neg10) {
            o->timeBonus = -10;
        }
    }
}

#pragma thumb reset

struct UnkVec_0201723c {
    fx32 x, y, z;
    UnkVec_0201723c() {}
    UnkVec_0201723c(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
};

struct UnkObj_0201723c_Gate_PostInit {
    u8 pad0[0x34];
    UnkVec_0201723c f34;
    Model *f40;
    u8 pad44[0x5c - 0x44];
    s32 f5c;
    s32 f60;
    s32 f64;
};

struct UnkMgr_0201723c {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c(UnkObj_0201723c_Gate_PostInit *o);
};

struct UnkG_0201723c_Gate_PostInit {
    u8 pad0[0x60];
    UnkMgr_0201723c *f60;
    u8 pad64[0x778 - 0x64];
    s32 f778;
};

#pragma thumb on

static inline NameHash MkHash_0201723c(const char *str)
{
    NameHash t;
    t.hash = NameHash_FromString(&t, (const s8 *)str);
    return t;
}

static inline void Set_0201723c(s32 *o, fx32 x, fx32 y, fx32 z)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline NameHash NoneH_0201723c(void)
{
    NameHash t;
    t.hash = -1;
    return t;
}

static inline NameHash NoneH2_0201723c(void)
{
    return NoneH_0201723c();
}

extern "C" BOOL Gate_PostInit(UnkObj_0201723c_Gate_PostInit *o)
{
    void *arr[3];
    switch (o->f64) {
    case 0:
    default:
        switch (o->f60) {
        case 0:
            if ((*(UnkG_0201723c_Gate_PostInit * *)&gRace)->f778 == 9) {
                const char *name;

                /* name is set inside the call: the -1 hash (last argument) is evaluated before it */
                arr[0] = ((void * (*)(NameHash, const char *, void *, NameHash, u8, u8))ModelData_Load)(MkHash_0201723c(name = data_02104264), data_0210426c, 0, NoneH_0201723c(), 0, 0);
                if (name) {
                    arr[1] = ((void * (*)(NameHash, const char *, void *, NameHash, u8, u8))ModelData_Load)(MkHash_0201723c(name), data_02104278, 0, NoneH2_0201723c(), 0, 0);
                    arr[2] = ((void * (*)(NameHash, const char *, void *, NameHash, u8, u8))ModelData_Load)(MkHash_0201723c(name), data_02104284, 0, NoneH2_0201723c(), 0, 0);
                    o->f40 = ((Model * (*)(void **, s32))Model_CreateWithLods)(arr, 3);
                    o->f40->currentLod = 0;
                    o->f40->drawRange = 0x266;
                    o->f40->autoLod = 0;
                    if (arr[0] != 0) {
                        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)arr[0]);
                    }
                    if (arr[1] != 0) {
                        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)arr[1]);
                    }
                    if (arr[2] != 0) {
                        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)arr[2]);
                    }
                    Entity_BindModelTransform((u8 *)o);
                }
            } else {
                Entity_LoadModel((UnkStruct_0200efb4 *)o, MkHash_0201723c(data_02104264), (s32)data_0210426c, 1);
            }
            break;
        case 2:
            Entity_LoadModel((UnkStruct_0200efb4 *)o, MkHash_0201723c(data_02104264), (s32)data_02104284, 1);
            break;
        case 1:
            Entity_LoadModel((UnkStruct_0200efb4 *)o, MkHash_0201723c(data_02104264), (s32)data_02104278, 1);
            break;
        }
        break;
    case -10:
        Entity_LoadModel((UnkStruct_0200efb4 *)o, MkHash_0201723c(data_02104264), (s32)data_0210428c, 1);
        break;
    case -5:
        Entity_LoadModel((UnkStruct_0200efb4 *)o, MkHash_0201723c(data_02104264), (s32)data_0210429c, 1);
        break;
    case 2:
        Entity_LoadModel((UnkStruct_0200efb4 *)o, MkHash_0201723c(data_02104264), (s32)data_021042ac, 1);
        break;
    case 5:
        Entity_LoadModel((UnkStruct_0200efb4 *)o, MkHash_0201723c(data_02104264), (s32)data_021042b4, 1);
        break;
    case 10:
        Entity_LoadModel((UnkStruct_0200efb4 *)o, MkHash_0201723c(data_02104264), (s32)data_021042bc, 1);
        break;
    case 15:
        Entity_LoadModel((UnkStruct_0200efb4 *)o, MkHash_0201723c(data_02104264), (s32)data_021042c4, 1);
        break;
    }
    o->f40->unk_e = 0;
    RenderList_Add((s32)gRenderList, (u8 *)o->f40, 1);
    Gate_PlaceOnTrack((Gate *)o);
    if (o->f5c == 1) {
        UnkVec_0201723c v;
        Set_0201723c((s32 *)&v, 0x800, 0x800, 0x800);
        o->f34 = v;
    } else if (o->f5c == 2) {
        Model *m = o->f40;
        UnkVec_0201723c v;
        Set_0201723c((s32 *)&v, 0x2000, 0x2000, 0x2000);
        o->f34 = v;
        m->boundsUseRotation = 1;
        m->boundsUseScale = 1;
    }
    (*(UnkG_0201723c_Gate_PostInit * *)&gRace)->f60->v5c(o);
    return TRUE;
}

void GameMode_AddGate(void) {
}

#pragma thumb reset

