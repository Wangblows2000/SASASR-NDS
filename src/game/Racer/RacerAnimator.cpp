// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Racer/RacerAnimator.h"
#include "engine/Core/NameHash.h"
#include "engine/Model/AnimPlayer.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelAnim.h"
#include "engine/Resource/AssetCache.h"
#include "game/Entities/EntityManager.h"
#include "game/Items/Projectile.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkEnt_0202df30 UnkEnt_0202df30;
typedef struct UnkEnt_0202e3b8 UnkEnt_0202e3b8;
typedef struct UnkG64_0202df30 UnkG64_0202df30;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;

struct UnkEnt_0202df30 {
    UnkStruct_Handle4 key;
    u32 val;
};

struct UnkG64_0202df30 { u8 pad[0xbcd]; u8 bbcd; };

struct UnkEnt_0202e3b8 {
    s32 f0;
    void *f4;
};

extern "C" void _ZdaPv(void *p);
extern "C" void *_Znam(u32 size);

static inline UnkStruct_Handle4 Hash_0202df30(const char *s)
{
    UnkStruct_Handle4 r;
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, (const s8 *)s);
    r = h;
    return r;
}

#pragma thumb on
static inline UnkStruct_Handle4 Hash1_0202df30(const char *s)
{
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, (const s8 *)s);
    return h;
}
static inline UnkStruct_Handle4 NoHash_0202df30(void)
{
    UnkStruct_Handle4 k;
    k.v = -1;
    return k;
}

static inline void LoadEnt_0202df30(UnkEnt_0202df30 *e, UnkStruct_Handle4 bank, BOOL flag)
{
    e->val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, e->key, NoHash_0202df30(), flag);
}

extern "C" RacerAnimator *RacerAnimator_ctor(RacerAnimator *o, Racer *p)
{
    UnkStruct_Handle4 bank;
    UnkEnt_0202df30 *e;
    s32 n;
    s32 i;
    BOOL flag;
    s32 t;
    UnkEnt_0202df30 *it;

    it = ((UnkEnt_0202df30 *)&o->anims);
    do {
        it->key.v = -1;
    } while (++it < &((UnkEnt_0202df30 *)&o->anims)[32]);
    o->racer = p;
    o->allStarState = 0;
    o->isReleasePending = 0;
    o->usesSharedBuffers = 0;
    o->isDancing = 0;
    if (sSharedAnimBuffers.buffers == NULL) {
        sSharedAnimBuffers.buffers = (void **)_Znam(0x20);
        for (i = 0; i < 8; i++) {
            sSharedAnimBuffers.buffers[i] = _Znam(kSharedAnimBufferSizes[i]);
            sSharedAnimBufferUsed[i] = 0;
        }
        o->ownsSharedBuffers = 1;
    } else {
        o->ownsSharedBuffers = 0;
    }
    bank.v = NameHash_FromString(&bank, (const s8 *)kCharacters[p->character].folder);
    MI_CpuCopy8(sRacerAnimKeys, o, 0x100);
    n = (*(UnkG64_0202df30 * *)&gGameData)->bbcd ? 0x14 : 0x1f;
    for (i = 0; i <= n; i++) {
        flag = TRUE;
        if (i >= 0x19) {
            flag = FALSE;
        }
        if (o->racer->hasAllStarModel && (u32)(i - 0x16) <= 1) {
            flag = FALSE;
        } else if (!o->racer->hasAllStarModel && i == 0x17) {
            flag = FALSE;
        }
        t = kRacerAnimPriority[i];
        if (t != 7 && t != 6) {
            if (t == 1 && o->racer->controllerType != 0) {
                ((UnkEnt_0202df30 *)&o->anims)[i].val = 0;
            } else {
                e = &((UnkEnt_0202df30 *)&o->anims)[i];
                e->val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, e->key, NoHash_0202df30(), flag);
            }
        } else {
            ((UnkEnt_0202df30 *)&o->anims)[i].val = 0;
            switch (o->racer->character) {
            case 10:
                switch (i) {
                case 0x15:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_021068e8), NoHash_0202df30(), flag);
                    break;
                case 0x16:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_021068f8), NoHash_0202df30(), flag);
                    break;
                case 0x17:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_0210690c), NoHash_0202df30(), flag);
                    break;
                case 0x18:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106920), NoHash_0202df30(), flag);
                    break;
                case 0x1e:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_0210692c), NoHash_0202df30(), flag);
                    break;
                }
                break;
            case 0:
                if (i == 0x1d) {
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106940), NoHash_0202df30(), flag);
                }
                break;
            case 16:
                switch (i) {
                case 0x1e:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106950), NoHash_0202df30(), flag);
                    break;
                case 0x1f:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106960), NoHash_0202df30(), flag);
                    break;
                }
                break;
            case 3:
                switch (i) {
                case 0x1e:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106950), NoHash_0202df30(), flag);
                    break;
                case 0x1f:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106960), NoHash_0202df30(), flag);
                    break;
                }
                break;
            case 17:
                if (i == 0x1e) {
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106974), NoHash_0202df30(), flag);
                }
                break;
            case 7:
                switch (i) {
                case 0x1e:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106984), NoHash_0202df30(), flag);
                    break;
                case 0x1f:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_0210699c), NoHash_0202df30(), flag);
                    break;
                case 0x1d:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_021069ac), NoHash_0202df30(), flag);
                    break;
                }
                break;
            case 8:
                switch (i) {
                case 0x1e:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106974), NoHash_0202df30(), flag);
                    break;
                case 0x1f:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_021069bc), NoHash_0202df30(), flag);
                    break;
                }
                break;
            case 15:
                switch (i) {
                case 0x15:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_021068e8), NoHash_0202df30(), flag);
                    break;
                case 0x17:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash1_0202df30(data_02106920), Hash1_0202df30(data_021069cc), flag);
                    break;
                case 0x19:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_021068f8), NoHash_0202df30(), flag);
                    break;
                }
                break;
            case 5:
                switch (i) {
                case 0x1e:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_02106984), NoHash_0202df30(), flag);
                    break;
                case 0x1a:
                    ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_021069d8), NoHash_0202df30(), flag);
                    break;
                }
                break;
            }
            if (((UnkEnt_0202df30 *)&o->anims)[i].val == 0) {
                LoadEnt_0202df30(&((UnkEnt_0202df30 *)o)[(u32)i], bank, flag);
            }
            if (((UnkEnt_0202df30 *)&o->anims)[i].val == 0 && i == 0x15) {
                ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_021068f8), NoHash_0202df30(), flag);
            }
            if (((UnkEnt_0202df30 *)&o->anims)[i].val == 0 && i == 0x17) {
                ((UnkEnt_0202df30 *)&o->anims)[i].val = ((u32 (*)(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32))ModelAnim_LoadIfPresent)(bank, Hash_0202df30(data_0210690c), NoHash_0202df30(), flag);
            }
        }
    }
    for (i = n + 1; i < 32; i++) {
        ((UnkEnt_0202df30 *)&o->anims)[i].val = 0;
    }
    o->priority = 0;
    o->current = 0xf;
    o->base = 0xf;
    if (((UnkEnt_0202df30 *)&o->anims)[15].val != 0) {
        Model_CreateAnimPlayer((u8 *)o->racer->base.model);
        AnimPlayer_SetDefault(o->racer->base.model->animPlayer, ((UnkEnt_0202df30 *)&o->anims)[15].val, 0x1000, 0);
        o->isEnabled = 1;
    } else {
        o->isEnabled = 0;
    }
    return o;
}

RacerAnimator *RacerAnimator_dtor(RacerAnimator *o)
{
    s32 i;
    if (o->usesSharedBuffers != 0) {
        RacerAnimator_ReleaseSharedAnims(o);
    }
    for (i = 0; i < 32; i++) {
        if (((UnkEnt_0202e3b8 *)&o->anims)[i].f4 != NULL) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (UnkStruct_020051b0_Obj *)((UnkEnt_0202e3b8 *)&o->anims)[i].f4);
        }
    }
    if (o->ownsSharedBuffers != 0) {
        for (i = 0; i < 8; i++) {
            _ZdaPv(sSharedAnimBuffers.buffers[i]);
        }
        _ZdaPv(sSharedAnimBuffers.buffers);
        sSharedAnimBuffers.buffers = (void **)NULL;
    }
    return o;
}
#pragma thumb reset

