// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Racer/Racer.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/STAudio.h"
#include "engine/Audio/iSAL2_SounderGroup.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "engine/Math/Math.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "game/AI/AiController.h"
#include "game/Entities/Entity.h"
#include "game/Entities/EntityManager.h"
#include "game/HUD/HudMinimap.h"
#include "game/HUD/MinimapItem.h"
#include "game/Items/Projectile.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/NetManager.h"
#include "game/Physics/Vehicle.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/RacerAnimator.h"
#include "game/Save/GameData.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#endif

typedef struct G114_0202688c G114_0202688c;
typedef struct G6c_0202688c G6c_0202688c;
typedef struct G_0202688c G_0202688c;
typedef struct Mtx_0202688c Mtx_0202688c;
typedef struct Obj_02029364_Racer_SetDriveState Obj_02029364_Racer_SetDriveState;
typedef struct P_02105ed0 P_02105ed0;
typedef struct Param_02026e48 Param_02026e48;
typedef struct Slot_0202688c Slot_0202688c;
typedef struct Sub174_0202688c Sub174_0202688c;
typedef struct Sub764_0202688c Sub764_0202688c;
typedef struct UnkCfg_020261e0 UnkCfg_020261e0;
typedef struct UnkCfg_020264ac UnkCfg_020264ac;
typedef struct UnkG_020260b4 UnkG_020260b4;
typedef struct UnkG_0202677c UnkG_0202677c;
typedef struct UnkPos_020260b4 UnkPos_020260b4;
typedef struct UnkRes_020261e0 UnkRes_020261e0;
typedef struct UnkRes_020264ac UnkRes_020264ac;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkStruct_02105d50 UnkStruct_02105d50;
typedef struct UnkTab_020260b4 UnkTab_020260b4;

struct Param_02026e48 {
    u8 pad0[0x74];
    fx32 f74;
};

struct UnkG_0202677c {
    u8 pad0[0x174];
    SaveData sub;
};

struct UnkTab_020260b4 {
    s32 f0;
    u8 pad4[0x14];
};

struct UnkPos_020260b4 {
    s32 f0;
    s32 f4;
};

struct UnkG_020260b4 {
    u8 pad0[0x10];
    s32 f10;
};

struct Mtx_0202688c { fx32 m[9]; };

struct Sub174_0202688c {
    u8 pad0[0xf0];
    u8 bf0;
};

struct Sub764_0202688c {
    u8 pad0[0x114];
    s32 f114;
};

struct Slot_0202688c {
    s32 idx;
    u8 pad4[0x10];
};

struct G_0202688c {
    u8 pad0[0x174];
    Sub174_0202688c f174;
};

struct G114_0202688c {
    u8 pad0[0x34c];
    u8 b34c;
};

struct G6c_0202688c {
    u8 pad0[0x774];
    s32 f774;
};

struct P_02105ed0 {
    s32 f0;
    fx32 f4;
    fx32 f8;
    s32 fc;
};

struct UnkStruct_02105d50 {
    u8 pad0[0xd0];
    s32 fd0;
    u8 padd4[0xe0 - 0xd4];
    fx32 fe0;
    u8 pade4[0xec - 0xe4];
    s32 fec;
    s32 ff0;
    u8 padf4[0x1d8 - 0xf4];
    s32 f1d8;
    u8 pad1dc[0x1ec - 0x1dc];
    s32 f1ec;
};

struct UnkRes_020264ac {
    u8 pad0[0x44];
    UnkStruct_Handle4 f44;
};

struct UnkCfg_020264ac {
    u8 f0;
    u8 pad1[3];
    void *f4;
    void *f8;
};

struct UnkRes_020261e0 {
    u8 pad0[0x44];
    UnkStruct_Handle4 f44;
};

struct UnkCfg_020261e0 {
    u8 f0;
    u8 pad1[3];
    void *f4;
    void *f8;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

void Racer_InitSounds(Racer *p) {
    char buf[0x20];
    s32 v1;
    s32 v0;
    iSAL2_SounderGroup *q;

    if (p->controllerType != 0) {
        return;
    }
#ifdef PLATFORM_DC
    if (!LocalSession_IsRace())     /* the common sounds are loaded once, for player 1 */
#endif
    {
        STAudio_LoadXml(data_02106484);
        STAudio_LoadXml(data_0210648c);
    }
    AudioUtil_SPrintf(buf, data_0210649c, ((UnkTab_020260b4 *)data_02106140)[p->character].f0);
    STAudio_LoadXml(buf);
    AudioUtil_SPrintf(buf, data_021064a8, ((UnkTab_020260b4 *)data_02106140)[p->character].f0);
    p->engineMinCue = ((u32 (*)(const char *))Audio_HashString)(buf);
    AudioUtil_SPrintf(buf, data_021064b0, ((UnkTab_020260b4 *)data_02106140)[p->character].f0);
    p->engineMaxCue = ((u32 (*)(const char *))Audio_HashString)(buf);
    AudioUtil_SPrintf(buf, data_021064b8, ((UnkTab_020260b4 *)data_02106140)[p->character].f0);
    p->skidCue = ((u32 (*)(const char *))Audio_HashString)(buf);
    v1 = 0x7d0000;
    ((void (*)(u32, u32, s32 *))STAudio_SetParameter)(p->engineMinCue, 0, &v1);
    v0 = 0x7d0000;
    ((void (*)(u32, u32, s32 *))STAudio_SetParameter)(p->engineMaxCue, 0, &v0);
    q = (iSAL2_SounderGroup *)STAudio_FindSounder(p->engineMaxCue);
    if (q != NULL && gSounderGroupTypeId == q->base.base.typeId && !iSAL2_SounderGroup_GetPerfType((s32)q)) {
        UnkPos_020260b4 *r = (UnkPos_020260b4 *)iSAL2_SounderGroup_GetPerfParams((s32)q);
        s32 a = r->f0;
        p->pitchBase = a;
        p->pitchRange = r->f4 - (*(UnkG_020260b4 *)&data_02105ed0).f10 - a;
    }
    p->pitch = 0x3e8000;
    p->unk_b8c = 0x1000;
}

struct UnkHash_020261e0 {
    u32 v;
    UnkHash_020261e0 &operator=(u32 x) { v = x; return *this; }
};

struct UnkObj_020261e0 {
    virtual void v0();
    virtual void v1();
};

struct UnkStruct_020261e0_Racer_dtor {
    void *vtbl;
    u8 pad4[0x40 - 4];
    UnkObj_020261e0 *f40;
    u8 pad44[0x69c - 0x44];
    s32 f69c;
    UnkObj_020261e0 *f6a0;
    UnkObj_020261e0 *f6a4;
    u8 pad6a8[0x764 - 0x6a8];
    void *f764;
    UnkObj_020261e0 *f768;
    UnkRes_020261e0 *f76c;
    UnkRes_020261e0 *f770;
    UnkRes_020261e0 *f774[2];
    u8 pad77c[0x79c - 0x77c];
    UnkRes_020261e0 *f79c;
    UnkRes_020261e0 *f7a0;
    u8 pad7a4[0x7a8 - 0x7a4];
    UnkRes_020261e0 *f7a8;
    UnkRes_020261e0 *f7ac;
    UnkRes_020261e0 *f7b0;
    u8 pad7b4[0x7e8 - 0x7b4];
    u8 f7e8[0x83c - 0x7e8];
    s32 f83c;
    u8 pad840[0xb64 - 0x840];
    s32 fb64;
    s32 fb68;
    u8 padb6c[0xb78 - 0xb6c];
    s32 fb78;
    u8 padb7c[0xbdc - 0xb7c];
    UnkObj_020261e0 *fbdc[2];
    u8 padbe4[0xc28 - 0xbe4];
    void *fc28[2];
    void *fc30[2];
    s32 fc38;
    u8 padc3c[0xc4c - 0xc3c];
    UnkObj_020261e0 *fc4c;
    u8 padc50[2];
    u8 fc52;
};

extern "C" {

static inline void Release_020261e0(UnkRes_020261e0 *r)
{
    UnkStruct_Handle4 k;
    k.v = r->f44.v;
    EntityManager_DestroyEntity((EntityManager *)data_027e0060, k);
}

static inline void Unload_020261e0(const char *name)
{
    UnkHash_020261e0 h;
    h = NameHash_FromString(&h, (const s8 *)name);
    ((void (*)(void *, UnkHash_020261e0))ResourceManager_UnloadPackage)((*(void * *)&gResourceManager), h);
}

static inline void Del_020261e0(UnkObj_020261e0 *p) { if (p) p->v1(); }
static inline void Rel_020261e0(void *p) { if (p) AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)(*(void * *)&gAssetCache), (UnkStruct_020051b0_Obj *)p); }
static inline void Free_020261e0(void *p) { if (p != NULL) { MinimapItem_dtor((u8 *)p); _ZdlPv(p); } }
UnkStruct_020261e0_Racer_dtor *Racer_dtor(UnkStruct_020261e0_Racer_dtor *o)
{
    s32 i;

    o->vtbl = Racer_vtable;
    if ((*(void * *)&gMinimap) != NULL)
        Minimap_RemoveItem((Minimap *)(*(void * *)&gMinimap), (MinimapItem *)o->f7e8);
    if (o->f40 != 0)
        o->f40->v1();
    o->f40 = 0;
    if (o->fc4c != 0)
        o->fc4c->v1();
    o->fc4c = 0;
    for (i = 0; i < 2; i++) {
        Del_020261e0(o->fbdc[i]);
        Rel_020261e0(*(void * volatile *)&o->fc30[i]);
        o->fc30[i] = NULL;
        Free_020261e0(o->fc28[i]);
    }
    {
        void *p = o->f764;
        if (p != NULL) {
            RacerAnimator_dtor((RacerAnimator *)p);
            _ZdlPv(p);
        }
    }
    if (o->f76c != NULL)
        Release_020261e0(o->f76c);
    Unload_020261e0(kCharacters[o->f83c].folder);
    if (o->fbdc[0] != 0 && o->fc38 != o->f83c) {
        Unload_020261e0(kCharacters[o->fc38].folder);
    }
    o->fbdc[0] = 0;
    o->fbdc[1] = 0;
    if (o->f768 != 0)
        o->f768->v1();
    o->fb78 = 0;
    STAudio_Stop(o->fb68);
    STAudio_Stop(o->fb64);
    STAudio_Stop(0xa706b025);
    STAudio_Stop(0xf6d448f4);
    STAudio_Stop(0x9e664b64);
    if (o->f6a0 != 0)
        o->f6a0->v1();
    if (o->f6a4 != 0)
        o->f6a4->v1();
    Release_020261e0(o->f770);
    Release_020261e0(o->f79c);
    Release_020261e0(o->f7a0);
    Unload_020261e0(data_02106334);
    if (o->f7a8 != NULL)
        Release_020261e0(o->f7a8);
    if (o->f7ac != NULL)
        Release_020261e0(o->f7ac);
    if (o->f7b0 != NULL)
        Release_020261e0(o->f7b0);
    for (i = 0; i < 2; i++) {
        if (o->f774[i] != NULL)
            Release_020261e0(o->f774[i]);
    }
    if (o->fc52)
        (*(UnkCfg_020261e0 *)&sRacerShared).f0 = 0;
    if (o->f69c == 0 && (*(u8 * *)&gGameData)[0xbcd] == 0) {
        NNS_GfdDefaultFuncFreeTexVram((u32)(*(UnkCfg_020261e0 *)&sRacerShared).f8);
        (*(void (**)(void *))NNS_GfdDefaultFuncFreePlttVram)((*(UnkCfg_020261e0 *)&sRacerShared).f4);
        (*(UnkCfg_020261e0 *)&sRacerShared).f8 = NULL;
        (*(UnkCfg_020261e0 *)&sRacerShared).f4 = NULL;
    }
    MinimapItem_dtor(o->f7e8);
    Entity_dtorBase((u8 *)o);
    return o;
}

}

struct UnkHash_020264ac {
    u32 v;
    UnkHash_020264ac &operator=(u32 x) { v = x; return *this; }
};

struct UnkObj_020264ac {
    virtual void v0();
    virtual void v1();
};

struct UnkStruct_020264ac_Racer_deletingDtor {
    void *vtbl;
    u8 pad4[0x40 - 4];
    UnkObj_020264ac *f40;
    u8 pad44[0x69c - 0x44];
    s32 f69c;
    UnkObj_020264ac *f6a0;
    UnkObj_020264ac *f6a4;
    u8 pad6a8[0x764 - 0x6a8];
    void *f764;
    UnkObj_020264ac *f768;
    UnkRes_020264ac *f76c;
    UnkRes_020264ac *f770;
    UnkRes_020264ac *f774[2];
    u8 pad77c[0x79c - 0x77c];
    UnkRes_020264ac *f79c;
    UnkRes_020264ac *f7a0;
    u8 pad7a4[0x7a8 - 0x7a4];
    UnkRes_020264ac *f7a8;
    UnkRes_020264ac *f7ac;
    UnkRes_020264ac *f7b0;
    u8 pad7b4[0x7e8 - 0x7b4];
    u8 f7e8[0x83c - 0x7e8];
    s32 f83c;
    u8 pad840[0xb64 - 0x840];
    s32 fb64;
    s32 fb68;
    u8 padb6c[0xb78 - 0xb6c];
    s32 fb78;
    u8 padb7c[0xbdc - 0xb7c];
    UnkObj_020264ac *fbdc[2];
    u8 padbe4[0xc28 - 0xbe4];
    void *fc28[2];
    void *fc30[2];
    s32 fc38;
    u8 padc3c[0xc4c - 0xc3c];
    UnkObj_020264ac *fc4c;
    u8 padc50[2];
    u8 fc52;
};

extern "C" {

static inline void Release_020264ac(UnkRes_020264ac *r)
{
    UnkStruct_Handle4 k;
    k.v = r->f44.v;
    EntityManager_DestroyEntity((EntityManager *)data_027e0060, k);
}

static inline void Unload_020264ac(const char *name)
{
    UnkHash_020264ac h;
    h = NameHash_FromString(&h, (const s8 *)name);
    ((void (*)(void *, UnkHash_020264ac))ResourceManager_UnloadPackage)((*(void * *)&gResourceManager), h);
}

static inline void Del_020264ac(UnkObj_020264ac *p) { if (p) p->v1(); }
static inline void Rel_020264ac(void *p) { if (p) AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)(*(void * *)&gAssetCache), (UnkStruct_020051b0_Obj *)p); }
static inline void Free_020264ac(void *p) { if (p != NULL) { MinimapItem_dtor((u8 *)p); _ZdlPv(p); } }
UnkStruct_020264ac_Racer_deletingDtor *Racer_deletingDtor(UnkStruct_020264ac_Racer_deletingDtor *o)
{
    s32 i;

    o->vtbl = Racer_vtable;
    if ((*(void * *)&gMinimap) != NULL)
        Minimap_RemoveItem((Minimap *)(*(void * *)&gMinimap), (MinimapItem *)o->f7e8);
    if (o->f40 != 0)
        o->f40->v1();
    o->f40 = 0;
    if (o->fc4c != 0)
        o->fc4c->v1();
    o->fc4c = 0;
    for (i = 0; i < 2; i++) {
        Del_020264ac(o->fbdc[i]);
        Rel_020264ac(*(void * volatile *)&o->fc30[i]);
        o->fc30[i] = NULL;
        Free_020264ac(o->fc28[i]);
    }
    {
        void *p = o->f764;
        if (p != NULL) {
            RacerAnimator_dtor((RacerAnimator *)p);
            _ZdlPv(p);
        }
    }
    if (o->f76c != NULL)
        Release_020264ac(o->f76c);
    Unload_020264ac(kCharacters[o->f83c].folder);
    if (o->fbdc[0] != 0 && o->fc38 != o->f83c) {
        Unload_020264ac(kCharacters[o->fc38].folder);
    }
    o->fbdc[0] = 0;
    o->fbdc[1] = 0;
    if (o->f768 != 0)
        o->f768->v1();
    o->fb78 = 0;
    STAudio_Stop(o->fb68);
    STAudio_Stop(o->fb64);
    STAudio_Stop(0xa706b025);
    STAudio_Stop(0xf6d448f4);
    STAudio_Stop(0x9e664b64);
    if (o->f6a0 != 0)
        o->f6a0->v1();
    if (o->f6a4 != 0)
        o->f6a4->v1();
    Release_020264ac(o->f770);
    Release_020264ac(o->f79c);
    Release_020264ac(o->f7a0);
    Unload_020264ac(data_02106334);
    if (o->f7a8 != NULL)
        Release_020264ac(o->f7a8);
    if (o->f7ac != NULL)
        Release_020264ac(o->f7ac);
    if (o->f7b0 != NULL)
        Release_020264ac(o->f7b0);
    for (i = 0; i < 2; i++) {
        if (o->f774[i] != NULL)
            Release_020264ac(o->f774[i]);
    }
    if (o->fc52)
        (*(UnkCfg_020264ac *)&sRacerShared).f0 = 0;
    if (o->f69c == 0 && (*(u8 * *)&gGameData)[0xbcd] == 0) {
        NNS_GfdDefaultFuncFreeTexVram((u32)(*(UnkCfg_020264ac *)&sRacerShared).f8);
        (*(void (**)(void *))NNS_GfdDefaultFuncFreePlttVram)((*(UnkCfg_020264ac *)&sRacerShared).f4);
        (*(UnkCfg_020264ac *)&sRacerShared).f8 = NULL;
        (*(UnkCfg_020264ac *)&sRacerShared).f4 = NULL;
    }
    MinimapItem_dtor(o->f7e8);
    Entity_dtorBase((u8 *)o);
    _ZdlPv(o);
    return o;
}

}

static inline void Update_0202677c(SaveData *s)
{
    SaveData_IncrementU8((s32)s, &s->wfcItemHits);
    if (s->wfcItemHits >= 0x28)
        SaveData_UnlockChallenge(s, 0x15);
}

void Racer_CreditRammer(Racer *o, s32 flag)
{
    Racer *self = o->lastRammer;
    u32 key;
    u32 i;
    u32 v;

    if (self == 0 || flag != 0) {
        return;
    }
    if (o->raceTime - o->lastRamTime < 210) {
        if (self->controllerType == 0) {
            SaveData_UnlockChallenge(&(*(UnkG_0202677c * *)&gGameData)->sub, 0x23);
        }
        Racer_PlayAttackVoice((Obj_02028d84 *)self, (Obj_02028d84 *)o);
        if (self->controllerType == 0) {
            key = self->character;
            for (i = 0; i < 20; i++) {
                if (key == kRivals[i * 2]) {
                    v = data_020ec3f8[i * 2];
                    goto found;
                }
            }
            v = 0;
found:
            if (v == o->character)
                self->rivalHits++;
            if (self->animator->allStarState == 3) {
                if (++self->allStarHits == 3)
                    SaveData_UnlockChallenge(&(*(UnkG_0202677c * *)&gGameData)->sub, 0x20);
            }
            if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) && (*(u8 * *)&gRaceResults)[0x34c]) {
                Update_0202677c(&(*(UnkG_0202677c * *)&gGameData)->sub);
            }
        }
    }
    o->lastRammer = 0;
}
#pragma thumb reset

struct Vec_0202688c {
    fx32 x, y, z;
    Vec_0202688c() {}
    Vec_0202688c(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
    Vec_0202688c(const Vec_0202688c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_0202688c &operator=(const Vec_0202688c &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Tri_0202688c_Racer_Respawn {
    Vec_0202688c pos;
    s16 n1[3];
    s16 n2[3];
    u16 f18;
    u16 f1a_0 : 5;
    u16 f1a_5 : 4;
    u16 f1a_9 : 7;
    s32 f1c;
};

struct TriTbl_0202688c_Racer_Respawn {
    Tri_0202688c_Racer_Respawn *tris;
};

struct Racer_0202688c_Racer_Respawn {
    u8 pad0[0x4];
    Vec_0202688c pos;
    Mtx_0202688c mtx;
    u8 pad34[0x624];
    u8 b658;
    u8 pad659[0x3];
    s32 f65c;
    u8 b660;
    u8 b661;
    u8 pad662[0x2];
    s32 f664;
    u8 pad668[0x38];
    s32 f6a0;
    u8 pad6a4[0xc0];
    Sub764_0202688c * f764;
    u8 pad768[0x4c];
    u8 f7b4;
    u8 pad7b5[0x47];
    s32 f7fc;
    s32 f800;
    u8 pad804[0x30];
    s32 f834;
    u8 pad838[0x4];
    s32 f83c;
    u8 pad840[0xc];
    s32 f84c;
    u8 pad850[0xa];
    u8 b85a;
    u8 pad85b[0x41];
    s32 f89c;
    s32 f8a0;
    u8 pad8a4[0x8];
    s32 f8ac;
    u8 pad8b0[0x10];
    u8 b8c0;
    u8 pad8c1[0x3];
    s32 f8c4;
    u8 pad8c8[0x40];
    s32 f908;
    s32 f90c;
    u8 pad910[0xad];
    u8 b9bd;
    u8 pad9be[0x2];
    Racer_0202688c_Racer_Respawn * f9c0;
    s32 f9c4;
    s32 f9c8;
    s32 f9cc;
    u8 pad9d0[0xc];
    Mtx_0202688c f9dc;
    u8 pada00[0xc];
    Mtx_0202688c fa0c;
    Mtx_0202688c fa30;
    u8 pada54[0xc];
    Vec_0202688c fa60;
    u8 pada6c[0xc];
    u8 ba78;
    u8 pada79[0x2f];
    s32 faa8;
    u8 padaac[0x18];
    s32 fac4;
    u8 padac8[0x7];
    u8 bacf;
    u8 padad0[0x14];
    Slot_0202688c slots[5];
    u8 padb48[0x8];
    s32 fb50;
    u8 padb54[0xd];
    u8 bb61;
    u8 bb62;
    u8 padb63[0x75];
    s32 fbd8;
};

struct World_0202688c_Racer_Respawn {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[0x2648];
    TriTbl_0202688c_Racer_Respawn * f2658;
    u8 pad265c[0xc4];
    s32 f2720;
};

static inline fx32 FxMul_0202688c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_0202688c(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_0202688c(s32 *out, const Vec_0202688c &a, const Vec_0202688c &b)
{
    Set_0202688c(out, a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline void Scale_0202688c(s32 *out, const Vec_0202688c &a, fx32 k)
{
    Set_0202688c(out, FxMul_0202688c(a.x, k), FxMul_0202688c(a.y, k), FxMul_0202688c(a.z, k));
}

static inline void FromS16_0202688c(s32 *out, const s16 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline void Copy_0202688c(s32 *out, const s32 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline Vec_0202688c &Row_0202688c(Mtx_0202688c *m, int i)
{
    return *(Vec_0202688c *)&m->m[i * 3];
}

static inline s32 Abs_0202688c(s32 v, s32 zero)
{
    s32 m;
    s32 n;
    return *((v < zero) ? (n = -v, &n) : (m = v, &m));
}

static inline u32 Find_0202688c(s32 key)
{
    u32 i;
    for (i = 0; i < 20; i++) {
        if (key == kRivals[i * 2])
            return data_020ec3f8[i * 2];
    }
    return 0;
}

static inline void Update_0202688c(Sub174_0202688c *s)
{
    SaveData_IncrementU8((s32)s, &s->bf0);
    if (s->bf0 >= 0x28)
        SaveData_UnlockChallenge((SaveData *)s, 0x15);
}

static inline void Credit_0202688c(Racer_0202688c_Racer_Respawn *r, BOOL flag)
{
    Racer_0202688c_Racer_Respawn *p = r->f9c0;
    if (p == 0 || flag != 0) {
        return;
    }
    if (r->faa8 - r->f9c4 < 0xd2) {
        if (p->f834 == 0) {
            SaveData_UnlockChallenge((SaveData *)&(*(G_0202688c * *)&gGameData)->f174, 0x23);
        }
        Racer_PlayAttackVoice((Obj_02028d84 *)p, (Obj_02028d84 *)r);
        if (p->f834 == 0) {
            u32 v = Find_0202688c(p->f83c);
            if (v == (u32)r->f83c) {
                p->f9c8++;
            }
            if (p->f764->f114 == 3) {
                if (++p->f9cc == 3) {
                    SaveData_UnlockChallenge((SaveData *)&(*(G_0202688c * *)&gGameData)->f174, 0x20);
                }
            }
            if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) && (*(G114_0202688c * *)&gRaceResults)->b34c) {
                Update_0202688c(&(*(G_0202688c * *)&gGameData)->f174);
            }
        }
    }
    r->f9c0 = 0;
}

#pragma thumb on

extern "C" void Racer_Respawn(Racer_0202688c_Racer_Respawn *r, bool flag)
{
    Vec_0202688c d;
    Vec_0202688c n2;
    Vec_0202688c n1;
    Vec_0202688c tp;
    Vec_0202688c sc1;
    Vec_0202688c sc2;
    Tri_0202688c_Racer_Respawn *a;
    Tri_0202688c_Racer_Respawn *b;
    s32 prev;
    s32 half;
    s32 va;
    s32 vb;
    u8 f;

    if (r->f834 == 2) {
        return;
    }
    if (flag) {
        s32 idx = Track_GetPrevPathNode((Track *)(*(World_0202688c_Racer_Respawn * *)&gTrack), r->fb50);
        r->pos = (*(World_0202688c_Racer_Respawn * *)&gTrack)->f2658->tris[idx].pos;
    } else {
        s32 i;
        s32 min;
        s32 best;

        best = -1;
        min = 0x7fffffff;
        for (i = 0; i < 5; i++) {
            s32 v = (*(World_0202688c_Racer_Respawn * *)&gTrack)->f2658->tris[r->slots[i].idx].f1c;
            if (v < min) {
                best = i;
                min = v;
            }
        }
        s32 idx = Track_GetPrevPathNode((Track *)(*(World_0202688c_Racer_Respawn * *)&gTrack), r->slots[best].idx);
        Copy_0202688c((s32 *)&tp, (s32 *)&(*(World_0202688c_Racer_Respawn * *)&gTrack)->f2658->tris[idx].pos);
        r->pos = tp;
    }
    r->b658 = 1;
    r->f65c = 0;
    r->b660 = 0;
    r->b661 = 0;
    r->b9bd = 1;
    r->f7fc = 0;
    r->f800 = 0;
    Credit_0202688c(r, flag);
    RacerAnimator_Reset((s32)r->f764);
    r->f908 = 0;
    r->f90c = 0;
    r->f84c = 0;
    r->f664 = 0;
    r->ba78 = 0;
    r->b85a = 0;
    r->b8c0 = 0;
    r->f8ac = 0;
    prev = r->fb50;
    r->fb50 = Track_FindNearestPathNode((Track *)(*(World_0202688c_Racer_Respawn * *)&gTrack), (Vec_020339e8 *)&r->pos);
    if (r->bacf == 0) {
        va = (*(World_0202688c_Racer_Respawn * *)&gTrack)->f2658->tris[prev].f1c;
        vb = (*(World_0202688c_Racer_Respawn * *)&gTrack)->f2658->tris[r->fb50].f1c;
        half = (*(World_0202688c_Racer_Respawn * *)&gTrack)->f2720 / 2;
        if (Abs_0202688c(va - vb, (*(P_02105ed0 *)&data_02105ed0).fc) > half) {
            if (vb > va) {
                r->fac4 = -1;
            } else {
                r->fac4 = 1;
            }
        }
    }
    s32 idx = Track_GetNextPathNode((Track *)(*(World_0202688c_Racer_Respawn * *)&gTrack), r->fb50);
    Tri_0202688c_Racer_Respawn *tris = (*(World_0202688c_Racer_Respawn * *)&gTrack)->f2658->tris;
    a = &tris[r->fb50];
    b = &tris[idx];
    Sub_0202688c((s32 *)&d, b->pos, a->pos);
    const s16 *p2 = a->n2;
    FromS16_0202688c((s32 *)&n2, p2);
    const s16 *p1 = a->n1;
    FromS16_0202688c((s32 *)&n1, p1);
    *(Vec_0202688c *)&r->mtx.m[0] = n2;
    *(Vec_0202688c *)&r->mtx.m[3] = n1;
    *(Vec_0202688c *)&r->mtx.m[6] = d;
    Vec_0202688c u2;
    Vec_0202688c u1;
    Vec_0202688c t2;
    Vec_0202688c t1;
    u1 = Row_0202688c(&r->mtx, 1);
    ((void (*)(const Vec_0202688c *, Vec_0202688c *))VEC_Normalize)(&u1, &u1);
    t1 = u1;
    u2 = Row_0202688c(&r->mtx, 2);
    ((void (*)(const Vec_0202688c *, Vec_0202688c *))VEC_Normalize)(&u2, &u2);
    t2 = u2;
    VEC_CrossProduct((const VecFx32 *)&t1, (const VecFx32 *)&t2, (VecFx32 *)&Row_0202688c(&r->mtx, 0));
    ((void (*)(const Vec_0202688c *, Vec_0202688c *))VEC_Normalize)(&Row_0202688c(&r->mtx, 0), &Row_0202688c(&r->mtx, 0));
    VEC_CrossProduct((const VecFx32 *)&Row_0202688c(&r->mtx, 0), (const VecFx32 *)&t1, (VecFx32 *)&Row_0202688c(&r->mtx, 2));
    ((void (*)(const Vec_0202688c *, Vec_0202688c *))VEC_Normalize)(&Row_0202688c(&r->mtx, 2), &Row_0202688c(&r->mtx, 2));
    *(Vec_0202688c *)&r->mtx.m[3] = t1;
    r->fa0c = r->mtx;
    r->f9dc = r->fa0c;
    r->fa30 = (*(Mtx_0202688c *)&kMtx33Identity);
    ((void (*)(Racer_0202688c_Racer_Respawn *))Vehicle_ResetMotion)(r);
    Scale_0202688c((s32 *)&sc1, Row_0202688c(&r->mtx, 2), (*(P_02105ed0 *)&data_02105ed0).f8);
    r->fa60 = sc1;
    r->f8c4 = 0x4000;
    if (!flag) {
        RacerCounters_Add((UnkStruct_02020900 *)&r->f7b4, 5, 1);
    }
    Racer_SetDriveState((Obj_02029364_Racer_SetDriveState *)r, 0);
    f = 0;
    if ((*(World_0202688c_Racer_Respawn * *)&gTrack)->f2658->tris[r->fb50].f1a_5 & 4) {
        f = 1;
    }
    r->bb61 = f;
    if (r->bb61 != 0) {
        r->bb62 = 0;
    }
    if (r->f834 == 1) {
        AiController_Reset((AiController *)r->f6a0);
        Scale_0202688c((s32 *)&sc2, Row_0202688c(&r->mtx, 2), (*(P_02105ed0 *)&data_02105ed0).f4);
        r->fa60 = sc2;
        r->f8c4 = 0x2000;
    }
    s32 v;
    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3) {
        v = (*(G6c_0202688c * *)&gRace)->f774 * 5;
    } else {
        v = (*(G6c_0202688c * *)&gRace)->f774 * 2;
    }
    r->fbd8 = v + 8;
    if (r->f834 != 1) {
        r->f89c = 0xb4;
        r->f8a0 = 0;
    }
}

#pragma thumb reset

static inline fx32 FxMul_02026e48(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_02026e48 {
    fx32 x, y, z;
    Vec_02026e48() {}
    Vec_02026e48(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_02026e48(const Vec_02026e48 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02026e48 &operator=(const Vec_02026e48 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    Vec_02026e48 operator-(const Vec_02026e48 &o) const
    {
        return Vec_02026e48(x - o.x, y - o.y, z - o.z);
    }
    Vec_02026e48 operator-() const
    {
        return Vec_02026e48(-x, -y, -z);
    }
    Vec_02026e48 operator/(fx32 s) const
    {
        return Vec_02026e48(((fx32 (*)(fx32, fx32))FX_Div)(x, s), ((fx32 (*)(fx32, fx32))FX_Div)(y, s), ((fx32 (*)(fx32, fx32))FX_Div)(z, s));
    }
    Vec_02026e48 operator*(fx32 s) const
    {
        return Vec_02026e48(FxMul_02026e48(x, s), FxMul_02026e48(y, s), FxMul_02026e48(z, s));
    }
};

struct Racer_02026e48_Racer_CollideWithRacers {
    u8 pad0[4];
    Vec_02026e48 pos;
    struct {
        u8 pad0[0x18];
        Vec_02026e48 dir;
    } f10;
    u8 pad34[0x69c - 0x34];
    s32 f69c;
    u8 pad6a0[0x810 - 0x6a0];
    u8 f810;
    u8 pad811[3];
    s32 f814;
    u8 pad818[0x83c - 0x818];
    s32 f83c;
    u8 pad840[0x924 - 0x840];
    s32 f924;
};

#pragma thumb on

static inline void Set_02026e48(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline Vec_02026e48 Neg_02026e48(const Vec_02026e48 &a)
{
    Vec_02026e48 r;
    fx32 z = -a.z;
    fx32 x = -a.x;
    fx32 y = -a.y;
    ((s32 *)&r)[0] = x;
    ((s32 *)&r)[1] = y;
    ((s32 *)&r)[2] = z;
    return r;
}

static inline Vec_02026e48 Scale_02026e48(const Vec_02026e48 &a, fx32 k)
{
    Vec_02026e48 r;
    Set_02026e48((s32 *)&r, FxMul_02026e48(a.x, k), FxMul_02026e48(a.y, k), FxMul_02026e48(a.z, k));
    return r;
}

static inline fx32 Abs_02026e48(fx32 a)
{
    return a < 0 ? -a : a;
}

#define MAX_02026e48(a, b) ((a) >= (b) ? (a) : (b))

BOOL Racer_CollideWithRacers(Racer_02026e48_Racer_CollideWithRacers *o, Vec_02026e48 *out)
{
    Vec_02026e48 nrm;
    BOOL ret;
    s32 i;

    if (o->f814 == 3 || gRace->state == 3) {
        return FALSE;
    }
    ret = FALSE;
    if (o->f810 == 0) {
        return ret;
    }
    for (i = 0; i < gRace->racerCount; i++) {
        Racer_02026e48_Racer_CollideWithRacers *p;
        fx32 dx, dy, dz;
        fx32 d;

        if (!(sRacerCollisionDistanceGuard & 1)) {
            sRacerCollisionDistance = FX_Mul(kCharacters[o->f83c].bodyRadius + kCharacters[((Racer_02026e48_Racer_CollideWithRacers * *)gRacers)[i]->f83c].bodyRadius, data_02105e50);
            sRacerCollisionDistanceGuard |= 1;
        }
        if (i == o->f69c) {
            continue;
        }
        p = ((Racer_02026e48_Racer_CollideWithRacers * *)gRacers)[i];
        if (p->f810 == 0 || p->f814 == 3) {
            continue;
        }
        dx = Abs_02026e48(o->pos.x - p->pos.x);
        dy = Abs_02026e48(o->pos.y - p->pos.y);
        dz = Abs_02026e48(o->pos.z - p->pos.z);
        if (MAX_02026e48(dx, MAX_02026e48(dy, dz)) >= sRacerCollisionDistance) {
            continue;
        }
        d = VEC_Distance((const VecFx32 *)&o->pos, (const VecFx32 *)&p->pos);
        if (d >= sRacerCollisionDistance) {
            continue;
        }
        {
            Vec_02026e48 v = p->pos - o->pos;
            if (VEC_DotProduct((const VecFx32 *)&v, (const VecFx32 *)((u8 *)&o->f10 + 0x18)) <= (*(Param_02026e48 *)data_02105dd0).f74) {
                continue;
            }
        }
        {
            Vec_02026e48 w;
            Set_02026e48((s32 *)&w, o->pos.x - p->pos.x, o->pos.y - p->pos.y, o->pos.z - p->pos.z);
            nrm = w / d;
            ((void (*)(Racer_02026e48_Racer_CollideWithRacers *, Racer_02026e48_Racer_CollideWithRacers *, const Vec_02026e48 &, BOOL))Racer_OnRacerCollision)(p, o, Neg_02026e48(nrm), (o->f924 != 0 || o->f814 == 1) ? TRUE : FALSE);
            ((void (*)(Racer_02026e48_Racer_CollideWithRacers *, Racer_02026e48_Racer_CollideWithRacers *, const Vec_02026e48 &, BOOL))Racer_OnRacerCollision)(o, p, nrm, (p->f924 != 0 || p->f814 == 1) ? TRUE : FALSE);
            if (p->f814 == 3) {
                continue;
            }
            *out = Scale_02026e48(nrm, sRacerCollisionDistance - d);
            ret = TRUE;
        }
    }
    return ret;
}

#pragma thumb reset

static inline BOOL IsOk_02027104(UnkStruct_02027104_sub *p)
{
    BOOL ok = TRUE;
    if (p->f114 != 0 && p->f114 != 3)
        ok = FALSE;
    return ok;
}

void Racer_UpdateBodyRoll(UnkStruct_02027104 *self)
{
    s32 v;
    s32 a;
    u16 idx;
    Mtx33_02027104 mtx;

    if (self->f120 == 0 || self->f838 == 3 || !IsOk_02027104(self->f764)) {
        v = 0;
    } else if (self->f85a) {
        v = self->f8cc * (*(UnkStruct_02105d50 *)&data_02105d50).ff0;
    } else {
        v = self->f8c8 * (*(UnkStruct_02105d50 *)&data_02105d50).fec;
    }
    self->f8ec = FX_Mul(self->f8ec, 0xecd);
    self->f8ec += FX_Mul(v, (*(UnkStruct_02105d50 *)&data_02105d50).fe0);
    if ((*(UnkStruct_02105d50 *)&data_02105d50).f1ec == v) {
        s32 *p = &self->f8ec;
        if (self->f8ec < (*(UnkStruct_02105d50 *)&data_02105d50).fd0) {
            a = -self->f8ec;
            p = &a;
        }
        if (*p < (*(UnkStruct_02105d50 *)&data_02105d50).f1d8)
            self->f8ec = 0;
    }
    if (self->f8ec != 0) {
        idx = (u16)(((s64)self->f8ec * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
        MTX_RotAxis33((Mtx33_020cc738 *)&mtx, (const VecFx32 *)self->ff0, FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1]);
        Mtx33_Mul((const Mtx33_01ffeb98 *)&self->f10, (const Mtx33_01ffeb98 *)&mtx, (Mtx33_01ffeb98 *)&self->f10);
    }
    self->f8e4 = 0;
}

#pragma thumb on

void Racer_SetEngineSoundOn(s32 p0, s32 p1) {
    if ((s32)p1 == 1) {
        *(u8 *)((u8 *)p0 + 0xb7c) = 1;
        return;
    }
    *(u8 *)((u8 *)p0 + 0xb7d) = 1;
}

#pragma thumb reset

