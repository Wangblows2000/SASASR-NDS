// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Entities/Trap.h"
#include "engine/Core/NameHash.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Entities/Entity.h"
#include "game/Items/Projectile.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"

typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;

extern "C" void _ZdlPv(void *p);

#pragma thumb on
BOOL Trap_Init(Trap *o)
{
    Entity_Init((Entity *)o);
    if ((*(u8 * *)&gGameData)[0xbca] == 0) {
        return FALSE;
    }
    o->groundRay.surfaceMask = 1;
    o->groundRay.length = 0x32000;
    o->groundRay.retryInterval = 2;
    o->groundRay.dir.y = -0x1000;
    o->groundRay.dir.x = 0;
    o->groundRay.dir.z = 0;
    o->canHit = 0;
    o->destroyed = 0;
    o->type = 4;
    o->idleAnim = 0;
    o->attackAnim = 0;
    o->destroyedAnim = 0;
    o->kind = 0x16;
    o->direction.x = 0;
    o->direction.y = 0;
    o->direction.z = 0x1000;
    o->speed = 0;
    o->angle = 0;
    o->forceRayQuery = 0;
    o->enemyState = 0;
    o->unk_124 = -1;
    o->shotCooldown = 0;
    o->racerInside = 0;
    return TRUE;
}

struct UnkObj_02034748 {
    virtual void v0(); virtual void v1();
};

struct UnkStruct_02034748_Trap_dtor {
    void *vtbl;
    u8 pad4[0x40 - 4];
    UnkObj_02034748 *f40;
    u8 pad44[0x140 - 0x44];
    void *f140;
    void *f144;
    void *f148;
};

extern "C" {

UnkStruct_02034748_Trap_dtor *Trap_dtor(UnkStruct_02034748_Trap_dtor *o)
{
    NameHash h;
    o->vtbl = Trap_vtable;
    if (o->f40 != 0) {
        if (o->f140 != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)o->f140);
        }
        if (o->f144 != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)o->f144);
        }
        if (o->f148 != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)o->f148);
        }
        if (o->f40 != 0) {
            o->f40->v1();
        }
        o->f40 = 0;
        h.hash = NameHash_FromString(&h, (const s8 *)data_021074a0);
        ResourceManager_UnloadPackage(gResourceManager, h);
    }
    Entity_dtorBase((u8 *)o);
    return o;
}

}

struct UnkObj_020347d0 {
    virtual void v0(); virtual void v1();
};

struct UnkStruct_020347d0_Trap_deletingDtor {
    void *vtbl;
    u8 pad4[0x40 - 4];
    UnkObj_020347d0 *f40;
    u8 pad44[0x140 - 0x44];
    void *f140;
    void *f144;
    void *f148;
};

extern "C" {

UnkStruct_020347d0_Trap_deletingDtor *Trap_deletingDtor(UnkStruct_020347d0_Trap_deletingDtor *o)
{
    NameHash h;
    o->vtbl = Trap_vtable;
    if (o->f40 != 0) {
        if (o->f140 != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)o->f140);
        }
        if (o->f144 != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)o->f144);
        }
        if (o->f148 != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)o->f148);
        }
        if (o->f40 != 0) {
            o->f40->v1();
        }
        o->f40 = 0;
        h.hash = NameHash_FromString(&h, (const s8 *)data_021074a0);
        ResourceManager_UnloadPackage(gResourceManager, h);
    }
    Entity_dtorBase((u8 *)o);
    _ZdlPv(o);
    return o;
}

}

void Trap_SetEnumProperty(Trap *o, Key_0203485c a, Key_0203485c b) {
    if (a.v == ((Key_0203485c *)data_021071ac)[7].v) {
        if (b.v == ((Key_0203485c *)data_021071ac)[0x11].v) {
            o->type = 1;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x6].v) {
            o->type = 0;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x8].v) {
            o->type = 2;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x19].v) {
            o->type = 3;
        }
    } else if (a.v == ((Key_0203485c *)data_021071ac)[0x1f].v) {
        if (b.v == ((Key_0203485c *)data_021071ac)[0x1e].v) {
            o->kind = 0;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x1d].v) {
            o->kind = 1;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x1c].v) {
            o->kind = 2;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x1b].v) {
            o->kind = 3;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x19].v) {
            o->kind = 4;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x1a].v) {
            o->kind = 5;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x18].v) {
            o->kind = 6;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x17].v) {
            o->kind = 7;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x16].v) {
            o->kind = 8;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x13].v) {
            o->kind = 9;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x3].v) {
            o->kind = 10;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x14].v) {
            o->kind = 11;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x4].v) {
            o->kind = 12;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0x1].v) {
            o->kind = 13;
        } else if (b.v == ((Key_0203485c *)&kTrapHashMonkeyBall)[0x7].v) {
            o->kind = 14;
        } else if (b.v == ((Key_0203485c *)&kTrapHashMonkeyBall)[0x5].v) {
            o->kind = 15;
        } else if (b.v == ((Key_0203485c *)&kTrapHashMonkeyBall)[0x3].v) {
            o->kind = 16;
        } else if (b.v == ((Key_0203485c *)&kTrapHashMonkeyBall)[0x2].v) {
            o->kind = 17;
        } else if (b.v == ((Key_0203485c *)&kTrapHashMonkeyBall)[0x1].v) {
            o->kind = 18;
        } else if (b.v == ((Key_0203485c *)&kTrapHashMonkeyBall)[0x0].v) {
            o->kind = 19;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0xe].v) {
            o->kind = 20;
        } else if (b.v == ((Key_0203485c *)data_021071ac)[0xd].v) {
            o->kind = 21;
        }
    }
}
#pragma thumb reset

