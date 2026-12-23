// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Racer/Racer.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/STAudio.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Trail.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Input/Rumble.h"
#include "engine/Math/Math.h"
#include "engine/Math/Quaternion.h"
#include "engine/Memory/Heap.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelData.h"
#include "engine/Movie/Movie.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "engine/Texture/TexturePack.h"
#include "engine/types.h"
#include "game/AI/AiController.h"
#include "game/AllStar/ASFXProp.h"
#include "game/Audio/AudioManager.h"
#include "game/Camera/Camera.h"
#include "game/Entities/Entity.h"
#include "game/Entities/EntityManager.h"
#include "game/Entities/Trap.h"
#include "game/HUD/Hud.h"
#include "game/HUD/HudMinimap.h"
#include "game/HUD/MinimapItem.h"
#include "game/Items/Pickup.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Physics/Vehicle.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/RacerAnimator.h"
#include "game/Results/RaceResults.h"
#include "game/Save/GameData.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_atan.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_sincos.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#include "libs/NitroSDK/os/os_cache.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#define IS_SECOND_PLAYER() (LocalPlayer_Current() == 1)
/* Camera, fade and rumble below are those of this racer's player, whoever causes the hit. */
#define PLAYER_SCOPE(racer) LocalPlayerScope playerScope(racer)
#else
#define PLAYER_SCOPE(racer) ((void)0)
#define IS_SECOND_PLAYER() FALSE
#endif

typedef struct Blk_02029784 Blk_02029784;
typedef struct Cam_0202887c Cam_0202887c;
typedef struct Cfg1_0202bed8 Cfg1_0202bed8;
typedef struct Cfg2_0202bed8 Cfg2_0202bed8;
typedef struct Ctl_0202ca2c Ctl_0202ca2c;
typedef struct Ent24_0202dcf4 Ent24_0202dcf4;
typedef struct Ent94_0202dcf4 Ent94_0202dcf4;
typedef struct Ent_02028d84 Ent_02028d84;
typedef struct Ent_02029038 Ent_02029038;
typedef struct Ent_0202ab14 Ent_0202ab14;
typedef struct Ent_0202b428 Ent_0202b428;
typedef struct Ent_0202d830 Ent_0202d830;
typedef struct G64_0202ab14 G64_0202ab14;
typedef struct G64_0202d1fc G64_0202d1fc;
typedef struct G94_0202ab14 G94_0202ab14;
typedef struct G94_0202dcf4 G94_0202dcf4;
typedef struct G_0202887c G_0202887c;
typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct Info_0202ca2c Info_0202ca2c;
typedef struct Mtx33_0202dcf4 Mtx33_0202dcf4;
typedef struct Mtx_0202ca2c Mtx_0202ca2c;
typedef struct P1_0202c660 P1_0202c660;
typedef struct P1_0202d830 P1_0202d830;
typedef struct P2_0202d830 P2_0202d830;
typedef struct P3_0202c660 P3_0202c660;
typedef struct P3_0202d830 P3_0202d830;
typedef struct Prm_02029364 Prm_02029364;
typedef struct Rec_0202ab14 Rec_0202ab14;
typedef struct Rnd_0202999c Rnd_0202999c;
typedef struct Slot_020296b0 Slot_020296b0;
typedef struct Snd_0202d1fc Snd_0202d1fc;
typedef struct Sub_020290b0 Sub_020290b0;
typedef struct Sub_0202ca2c Sub_0202ca2c;
typedef struct Sub_0202d678 Sub_0202d678;
typedef struct Tab_0202b428 Tab_0202b428;
typedef struct Tex_020290b0 Tex_020290b0;
typedef struct Tex_0202912c Tex_0202912c;
typedef struct Unk0202b8ac_M33 Unk0202b8ac_M33;
typedef struct Unk0202b8ac_Prm Unk0202b8ac_Prm;
typedef struct Unk0202b8ac_Prm2 Unk0202b8ac_Prm2;
typedef struct UnkCfg_02028634 UnkCfg_02028634;
typedef struct UnkEnt_0202a7d4 UnkEnt_0202a7d4;
typedef struct UnkEnt_0202de58 UnkEnt_0202de58;
typedef struct UnkEntry_02029850 UnkEntry_02029850;
typedef struct UnkEntry_02106140 UnkEntry_02106140;
typedef struct UnkG2_0202a7d4 UnkG2_0202a7d4;
typedef struct UnkG64_02027f0c UnkG64_02027f0c;
typedef struct UnkG64_0202b0fc UnkG64_0202b0fc;
typedef struct UnkG_0202d554 UnkG_0202d554;
typedef struct UnkGlob_0202de58 UnkGlob_0202de58;
typedef struct UnkOpt_02027f0c UnkOpt_02027f0c;
typedef struct UnkSnd_0202de58 UnkSnd_0202de58;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkStruct_02028528_obj UnkStruct_02028528_obj;
typedef struct UnkStruct_02028a4c_obj UnkStruct_02028a4c_obj;
typedef struct UnkStruct_02028c50_obj UnkStruct_02028c50_obj;
typedef struct UnkStruct_02028f58_obj UnkStruct_02028f58_obj;
typedef struct UnkStruct_0203b75c UnkStruct_0203b75c;
typedef struct UnkStruct_02105d50_02028a4c UnkStruct_02105d50_02028a4c;
typedef struct UnkStruct_02105d50_020295ac UnkStruct_02105d50_020295ac;
typedef struct UnkStruct_02105d50_02029850 UnkStruct_02105d50_02029850;
typedef struct UnkStruct_02105dd0 UnkStruct_02105dd0;
typedef struct UnkStruct_02105e50_02029850 UnkStruct_02105e50_02029850;
typedef struct UnkStruct_02105ed0_02028c50 UnkStruct_02105ed0_02028c50;
typedef struct UnkStruct_02105ed0_02028f58 UnkStruct_02105ed0_02028f58;
typedef struct UnkSub_0202d554 UnkSub_0202d554;
typedef struct UnkTune_02027f0c UnkTune_02027f0c;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct Vec_0202d678 Vec_0202d678;
typedef struct Vec_0202d9c8 Vec_0202d9c8;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;

struct Mtx_0202ca2c { fx32 m[9]; };

struct Sub_0202ca2c {
    u8 pad0[0x10];
    fx32 val;
};

struct Info_0202ca2c {
    u8 pad0[4];
    Sub_0202ca2c a;
    u8 pad18[0x34 - 0x18];
    Sub_0202ca2c b;
    u8 pad48[0x64 - 0x48];
    u8 useB;
};

struct Ctl_0202ca2c {
    u8 pad0[0x10];
    Info_0202ca2c *info;
};

struct UnkEnt_0202a7d4 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
};

struct UnkG2_0202a7d4 {
    u8 pad0[0x48];
    struct { u8 pad[0x24]; UnkObj_0202a7d4 *f24; } *f48;
    void *f4c;
    u8 pad50[0x774 - 0x50];
    s32 f774;
};

struct Unk0202b8ac_M33 {
    fx32 m[9];
};

struct Unk0202b8ac_Prm {
    u8 pad0[0x20];
    fx32 f20;
    u8 pad24[0x34 - 0x24];
    fx32 f34;
    u8 pad38[0x4c - 0x38];
    fx32 f4c;
};

struct Unk0202b8ac_Prm2 {
    u8 pad0[0x14];
    fx32 f14;
};

struct P3_0202c660 { u8 pad0[8]; s32 f8; };

struct P1_0202c660 { u8 pad0[0x20]; s32 f20; };

struct Ent_0202ab14 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
};

struct G94_0202ab14 {
    s32 cur;
    u8 pad4[8];
    Ent_0202ab14 *tab;
};

struct Rec_0202ab14 {
    u8 pad0[0x44];
    s32 lim;                    /* 0xb10 */
    u8 pad48[0x50 - 0x48];
    s32 f50;                    /* 0xb1c */
    u8 pad54[0x120 - 0x54];
    u32 t[5];                   /* 0xbec */
    s32 n;                      /* 0xc00 */
};

struct G64_0202ab14 {
    u8 pad0[0x174];
    u8 f174[0xacc - 0x174];
    Rec_0202ab14 rec;           /* 0xacc */
};

struct Vec_0202d678 { fx32 x, y, z; };

struct Sub_0202d678 {
    u8 pad0[0x44];
    s32 f44;
    u8 pad48[0x84 - 0x48];
    void *f84;
};

struct UnkSub_0202d554 {
    u8 pad0[0xe4];
    u8 fe4[0xf0 - 0xe4];
    u8 ff0;
};

struct UnkG_0202d554 {
    u8 pad0[0x174];
    UnkSub_0202d554 sub;
};

struct UnkEntry_02029850 {
    u8 pad0[0x1c];
    fx32 f1c;
};

struct UnkStruct_02105e50_02029850 {
    u8 pad0[4];
    s32 f4;
};

struct UnkStruct_02105d50_02029850 {
    u8 pad0[0x48];
    s32 f48;
};

struct Ent_0202b428 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[0x28 - 0x20];
};

struct Tab_0202b428 {
    s32 cur;
    s32 count;
    u8 pad8[4];
    Ent_0202b428 *tab;
};

struct UnkStruct_02105d50_02028a4c {
    u8 pad0[0x28];
    fx32 f28;
};

struct UnkStruct_02028a4c_obj {
    u8 pad0[0x24];
    void *f24;
};

struct UnkG64_0202b0fc { u8 pad[0xb08]; s32 fb08; };

struct UnkStruct_02028528_obj {
    u8 pad0[0x24];
    void *f24;
};

struct Tex_0202912c {
    u8 f0;
    u8 pad1[3];
    u32 f4;
    u32 f8;
};

struct UnkG64_02027f0c {
    u8 pad0[0x174];
    SaveData sub;
};

struct UnkTune_02027f0c {
    u8 pad0[0x28];
    fx32 f28;
    fx32 f2c;
    fx32 f30;
};

struct UnkOpt_02027f0c {
    u8 pad0[0x14];
    s32 f14;
};

struct Mtx33_0202dcf4 { fx32 m[9]; };

struct Ent94_0202dcf4 {
    u8 pad0[0x24];
    u8 f24;
    u8 pad25[3];
};

struct G94_0202dcf4 {
    s32 cur;
    u8 pad4[8];
    Ent94_0202dcf4 *tab;
};

struct Ent24_0202dcf4 {
    u8 pad0[0x18];
    VecFx32 dir;
};

struct Ent_02028d84 { const char *name; u8 pad[0x14]; };

struct Ent_02029038 {
    const char *name;
    u8 pad4[0x14];
};

struct UnkStruct_02028c50_obj {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
};

struct UnkStruct_02105ed0_02028c50 {
    u8 pad0[0x74];
    s32 f74;
    s32 f78;
};

struct UnkEntry_02106140 { const char *name; u8 pad[0x14]; };

struct UnkStruct_02028f58_obj {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
};

struct UnkStruct_02105ed0_02028f58 {
    u8 pad0[0x74];
    s32 f74;
    s32 f78;
    s32 f7c;
};

struct UnkEnt_0202de58 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
};

struct UnkSnd_0202de58 {
    u8 pad0[0xdc];
    u8 fdc[0xf1 - 0xdc];
    u8 ff1[1];
};

struct UnkGlob_0202de58 {
    u8 pad0[0x174];
    UnkSnd_0202de58 snd;
};

struct Sub_020290b0 {
    u8 pad0[4];
    u8 f4;
};

struct Tex_020290b0 {
    u8 f0;
};

struct Prm_02029364 { u8 pad0[0x24]; fx32 f24; };

struct Slot_020296b0 {
    s32 a;
    s32 b;
};

struct Blk_02029784 {
    s32 w[9];
};

struct Cam_0202887c { u8 pad0[0x24]; Racer *f24; };

struct G_0202887c {
    u8 pad0[0x48];
    Cam_0202887c *f48;
    u8 pad4c[0x77c - 0x4c];
    s32 f77c;
};

struct UnkCfg_02028634 {
    u8 pad0[8];
    fx32 f8;
};

struct Vec_0202d9c8 { fx32 x, y, z; };

struct Cfg1_0202bed8 {
    u8 pad0[0x20];
    fx32 f20;
    u8 pad24[0x68 - 0x24];
    fx32 f68;
};

struct Cfg2_0202bed8 {
    u8 pad0[0x34];
    fx32 f34;
};

struct Ent_0202d830 {
    u8 pad0[4];
    VecFx32 pos;
    u8 pad10[0x34 - 0x10];
    VecFx32 scale;
    u8 pad40[0x49 - 0x40];
    u8 f49;
};

struct P1_0202d830 { u8 pad0[0x38]; fx32 f38; };

struct P2_0202d830 { u8 pad0[0x24]; fx32 f24; u8 pad28[0x7c - 0x28]; fx32 f7c; };

struct P3_0202d830 { u8 pad0[0x40]; fx32 f40; };

struct UnkStruct_02105d50_020295ac {
    u8 pad0[0x1c];
    fx32 f1c;
};

struct UnkStruct_02105dd0 { u8 pad[0x3c]; s32 f3c; s32 f40; };

struct Rnd_0202999c { u64 x, a, c; };

struct Snd_0202d1fc {
    u8 pad0[0xd0];
    u32 time;                   /* 0xd0 */
    u16 fd4;
    u16 fd6;
    u16 fd8;
};

struct G64_0202d1fc {
    u8 pad0[0x174];
    Snd_0202d1fc snd;           /* 0x174 */
    u8 pad250[0xb08 - 0x250];
    s32 fb08;                   /* 0xb08 */
    u8 padb0c[4];
    s32 fb10;                   /* 0xb10 */
};

struct Vec_02027f0c {
    fx32 x, y, z;
    Vec_02027f0c() {}
    Vec_02027f0c(const Vec_02027f0c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02027f0c &operator=(const Vec_02027f0c &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct UnkRacer_02027f0c_Racer_OnRacerCollision {
    u8 pad0[0x4];
    Vec_02027f0c pos;
    u8 pad10[0x70c];
    fx32 f71c;
    u8 pad720[0xc];
    s32 f72c;
    u8 pad730[0x34];
    RacerAnimator *f764;
    u8 pad768[0x4c];
    u8 f7b4[4];
    u8 pad7b8[0x5c];
    s32 f814;
    u8 pad818[0x1c];
    s32 f834;
    u8 pad838[0x4];
    s32 f83c;
    u8 pad840[0x1a];
    u8 f85a;
    u8 pad85b[0x11];
    s32 f86c;
    u8 pad870[0x2c];
    s32 f89c;
    s32 f8a0;
    u8 pad8a4[0x1c];
    u8 f8c0;
    u8 pad8c1[0x4f];
    Vec_02027f0c f910;
    s32 f91c;
    u8 pad920[0x8];
    s32 f928;
    u8 pad92c[0x4];
    s32 f930;
    u8 pad934[0x18];
    s32 f94c;
    u8 pad950[0x4];
    s32 f954;
    s32 f958;
    u8 pad95c[0x4];
    s32 f960;
    u8 pad964[0x18];
    u8 f97c;
    u8 pad97d[0x3];
    s32 f980;
    u8 pad984[0x38];
    u8 f9bc;
    u8 pad9bd[0x3];
    struct UnkRacer_02027f0c_Racer_OnRacerCollision *f9c0;
    s32 f9c4;
    s32 f9c8;
    s32 f9cc;
    u8 pad9d0[0x90];
    fx32 fa60[3];
    u8 pada6c[0x3c];
    s32 faa8;
    u8 padaac[0x20];
    u8 facc;
};

class UnkHud_02027f0c {
public:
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
    virtual void v34(UnkRacer_02027f0c_Racer_OnRacerCollision *a, UnkRacer_02027f0c_Racer_OnRacerCollision *b);
};

struct UnkG6c_02027f0c_Racer_OnRacerCollision {
    u8 pad0[0x48];
    CameraManager *f48;
    u8 pad4c[0x60 - 0x4c];
    UnkHud_02027f0c *f60;
    u8 pad64[0x77c - 0x64];
    s32 f77c;
};

static inline fx32 FxMul_02027f0c(fx32 a, fx32 b) {
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_02027f0c(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline Vec_02027f0c Scale_02027f0c(const Vec_02027f0c &a, fx32 k)
{
    Vec_02027f0c r;
    Set_02027f0c((s32 *)&r, FxMul_02027f0c(a.x, k), FxMul_02027f0c(a.y, k), FxMul_02027f0c(a.z, k));
    return r;
}

static inline void Update_02027f0c(SaveData *s) {
    SaveData_IncrementU8((s32)s, &s->wfcItemHits);
    if (s->wfcItemHits >= 0x28)
        SaveData_UnlockChallenge(s, 0x15);
}

static inline void Hit_02027f0c(UnkRacer_02027f0c_Racer_OnRacerCollision *r)
{
    Vec_02027f0c v;
    Racer_SetDriveState((Obj_02029364_Racer_SetDriveState *)r, 3);
    RacerCounters_Add((UnkStruct_02020900 *)r->f7b4, 4, 1);
    r->f85a = 0;
    r->f8c0 = 0;
    RacerAnimator_PlayFlipOut(r->f764);
    v.x = r->pos.x;
    v.y = r->pos.y;
    v.z = r->pos.z;
    ((void (*)(void *, u32, Vec_02027f0c *))AudioManager_PlayEffect3D)(gAudioManager, 0x37a1f99a, &v);
}

static inline BOOL IsA_02027f0c(RacerAnimator *p)
{
    return p->allStarState == 0 || p->allStarState == 3;
}

static inline BOOL IsB_02027f0c(UnkRacer_02027f0c_Racer_OnRacerCollision *o)
{
    if (o->f958 > 0)
        return TRUE;
    if (!IsA_02027f0c(o->f764))
        return TRUE;
    if (o->f89c > 0)
        return TRUE;
    return FALSE;
}

static inline u32 Find_02027f0c(s32 key)
{
    u32 i;
    for (i = 0; i < 20; i++) {
        if (key == kRivals[i * 2])
            return data_020ec3f8[i * 2];
    }
    return 0;
}

#pragma thumb on

extern "C" void Racer_OnRacerCollision(UnkRacer_02027f0c_Racer_OnRacerCollision *o, UnkRacer_02027f0c_Racer_OnRacerCollision *r, const Vec_02027f0c *vel, bool flag) {
    o->f9bc = 1;
    if (o->facc == 0) {
        o->f9c4 = o->faa8;
        o->f9c0 = r;
    }
    if (o->f834 == 0) {
        STAudio_Play((const char *)0xb5bf0982, 0, 0);
    }
    if (o->f958 > 0) {
        switch (o->f83c) {
        case 9:
        case 13:
        case 14:
        case 15:
            if (r->f960 <= 0) {
                r->f960 = 300;
            }
            return;
        case 18:
            if (r->f97c == 0) {
                PLAYER_SCOPE(r);
                if ((*(UnkG6c_02027f0c_Racer_OnRacerCollision * *)&gRace)->f48->target == (Entity *)r) {
                    gScreenFade->enabled = 1;
                    ScreenFade_FadeTo((u8 *)gScreenFade, 0x7fff, 0x1f, 0x2000);
                }
                r->f97c = 1;
                r->f980 = 30;
            }
            return;
        case 1: {
            PLAYER_SCOPE(r);
            Hit_02027f0c(r);
            if (r->f930 == 0) {
                if ((*(UnkG6c_02027f0c_Racer_OnRacerCollision * *)&gRace)->f77c == 2) {
                    r->f928 += 1000;
                    if (r->f928 > 10000) {
                        r->f928 = 10000;
                    }
                    if (r->f928 < 0) {
                        r->f928 = 0;
                    }
                }
                r->f930 = 60;
            }
            if ((*(UnkG6c_02027f0c_Racer_OnRacerCollision * *)&gRace)->f48->target == (Entity *)r) {
                Rumble_PlayHeavyHit();
            }
            r->fa60[0] = FxMul_02027f0c(r->fa60[0], (*(UnkTune_02027f0c *)&data_02105d50).f28);
            r->fa60[1] = FxMul_02027f0c(r->fa60[1], (*(UnkTune_02027f0c *)&data_02105d50).f28);
            r->fa60[2] = FxMul_02027f0c(r->fa60[2], (*(UnkTune_02027f0c *)&data_02105d50).f28);
            r->f954 = 300;
            return;
        }
        }
    }
    if (flag && o->f814 != 1 && o->f814 != 4 && o->f814 != 3 && !IsB_02027f0c(o)) {
        if (o->f94c != 0) {
            s32 v = o->f94c;
            if (v > 16) {
                v = 16;
            }
            o->f94c = v;
        } else {
            Racer_PlayAttackVoice((Obj_02028d84 *)r, (Obj_02028d84 *)o);
            if (r->f834 == 0) {
                u32 v = Find_02027f0c(r->f83c);
                if (v == (u32)o->f83c)
                    r->f9c8++;
                if (r->f764->allStarState == 3) {
                    if (++r->f9cc == 3)
                        SaveData_UnlockChallenge(&(*(UnkG64_02027f0c * *)&gGameData)->sub, 0x20);
                }
                if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) && (*(u8 * *)&gRaceResults)[0x34c]) {
                    Update_02027f0c(&(*(UnkG64_02027f0c * *)&gGameData)->sub);
                }
            }
            PLAYER_SCOPE(o);
            Hit_02027f0c(o);
            if (o->f930 == 0) {
                if ((*(UnkG6c_02027f0c_Racer_OnRacerCollision * *)&gRace)->f77c == 2) {
                    o->f928 += 1000;
                    if (o->f928 > 10000) {
                        o->f928 = 10000;
                    }
                    if (o->f928 < 0) {
                        o->f928 = 0;
                    }
                }
                o->f930 = 60;
            }
            if ((*(UnkG6c_02027f0c_Racer_OnRacerCollision * *)&gRace)->f48->target == (Entity *)o) {
                Rumble_PlayHeavyHit();
            }
            if (o->f834 != 1) {
                o->f89c = 0xb4;
                o->f8a0 = 0;
            }
            o->fa60[0] = FxMul_02027f0c(o->fa60[0], (*(UnkTune_02027f0c *)&data_02105d50).f30);
            o->fa60[1] = FxMul_02027f0c(o->fa60[1], (*(UnkTune_02027f0c *)&data_02105d50).f30);
            o->fa60[2] = FxMul_02027f0c(o->fa60[2], (*(UnkTune_02027f0c *)&data_02105d50).f30);
            if ((*(UnkOpt_02027f0c *)&sRacerShared).f14 != 0 && r->f814 != 2) {
                r->f91c += 5000;
                if (r->f91c > r->f72c) {
                    r->f91c = r->f72c;
                }
            }
            RacerCounters_Add((UnkStruct_02020900 *)r->f7b4, 3, 1);
        }
    } else {
        fx32 s = o->f71c;
        Vec_02027f0c b = Scale_02027f0c(Scale_02027f0c(*vel, (*(UnkTune_02027f0c *)&data_02105d50).f2c), s);
        o->f910 = b;
        Racer_JoltBody((Racer *)o);
        if (o->f930 == 0) {
            if ((*(UnkG6c_02027f0c_Racer_OnRacerCollision * *)&gRace)->f77c == 2) {
                o->f928 += 100;
                if (o->f928 > 10000) {
                    o->f928 = 10000;
                }
                if (o->f928 < 0) {
                    o->f928 = 0;
                }
            }
            o->f930 = 60;
        }
    }
    if (flag) {
        (*(UnkG6c_02027f0c_Racer_OnRacerCollision * *)&gRace)->f60->v34(o, r);
    }
    o->f86c = 0;
}

#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#pragma thumb on
void Racer_JoltBody(Racer *self)
{
    PLAYER_SCOPE(self);
    BOOL a, b;

    if ((*(UnkStruct_02028528_obj **)((*(u8 * *)&gRace) + 0x48))->f24 == self)
        Rumble_PlayLightHit();
    if (self->base.onGround == 0)
        return;
    switch (Rand32_w13(&self->random, 4)) {
    case 0:
        a = TRUE;
        b = FALSE;
        break;
    case 1:
        a = FALSE;
        b = TRUE;
        break;
    default:
        a = TRUE;
        b = TRUE;
        break;
    }
    if (b)
    {
        if (Rand32_w13(&self->random, 2) == 0)
            self->bodyPitchKick = -0x1f;
        else
            self->bodyPitchKick = 0x1f;
    }
    if (a)
    {
        if (Rand32_w13(&self->random, 2) == 0)
            self->bodyRollKick = -0x1f;
        else
            self->bodyRollKick = 0x1f;
    }
}
#pragma thumb reset

struct Vec_02028634 {
    fx32 x, y, z;
    Vec_02028634() {}
    Vec_02028634(const Vec_02028634 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02028634 &operator=(const Vec_02028634 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct UnkRacer_02028634_Racer_SpinOutFromNormal {
    u8 pad0[4];
    Vec_02028634 pos;   /* 0x004 */
    Vec_02028634 f10;   /* 0x010 */
    u8 pad1c[0x764 - 0x1c];
    void *f764;
    u8 pad768[0x814 - 0x768];
    s32 f814;
    u8 pad818[0x85a - 0x818];
    u8 f85a;
    u8 pad85b[0x86c - 0x85b];
    s32 f86c;
    u8 pad870[0x8c0 - 0x870];
    u8 f8c0;
    u8 pad8c1[0x908 - 0x8c1];
    s32 f908;
    u8 pad90c[0x928 - 0x90c];
    s32 f928;
    u8 pad92c[0x930 - 0x92c];
    s32 f930;
    u8 pad934[0xa60 - 0x934];
    Vec_02028634 fa60;
};

static inline fx32 FxMul_02028634(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_02028634(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline Vec_02028634 Scale_02028634(const Vec_02028634 &a, fx32 k)
{
    Vec_02028634 r;
    Set_02028634((s32 *)&r, FxMul_02028634(a.x, k), FxMul_02028634(a.y, k), FxMul_02028634(a.z, k));
    return r;
}

static inline void SubEq_02028634(Vec_02028634 &a, const Vec_02028634 &b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}

#pragma thumb on
void Racer_SpinOutFromNormal(UnkRacer_02028634_Racer_SpinOutFromNormal *p, const Vec_02028634 *n, const fx32 *pscale)
{
    PLAYER_SCOPE(p);
    fx32 d;
    fx32 scale;
    fx32 inv;
    Vec_02028634 pos;
    BOOL f;

    if (p->f908 != 0) {
        return;
    }
    d = VEC_DotProduct((const VecFx32 *)&p->f10, (const VecFx32 *)n);
    p->f85a = 0;
    p->f8c0 = 0;
    if (d >= (*(UnkCfg_02028634 *)data_02105dd0).f8) {
        RacerAnimator_PlaySpinLeft((RacerAnimator *)p->f764);
    } else {
        RacerAnimator_PlaySpinRight((RacerAnimator *)p->f764);
    }
    pos.x = p->pos.x;
    pos.y = p->pos.y;
    pos.z = p->pos.z;
    ((void (*)(void *, u32, Vec_02028634 *))AudioManager_PlayEffect3D)(gAudioManager, 0xb7a447eb, &pos);
    scale = *pscale;
    inv = FX_Mul(0x2000, VEC_DotProduct((const VecFx32 *)n, (const VecFx32 *)&p->fa60));
    SubEq_02028634(p->fa60, Scale_02028634(*n, inv));
    if (p->fa60.x != 0 || p->fa60.y != 0 || p->fa60.z != 0) {
        VEC_Normalize((const VecFx32 *)&p->fa60, (VecFx32 *)&p->fa60);
    }
    {
        fx32 k = *(const fx32 *)&scale;   /* a second copy, not propagated */
        p->fa60.x = FxMul_02028634(p->fa60.x, k);
        p->fa60.y = FxMul_02028634(p->fa60.y, k);
        p->fa60.z = FxMul_02028634(p->fa60.z, k);
    }
    p->f908 = 30;
    f = (p->f814 == 2 || p->f814 == 1) ? TRUE : FALSE;
    if (f) {
        Racer_SetDriveState((Obj_02029364_Racer_SetDriveState *)p, 0);
    }
    p->f86c = 0;
    if (gRace->cameras->target == (Entity *)p) {
        Rumble_PlayLightHit();
    }
    if (p->f930 == 0) {
        if (gRace->state == 2) {
            p->f928 += 1000;
            if (p->f928 > 10000) {
                p->f928 = 10000;
            }
            if (p->f928 < 0) {
                p->f928 = 0;
            }
        }
        p->f930 = 60;
    }
}

void Racer_SpinOutLight(void *o)
{
    fx32 v = 0xc00;
    Racer_SpinOut((Racer *)o, &v);
}

void Racer_SpinOutHeavy(void *o)
{
    fx32 v = 0x266;
    Racer_SpinOut((Racer *)o, &v);
}

#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on

static inline fx32 FX_Mul_0202887c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

void Racer_SpinOut(Racer *o, fx32 *p)
{
    PLAYER_SCOPE(o);
    VecFx32 v;
    fx32 s;
    BOOL f;

    if (o->spinOutTimer != 0)
        return;
    o->isDrifting = 0;
    o->isSliding = 0;
    if (Rand32_w13(&o->random, 2))
        RacerAnimator_PlaySpinLeft(o->animator);
    else
        RacerAnimator_PlaySpinRight(o->animator);
    v.x = o->base.pos.x;
    v.y = o->base.pos.y;
    v.z = o->base.pos.z;
    ((void (*)(void *, u32, VecFx32 *))AudioManager_PlayEffect3D)(gAudioManager, 0xb7a447eb, &v);
    if (o->velocity.x != 0 || o->velocity.y != 0 || o->velocity.z != 0)
        VEC_Normalize(&o->velocity, &o->velocity);
    s = FX_Mul(o->speed, *p);
    o->velocity.x = FX_Mul_0202887c(o->velocity.x, s);
    o->velocity.y = FX_Mul_0202887c(o->velocity.y, s);
    o->velocity.z = FX_Mul_0202887c(o->velocity.z, s);
    o->spinOutTimer = 30;
    f = TRUE;
    if (o->state != 2 && o->state != 1)
        f = FALSE;
    if (f)
        Racer_SetDriveState((Obj_02029364_Racer_SetDriveState *)o, 0);
    o->gripRecovery = 0;
    if (o->allStarEnergyCooldown == 0) {
        if ((*(G_0202887c * *)&gRace)->f77c == 2) {
            o->allStarEnergy += 1000;
            if (o->allStarEnergy > 10000)
                o->allStarEnergy = 10000;
            if (o->allStarEnergy < 0)
                o->allStarEnergy = 0;
        }
        o->allStarEnergyCooldown = 60;
    }
    if ((*(G_0202887c * *)&gRace)->f48->f24 == o)
        Rumble_PlayLightHit();
}

/* _ull_mul: signed operands widened, then multiplied as u64 */
static inline fx32 FX_Mul_02028a4c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

void Racer_FlipOut(UnkStruct_02028a4c *self)
{
    VecFx32 v;

    PLAYER_SCOPE(self);
    Racer_SetDriveState((Obj_02029364_Racer_SetDriveState *)self, 3);
    RacerCounters_Add((UnkStruct_02020900 *)self->f7b4, 4, 1);
    self->f85a = 0;
    self->f8c0 = 0;
    RacerAnimator_PlayFlipOut((RacerAnimator *)self->f764);
    v.x = self->f4;
    v.y = self->f8;
    v.z = self->fc;
    ((void (*)(void *, u32, VecFx32 *))AudioManager_PlayEffect3D)(gAudioManager, 0x37a1f99a, &v);
    if (self->f930 == 0) {
        if (*(s32 *)((*(u8 * *)&gRace) + 0x77c) == 2) {
            self->f928 += 1000;
            if (self->f928 > 10000)
                self->f928 = 10000;
            if (self->f928 < 0)
                self->f928 = 0;
        }
        self->f930 = 0x3c;
    }
    if ((*(UnkStruct_02028a4c_obj **)((*(u8 * *)&gRace) + 0x48))->f24 == self)
        Rumble_PlayHeavyHit();
    self->fa60[0] = FX_Mul_02028a4c(self->fa60[0], (*(UnkStruct_02105d50_02028a4c *)&data_02105d50).f28);
    self->fa60[1] = FX_Mul_02028a4c(self->fa60[1], (*(UnkStruct_02105d50_02028a4c *)&data_02105d50).f28);
    self->fa60[2] = FX_Mul_02028a4c(self->fa60[2], (*(UnkStruct_02105d50_02028a4c *)&data_02105d50).f28);
}

void Racer_StartBoost(u8 *p, s32 *a) {
    s32 t;
    if (*(s32 *)(p + 0x854) < *a) *(s32 *)(p + 0x854) = *a;
    t = (*a * (*(s32 *)(p + 0x72c) / 4)) >> 12;
    if (*(s32 *)(p + 0x91c) < t) *(s32 *)(p + 0x91c) = t;
    Racer_SetDriveState((Obj_02029364_Racer_SetDriveState *)p, 1);
    if (sRacerShared.f14 != 0 && *(s32 *)(p + 0x814) != 2) {
        *(s32 *)(p + 0x91c) += 0x9c4;
        if (*(s32 *)(p + 0x91c) > *(s32 *)(p + 0x72c)) *(s32 *)(p + 0x91c) = *(s32 *)(p + 0x72c);
    }
    if (*(s32 *)(p + 0x834) == 0) {
        STAudio_Play((const char *)0xcb11cc6a, 0, 0);
    }
}

static inline void VecSub_02028bfc(const VecFx32 *a, const VecFx32 *b, VecFx32 *r)
{
    r->z = a->z - b->z;
    r->y = a->y - b->y;
    r->x = a->x - b->x;
}

static inline void VecAdd_02028bfc(const VecFx32 *a, const VecFx32 *b, VecFx32 *r)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    r->x = x;
    r->y = y;
    r->z = z;
}

void Racer_StartJump(Racer *p, const VecFx32 *a, const VecFx32 *b)
{
    fx32 r[3];
    fx32 d[3];
    if (p->jumpState == 0) {
        p->jumpState = 1;
        VecSub_02028bfc(&p->base.pos, a, (VecFx32 *)d);
        VecAdd_02028bfc(b, (VecFx32 *)d, (VecFx32 *)r);
        p->jumpTarget.x = r[0];
        p->jumpTarget.y = r[1];
        p->jumpTarget.z = r[2];
    }
}

static inline BOOL IsBoot2_02028c50(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

static inline s32 Abs_02028c50(s32 v)
{
    return v < 0 ? -v : v;
}

#define MAX_02028c50(a, b) ((a) >= (b) ? (a) : (b))

static inline BOOL IsNear_02028c50(Racer *self)
{
    UnkStruct_02028c50_obj *obj = *(UnkStruct_02028c50_obj **)((*(u8 * *)&gRace) + 0x48);
    s32 x;
    s32 z;
    s32 y;
    s32 dx, dy, dz;
    if (obj != NULL) {
        x = obj->x;
        y = obj->y;
        z = obj->z;
        dx = Abs_02028c50(x - self->base.pos.x);
        dy = Abs_02028c50(y - self->base.pos.y);
        dz = Abs_02028c50(z - self->base.pos.z);
        if (MAX_02028c50(dx, MAX_02028c50(dy, dz)) > 0x7d0000)
            return FALSE;
    }
    return TRUE;
}

void Racer_PlayPositionVoice(Racer *self, s32 a1)
{
    u8 n;
    s32 v;
    BOOL ok;
    const char *name;
    char buf[0x40];

    if (IsBoot2_02028c50())
        return;
    if (!IsNear_02028c50(self))
        return;
    ok = TRUE;
    v = (*(UnkStruct_02105ed0_02028c50 *)&data_02105ed0).f78;
    n = self->voiceCounts[1];
    if (a1 != 0) {
        v = (*(UnkStruct_02105ed0_02028c50 *)&data_02105ed0).f74;
        n = self->voiceCounts[0];
    }
    Debug_Printf(data_02106734, ((UnkEntry_02106140 *)data_02106140)[self->character].name, a1);
    if ((u32)self->positionVoiceCooldown != 0 && (u32)self->positionVoiceCooldown < 300)
        ok = FALSE;
    else
        (*(u32 *)&self->positionVoiceCooldown) = 1;
    if (n == 0)
        return;
    if (ok && (u32)self->raceTime < 300)
        ok = FALSE;
    if (ok) {
        name = ((UnkEntry_02106140 *)data_02106144)[self->character].name;
        AudioUtil_SNPrintf(buf, 0x3f, data_02106464, name, name, v, ((u32 (*)(void))AudioUtil_Rand)() % n);
        AudioManager_QueueSpeech((u8 *)gAudioManager, (s32)buf);
    }
}

void Debug_Printf(const char *fmt, ...)
{
}

#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#define ABS_02028d84(x) ((x) < 0 ? -(x) : (x))
#define MAX_02028d84(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on

static inline BOOL IsTwl_02028d84(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

static inline BOOL Near_02028d84(Race *g, Obj_02028d84 *o)
{
    CameraManager *c = g->cameras;
    fx32 x;
    fx32 z;
    fx32 y;
    fx32 dx;
    fx32 dy;
    fx32 dz;
    fx32 d;
    if (c != NULL) {
        x = (*(Vec_02028d84 *)&c->view).x;
        y = (*(Vec_02028d84 *)&c->view).y;
        z = (*(Vec_02028d84 *)&c->view).z;
        dx = ABS_02028d84(x - o->pos.x);
        dy = ABS_02028d84(y - o->pos.y);
        dz = ABS_02028d84(z - o->pos.z);
        d = MAX_02028d84(dx, MAX_02028d84(dy, dz));
        if (d > 0x7d0000)
            return FALSE;
    }
    return TRUE;
}

void Racer_PlayAttackVoice(Obj_02028d84 *o, Obj_02028d84 *other)
{
    char buf2[0x40];
    char buf[0x40];
    Race *g;

    if (!IsTwl_02028d84()) {
        g = gRace;
        if (!Near_02028d84(g, o))
            return;
        if (other != NULL && Rand32_w13(&gRandom, 100) < 50) {
            u8 n;
            const char *name;
            if (IsTwl_02028d84())
                return;
            if (!Near_02028d84(g, other))
                return;
            n = other->fb99;
            if (n == 0)
                return;
            name = ((Ent_02028d84 *)data_02106144)[other->f83c].name;
            AudioUtil_SNPrintf(buf, 0x3f, data_02106464, name, name, ((u32 *)&data_02105ed0)[0x78 / 4], ((u32 (*)(void))AudioUtil_Rand)() % n);
            AudioManager_QueueSpeech((u8 *)gAudioManager, (s32)buf);
        } else {
            u8 n;
            BOOL ok;
            const char *name;
            n = o->fb9c;
            if (n == 0)
                return;
            ok = TRUE;
            if (o->fb94 != 0 && o->fb94 < 360)
                ok = FALSE;
            else
                o->fb94 = 1;
            if (!ok)
                return;
            name = ((Ent_02028d84 *)data_02106144)[o->f83c].name;
            AudioUtil_SNPrintf(buf2, 0x3f, data_02106464, name, name, data_02105f50[1], ((u32 (*)(void))AudioUtil_Rand)() % n);
            AudioManager_QueueSpeech((u8 *)gAudioManager, (s32)buf2);
        }
    }
}

static inline BOOL IsBoot2_02028f58(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

static inline s32 Abs_02028f58(s32 v)
{
    return v < 0 ? -v : v;
}

#define MAX_02028f58(a, b) ((a) >= (b) ? (a) : (b))

static inline BOOL IsNear_02028f58(Racer *self)
{
    UnkStruct_02028f58_obj *obj = *(UnkStruct_02028f58_obj **)((*(u8 * *)&gRace) + 0x48);
    s32 x;
    s32 z;
    s32 y;
    s32 dx, dy, dz;
    if (obj != NULL) {
        x = obj->x;
        y = obj->y;
        z = obj->z;
        dx = Abs_02028f58(x - self->base.pos.x);
        dy = Abs_02028f58(y - self->base.pos.y);
        dz = Abs_02028f58(z - self->base.pos.z);
        if (MAX_02028f58(dx, MAX_02028f58(dy, dz)) > 0x7d0000)
            return FALSE;
    }
    return TRUE;
}

void Racer_PlayResultVoice(Racer *self, s32 a1)
{
    const char *name;
    s32 v;
    u8 n;
    char buf[0x40];

    if (IsBoot2_02028f58())
        return;
    if (!IsNear_02028f58(self))
        return;
    name = ((UnkEntry_02106140 *)data_02106144)[self->character].name;
    v = (*(UnkStruct_02105ed0_02028f58 *)&data_02105ed0).f7c;
    n = self->voiceCounts[2];
    if (a1 == 0) {
        v = (*(s32 *)data_02105f50);
        n = self->voiceCounts[3];
    }
    if (n != 0) {
        AudioUtil_SNPrintf(buf, 0x3f, data_02106464, name, name, v, ((u32 (*)(void))AudioUtil_Rand)() % n);
        AudioManager_QueueSpeech((u8 *)gAudioManager, (s32)buf);
    }
}

static inline BOOL IsTwo_02029038(void)
{
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void Racer_PlayIntroVoice(Racer *p)
{
    char buf[0x40];
    u8 n;
    const char *name;
    if (IsTwo_02029038())
        return;
    n = p->voiceCounts[5];
    if (n == 0)
        return;
    name = ((Ent_02029038 *)data_02106144)[p->character].name;
    AudioUtil_SNPrintf(buf, 0x3f, data_02106464, name, name, data_02105f50[2], ((u32 (*)(void))AudioUtil_Rand)() % n);
    AudioManager_QueueSpeech((u8 *)gAudioManager, (s32)buf);
}

#pragma thumb reset

struct VObj_020290b0 {
    virtual void v0();
    virtual void v1();
};

struct UnkStruct_020290b0_Racer_SetAllStarModel {
    u8 pad0[0x40];
    Sub_020290b0 *f40;
    u8 pad44[0x76c - 0x44];
    void *f76c;
    u8 pad770[0x8ac - 0x770];
    s32 f8ac;
    u8 pad8b0[0xc4c - 0x8b0];
    VObj_020290b0 *fc4c;
    u8 fc50;
    u8 fc51;
    u8 fc52;
};

#pragma thumb on

extern "C" void Racer_SetAllStarModel(UnkStruct_020290b0_Racer_SetAllStarModel *p, u8 v)
{
    if (p->fc51 == 0)
        return;
    p->fc50 = v;
    p->f8ac = 0;
    if (*(volatile u8 *)&p->fc50 != 0) {
        p->f40->f4 = 0;
        Racer_LoadAllStarModel((Obj_0202912c *)p);
        if (p->f76c != 0)
            ASFXProp_SetState((UnkStruct_0203b75c *)p->f76c, 1);
        return;
    }
    p->f40->f4 = 1;
    if (p->fc4c != 0)
        p->fc4c->v1();
    p->fc4c = 0;
    (*(Tex_020290b0 *)&sRacerShared).f0 = 0;
    p->fc52 = 0;
    if (p->f76c != 0)
        ASFXProp_SetState((UnkStruct_0203b75c *)p->f76c, 6);
}

static inline NameHash MkHash_0202912c(const char *s)
{
    NameHash h;
    h.hash = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline void SetBufs_0202912c(Mdl_0202912c *m, void *a, void *b, void *c)
{
    m->f20 = a;
    m->f24 = b;
    m->f28 = c;
}

static inline void SetCb_0202912c(Mdl_0202912c *m, void *f, void *arg)
{
    m->f7c = f;
    m->f80 = arg;
}

static inline NameHash NoneH_0202912c(void)
{
    NameHash h;
    h.hash = -1;
    return h;
}

void Racer_LoadAllStarModel(Obj_0202912c *o)
{
    void *tex;
    void *res;
    void *ents;
    u32 size;

    Heap_Push(1);
    res = ((void * (*)(NameHash, const char *, u32, NameHash, u8, u8))ModelData_Load)(MkHash_0202912c(kCharacters[o->f83c].folder), data_0210638c, 0, NoneH_0202912c(), 0, 1);
    o->fc4c = (Mdl_0202912c *)Model_Create(res);
    if (res != 0) {
        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)(*(void * *)&gAssetCache), (UnkStruct_020051b0_Obj *)res);
    }
    Model_CreateAnimPlayer((u8 *)o->fc4c);
    o->fc4c->fe = 2;
    o->fc4c->f2d = 0;
    SetBufs_0202912c(o->fc4c, o->f4, o->f10, o->f34);
    if (o->f83c == 0xd) {
        SetCb_0202912c(o->fc4c, (void *)Racer_AnimateEggPart, o);
    } else if (o->f83c == 2 || o->f83c == 10 || o->f83c == 5 || o->f83c == 12) {
        SetCb_0202912c(o->fc4c, (void *)Racer_AnimateModelPart, o);
    }
    Heap_Pop();
    RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)o->fc4c, 1);
    gHeapUseTemp = 1;
    tex = ResourceManager_GetCompressedResource((ResourceManager *)(*(void * *)&gResourceManager), MkHash_0202912c(kCharacters[o->f83c].folder), MkHash_0202912c(data_02106748));
    ents = ((void * (*)(void *, NameHash, NameHash))ResourceManager_GetResource)((*(void * *)&gResourceManager), MkHash_0202912c(kCharacters[o->f83c].folder), MkHash_0202912c(data_0210675c));
    size = ((u32 (*)(void *, NameHash, NameHash))ResourceManager_GetFileSize)((*(void * *)&gResourceManager), MkHash_0202912c(kCharacters[o->f83c].folder), MkHash_0202912c(data_0210675c));
    DC_FlushRange(tex, ResourceManager_GetDataSize((ResourceManager *)(*(void * *)&gResourceManager), MkHash_0202912c(kCharacters[o->f83c].folder), MkHash_0202912c(data_02106748)));
    ((void (*)(void *, u32, u32))TexturePack_Upload)(tex, (*(Tex_0202912c *)&sRacerShared).f8, (*(Tex_0202912c *)&sRacerShared).f4);
    ModelData_BindTextures((Obj_02038944 *)*o->fc4c->f14, (TextureRemapEntry *)ents, size, 0, 1, (u32 *)&tex);
    ((void (*)(void *, NameHash, NameHash))ResourceManager_ReleaseResource)((*(void * *)&gResourceManager), MkHash_0202912c(kCharacters[o->f83c].folder), MkHash_0202912c(data_0210675c));
    ((void (*)(void *, NameHash, NameHash))ResourceManager_ReleaseResource)((*(void * *)&gResourceManager), MkHash_0202912c(kCharacters[o->f83c].folder), MkHash_0202912c(data_02106748));
    gHeapUseTemp = 0;
    Heap_ResetTemp();
    (*(Tex_0202912c *)&sRacerShared).f0 = 1;
    o->fc52 = 1;
}

#pragma thumb reset

struct Vec_02029364_Racer_SetDriveState;
static inline void Scale_02029364(s32 *out, const Vec_02029364_Racer_SetDriveState *v, fx32 s);
struct Vec_02029364_Racer_SetDriveState {
    fx32 x, y, z;
    void Scale(s32 *out, fx32 s) const { Scale_02029364(out, this, s); }
};
struct Mtx_02029364 {
    Vec_02029364_Racer_SetDriveState r[3];
    const Vec_02029364_Racer_SetDriveState &Row(s32 i) const { return r[i]; }
};

struct Obj_02029364_Racer_SetDriveState {
    u8 pad0[0x10 - 0x0];
    Mtx_02029364 mtx;
    u8 pad34[0x6a8 - 0x34];
    fx32 f6a8;
    u8 pad6ac[0x764 - 0x6ac];
    void *f764;
    u8 pad768[0x814 - 0x768];
    s32 state;
    s32 f818;
    u8 pad81c[0x85a - 0x81c];
    u8 f85a;
    u8 pad85b[0x8c0 - 0x85b];
    u8 f8c0;
    u8 pad8c1[0x8cc - 0x8c1];
    s32 f8cc;
    u8 pad8d0[0x8e8 - 0x8d0];
    s32 f8e8;
    u8 pad8ec[0x8f0 - 0x8ec];
    s32 f8f0;
    u8 pad8f4[0x908 - 0x8f4];
    s32 f908;
    u8 pad90c[0x91c - 0x90c];
    s32 f91c;
    s32 f920;
    s32 f924;
    u8 pad928[0x92c - 0x928];
    u8 f92c;
    u8 pad92d[0x978 - 0x92d];
    s32 f978;
    u8 pad97c[0x988 - 0x97c];
    s32 f988;
    Mtx_02029364 f98c;
    u8 pad9b0[0xa60 - 0x9b0];
    Vec_02029364_Racer_SetDriveState fa60;
};

#pragma thumb on

static inline fx32 FX_Mul_02029364(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Scale_02029364(s32 *out, const Vec_02029364_Racer_SetDriveState *v, fx32 s)
{
    fx32 z = FX_Mul_02029364(v->z, s);
    fx32 y = FX_Mul_02029364(v->y, s);
    fx32 x = FX_Mul_02029364(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

void Racer_SetDriveState(Obj_02029364_Racer_SetDriveState *o, s32 state)
{
    PLAYER_SCOPE(o);
    s32 cur = o->state;

    if (state == cur || (cur == 4 && state != 0))
        return;
    if (cur == 4 && state == 0) {
        fx32 s = o->f6a8;
        VEC_Normalize((const VecFx32 *)&o->fa60, (VecFx32 *)&o->fa60);
        o->fa60.x = FX_Mul_02029364(o->fa60.x, s);
        o->fa60.y = FX_Mul_02029364(o->fa60.y, s);
        o->fa60.z = FX_Mul_02029364(o->fa60.z, s);
    }
    if (o->state == 2 && o->f818 == 2)
        o->f818 = 3;
    if (state != 2 && state != 1 && o->f818 == 2)
        o->f818 = 3;
    if (state == 3) {
        if (gRace->cameras->target == (Entity *)o)
            Rumble_PlayHeavyHit();
        o->f85a = 0;
        o->f8c0 = 0;
        o->f8cc = 0;
        o->f988 = 90;
        o->f908 = 90;
        o->f98c = o->mtx;
        if (sRacerShared.f14 != 0 && o->f91c < 0)
            o->f91c = 0;
    } else if (state == 1) {
        Vec_02029364_Racer_SetDriveState v;
        RacerAnimator_PlayBoost((RacerAnimator *)o->f764);
        if (gRace->cameras->target == (Entity *)o)
            Rumble_PlayBoost();
        o->f818 = 1;
        o->f92c = 1;
        o->f8e8 = -31;
        o->f8f0 = 0;
        o->mtx.Row(2).Scale((s32 *)&v, (*(Prm_02029364 *)&data_02105d50).f24);
        o->fa60.x += v.x;
        o->fa60.y += v.y;
        o->fa60.z += v.z;
        o->f920 = 30;
        o->f924 = 40;
    } else if (state == 4) {
        o->f924 = 300;
        o->f978 = 300;
    }
    o->state = state;
}

#pragma thumb reset

/* function-local statics with run-time init guards */

#pragma thumb on
void Racer_UpdateHoverHeight(Racer *self)
{
    fx32 v;
    fx32 t;

    if (self->vehicleType != 1)
        return;
    if (!(sMaxHoverHeightGuard & 1)) {
        sMaxHoverHeight = 0xe000;
        sMaxHoverHeightGuard |= 1;
    }
    if (!(data_02114db0 & 1)) {
        data_02114db0 |= 1;
    }
    v = 0;
    t = self->speed;
    if (t > 0x4800 && self->controllerType != 2) {
        if (t < 0)
            t = -t;
        v = FX_Mul(t - 0x4800, 0x1400);
    }
    if (self->controllerType == 2)
        return;
    if (!(sHoverSmoothingGuard & 1)) {
        sHoverSmoothing = 0xecd;
        sHoverSmoothingGuard |= 1;
    }
    if (v > sMaxHoverHeight)
        v = sMaxHoverHeight;
    if (v < (*(UnkStruct_02105d50_020295ac *)&data_02105d50).f1c || !self->useWorldGravity || self->animator->allStarState == 3 ||
        (self->animator->allStarState != 0 && self->animator->allStarState != 3))
        v = 0;
    t = FX_Mul(v, 0x1000 - sHoverSmoothing);
    v = FX_Mul(self->hoverHeight, sHoverSmoothing);
    self->hoverHeight = v + t;
}

void Racer_SetPickup(Racer *p, s32 mode, BOOL force)
{
    if (p->isPickupUnlimited != 0 && mode != 0)
        return;
    if (p->heldPickup != 0 && !force)
        return;
    p->heldPickup = mode;
    p->pickupCount = 1;
    switch (mode) {
    case 0:
        p->pickupCount = 0;
        p->isPickupUnlimited = 0;
        break;
    case 2:
    case 6:
    case 8:
    case 12:
    case 14:
        p->tripleShotSlot++;
        if (*(volatile u8 *)&p->tripleShotSlot >= 2)
            p->tripleShotSlot = 0;
        ((Slot_020296b0 *)&p->tripleShotHits)[p->tripleShotSlot].a = 0;
        ((Slot_020296b0 *)&p->tripleShotHits)[p->tripleShotSlot].b = 0;
        p->pickupCount = 3;
        break;
    }
    if (p->controllerType == 1)
        ((void (*)(void *, s32))AiController_OnPickupReceived)(p->controller, mode);
}

void Racer_SetUnlimitedPickup(s32 p0, s32 p1) {
    Racer_SetPickup((Racer *)p0, p1, 1);
    *(u8 *)((u8 *)p0 + 0x87c) = 1;
}

#pragma thumb reset

struct Cam_02029784 {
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
    virtual void v14(s32 a);
    VecFx32 pos;
    Blk_02029784 blk;
};

struct UnkStruct_02029784_Racer_ShowPickupEffect {
    u8 pad0[0x10];
    Blk_02029784 blk;
    u8 pad34[0x79c - 0x34];
    Cam_02029784 *f79c;
};

#pragma thumb on

extern "C" void Racer_ShowPickupEffect(UnkStruct_02029784_Racer_ShowPickupEffect *p, const VecFx32 *v)
{
    p->f79c->pos = *v;
    p->f79c->blk = p->blk;
    p->f79c->v14(1);
}

void Racer_UpdateRacePosition(Racer *p)
{
    s32 old = p->racePosition;
    s32 i;
    p->racePosition = gRace->racerCount;
    for (i = 0; i < gRace->racerCount; i++) {
        if (gRacers[i] != p && Racer_IsAheadOf(p, gRacers[i]))
            p->racePosition--;
    }
    if (p->base.onGround != 0 && gRace->state == 2) {
        if (p->racePosition > old)
            RacerAnimator_PlayNegativeReaction(p->animator);
        else if (p->racePosition < old)
            RacerAnimator_PlayPositiveReaction(p->animator);
    }
}

static inline UnkEntry_02029850 *GetEntry_02029850(u8 *g, s32 i)
{
    return &(**(UnkEntry_02029850 ***)(g + 0x2658))[i];
}

void Racer_EstimateFinishTime(Racer *self, s32 a1)
{
    fx32 len;
    s32 lap;
    fx32 base;
    fx32 cur;
    fx32 pos;
    fx32 d;
    fx32 tot;
    fx32 x;

    len = *(fx32 *)((*(u8 * *)&gTrack) + 0x2720);
    if (self->lapDirection != 1)
        lap = self->completedLaps - 1;
    else
        lap = self->completedLaps;
    base = FX_Mul(len, lap << 12);
    if (self->pathNode == 0)
        cur = len;
    else
        cur = GetEntry_02029850((*(u8 * *)&gTrack), self->pathNode)->f1c;
    pos = GetEntry_02029850((*(u8 * *)&gTrack), Track_GetPrevPathNode((Track *)(*(u8 * *)&gTrack), self->pathNode))->f1c;
    d = FX_Mul(self->pathFraction, cur - pos);
    base = base + pos;
    x = base + d;
    tot = len * *(s32 *)((*(u8 * *)&gGameData) + 0xb10);
    if ((*(UnkStruct_02105e50_02029850 *)&data_02105e50).f4 == x)
        x = len / (*(UnkStruct_02105d50_02029850 *)&data_02105d50).f48;
    self->raceTime = FX_Mul(((fx32 (*)(fx32, fx32))FX_Div)(tot, x), a1 << 12) >> 12;
}

void Racer_ResetPathNode(s32 p0) {
    s32 t0 = Track_FindNearestPathNode((Track *)*(u32 *)((u8 *)&gTrack), (Vec_020339e8 *)((u8 *)p0 + 0x4));
    *(u32 *)((u8 *)p0 + 0xb50) = t0;
}

s32 Racer_AddRaceTime(Racer *p, s32 a)
{
    if (NetManager_GetRemoteLinkType((u8 *)(*(void * *)data_027e018c)) == 0) {
        p->raceTime += a;
    } else {
        p->netTimeOffset += a;
        p->raceTime += a;
    }
    return p->raceTime;
}

void Racer_SetHitImmunity(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)p0 + 0x834) != 1) {
        *(u32 *)((u8 *)p0 + 0x89c) = p1;
        *(u32 *)((u8 *)p0 + 0x8a0) = 0;
    }
}

#pragma thumb reset

#define I32(o, off) (*(s32 *)((u8 *)(o) + (off)))
#define U8F(o, off) (*(u8 *)((u8 *)(o) + (off)))
#define PTR(o, off) (*(u8 **)((u8 *)(o) + (off)))

struct Vec_0202999c {
    fx32 x, y, z;
    Vec_0202999c(const Vec_0202999c &v) : x(v.x), y(v.y), z(v.z) {}
};

static inline void AddF928_0202999c(u8 *o, s32 d)
{
    if (I32((*(u8 * *)&gRace), 0x77c) == 2) {
        I32(o, 0x928) += d;
        if (I32(o, 0x928) > 10000)
            I32(o, 0x928) = 10000;
        if (I32(o, 0x928) < 0)
            I32(o, 0x928) = 0;
    }
}

static inline s32 FxMulR_0202999c(s32 &a, s32 b)
{
    return (a * b) >> 12;
}
static inline void Boost_0202999c(u8 *o, fx32 m)
{
    s32 t;
    s32 k;
    I32(o, 0x91c) = I32(o, 0x72c);
    k = m;
    if (I32(o, 0x854) < *(s32 *)&k)
        I32(o, 0x854) = k;
    t = FxMulR_0202999c(*(s32 *)&k, I32(o, 0x72c) / 4);
    if (I32(o, 0x91c) < t)
        I32(o, 0x91c) = t;
    ((void (*)(u8 *, int))Racer_SetDriveState)(o, 1);
    if (((s32 *)&sRacerShared)[5] != 0 && I32(o, 0x814) != 2) {
        I32(o, 0x91c) += 2500;
        if (I32(o, 0x91c) > I32(o, 0x72c))
            I32(o, 0x91c) = I32(o, 0x72c);
    }
    if (I32(o, 0x834) == 0)
        ((void (*)(u32, s32, s32))STAudio_Play)(0xcb11cc6a, 0, 0);
}

static inline void Announce_0202999c(u8 *o)
{
    u8 d = U8F(o, 0xb9e);
    if (d) {
        char buf2[0x40];
        u32 name = data_02106144[I32(o, 0x83c)].w[0];
        AudioUtil_SNPrintf(buf2, 0x3f, data_02106464, name, name, data_02105f50[3], ((u32 (*)(void))AudioUtil_Rand)() % d);
        AudioManager_QueueSpeech((*(u8 * *)&gAudioManager), (s32)buf2);
    }
}

static inline u32 Rand_0202999c(Rnd_0202999c *r, u32 max)
{
    r->x = r->a * r->x + r->c;
    if (max != 0)
        return (u32)(((r->x >> 32) * (u64)max) >> 32);
    return (u32)(r->x >> 32);
}

static inline BOOL CanFire_0202999c(u8 *o)
{
    if (I32(o, 0x834) == 2)
        return TRUE;
    if (I32(o, 0x95c) > 0 && I32(o, 0x834) == 1)
        return FALSE;
    if (I32(o, 0x960) > 0)
        return FALSE;
    if (I32(o, 0x908) != 0)
        return FALSE;
    if (I32(o, 0x814) == 3)
        return FALSE;
    return TRUE;
}

#pragma thumb on
extern "C" void Racer_UpdatePickup(u8 *o)
{
    Tab3_0202999c tab;
    char buf[0x40];
    BOOL fire;
    s32 *extra;
    s32 extraV;
    u8 big;
    s32 xoff;
    u8 setTimer;
    u8 *unit;
    s32 cnt;
    u8 *q;
    u8 *tgt;
    s32 i;

    I32(o, 0x8a0)++;
    if (I32((*(u8 * *)&gRace), 0x77c) == 2) {
        if (I32(o, 0x930) > 0)
            I32(o, 0x930)--;
        {
            s32 a = I32(o, 0xb58) - 1;
            s32 b = I32((*(u8 * *)&gRace), 0x774) / 2;
            if (I32((*(u8 * *)&gRace), 0x77c) == 2) {
                I32(o, 0x928) += a - b;
                if (I32(o, 0x928) > 10000)
                    I32(o, 0x928) = 10000;
                if (I32(o, 0x928) < 0)
                    I32(o, 0x928) = 0;
            }
        }
        if (I32(o, 0x934) > 0) {
            if (I32(o, 0x934) > I32(o, 0xb58)) {
                AddF928_0202999c(o, -1000);
                ((void (*)(u8 *, int))Racer_PlayPositionVoice)(o, 1);
            }
            if (I32(o, 0x934) < I32(o, 0xb58)) {
                AddF928_0202999c(o, 1000);
                ((void (*)(u8 *, int))Racer_PlayPositionVoice)(o, 0);
            }
        }
        I32(o, 0x934) = I32(o, 0xb58);
    }

    if (I32(o, 0x958) > 0) {
        I32(o, 0x958)--;
        if (PTR(o, 0x76c) != 0) {
            if (I32(PTR(o, 0x76c), 0x94) == 2) {
                if (I32(o, 0x8c8) + I32(o, 0x8cc) < -61)
                    ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 7);
                if (I32(o, 0x8c8) + I32(o, 0x8cc) > 61)
                    ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 8);
            }
            switch (I32(PTR(o, 0x76c), 0x94)) {
            case 7:
            case 8: {
                s32 s = I32(o, 0x8c8) + I32(o, 0x8cc);
                if (s < 0)
                    s = -s;
                if (s < 61)
                    ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 2);
                break;
            }
            }
        }
        if (I32(o, 0x958) == 0) {
            if (Pickup_IsAllStarAttack((s32)PTR(o, 0x938)) && PTR(PTR((*(u8 * *)&gRace), 0x48), 0x24) == o)
                ((void (*)(u8 *))Hud_HideAllStarOverlay)(PTR((*(u8 * *)&gRace), 0x4c));
            I32(o, 0x938) = 0;
            I32(o, 0x878) = 0;
            I32(o, 0x91c) = 0;
            U8F(o, 0x87c) = 0;
            I32(o, 0x928) = 0;
            ((void (*)(u8 *))RacerAnimator_EndAllStar)(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 5);
#ifdef PLATFORM_DC
            /* Two players can be in an all-star move at once and share the stream: the last one ends it.
             * Otherwise the second end cuts the fade-out short and the race music stays silent. */
            BOOL shared = FALSE;
            if (LocalSession_IsRace()) {
                s32 n = I32((*(u8 * *)&gRace), 0x774);
                for (s32 k = 0; k < n; k++) {
                    u8 *r = (u8 *)gRacers[k];
                    if (r != (u8 *)o && I32(r, 0x958) > 0 && Pickup_IsAllStarAttack((s32)PTR(r, 0x938)))
                        shared = TRUE;
                }
            }
            if (!shared)
#endif
            AudioManager_StopRevengeMusic((UnkStruct_0205f20c *)(*(u8 * *)&gAudioManager));
            I32(o, 0x82c) = 0;
            I32(o, 0x824) = 0;
            I32(o, 0x828) = 0;
            if (PTR(o, 0x768) != 0)
                PTR(o, 0x768)[4] = 0;
        }
    }

    if (I32(o, 0x954) > 0)
        I32(o, 0x954)--;
    if (I32(o, 0x95c) > 0)
        I32(o, 0x95c)--;
    if (I32(o, 0x960) > 0)
        I32(o, 0x960)--;
    if (I32(o, 0x964) > 0)
        I32(o, 0x964)--;
    if (I32(o, 0x89c) > 0)
        I32(o, 0x89c)--;

    fire = FALSE;
    if (I32(o, 0x958) > 0 && I32(o, 0x938) == 0x12) {
        if (I32(PTR(o, 0x764), 0x114) == 3) {
            ((void (*)(u8 *))Racer_ActivateAllStar)(o);
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 2);
        }
    } else if (CanFire_0202999c(o)) {
        if (Pickup_FiresOnPress((int)PTR(o, 0x938))) {
            if (U8F(o, 0x870) && !U8F(o, 0x87d))
                fire = TRUE;
            else
                fire = FALSE;
        } else if (I32(o, 0x880) > 30 || (U8F(o, 0x87d) && !U8F(o, 0x870))) {
            fire = TRUE;
        } else {
            fire = FALSE;
        }
    }

    extra = 0;
    extraV = 0;
    if (I32(o, 0x834) == 2) {
        extra = (s32 *)(o + 0x888);
        extraV = I32(o, 0x884);
    }
    big = FALSE;
    xoff = 0;
    if (U8F(o, 0x858) && Pickup_CanFireBackwards((int)PTR(o, 0x938))) {
        xoff = 0x8000;
        big = TRUE;
    }
    if (I32(o, 0x874) > 0) {
        I32(o, 0x874)--;
        return;
    }
    if (!fire || I32(o, 0x878) <= 0)
        return;

    I32(o, 0x93c) = I32(o, 0x938);
    I32(o, 0x940) = I32(o, 0x880) >= 62 ? 62 : I32(o, 0x880);
    I32(o, 0x944) = I32(o, 0x878);
    U8F(o, 0x948) = xoff ? 1 : 0;
    unit = 0;
    setTimer = TRUE;

    switch (I32(o, 0x938)) {
    case 7:
    case 8:
    case 10: {
        s32 n = (I32(o, 0x880) + 15) / 15;
        cnt = I32(o, 0x878);
        if (cnt > n)
            cnt = n;
        if (cnt == 3)
            big = TRUE;
        i = 0;
        if (cnt > 0) {
            tab = kRocketSpreadAngles;
            for (; i < cnt; i++) {
                tgt = 0;
                if (I32(o, 0x834) == 2) {
                    s32 id = U8F(o + i, 0x894);
                    if (id != I32(o, 0xba0))
                        tgt = ((u8 * (*)(u8 *, s32))Race_FindRacerByNetPlayer)((*(u8 * *)&gRace), id);
                } else {
                    s32 pos;
                    s32 j;
                    s32 n2;
                    if (xoff)
                        pos = (i + 1) + I32(o, 0xb58);
                    else
                        pos = I32(o, 0xb58) - (i + 1);
                    q = o + i;
                    U8F(q, 0x894) = I32(o, 0xba0);
                    j = 0;
                    n2 = I32((*(u8 * *)&gRace), 0x774);
                    for (; j < n2; j++) {
                        u8 *p = ((u8 * *)gRacers)[j];
                        if (p != o && pos == I32(p, 0xb58)) {
                            tgt = p;
                            U8F(q, 0x894) = I32(p, 0xba0);
                            break;
                        }
                    }
                }
                ((void (*)(u8 *, u8 *, s32))ProjectilePool_AdvanceProjectile)(data_027e0068, ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), xoff + tab.v[i], tgt, big, extra), extraV);
            }
        }
        if (!U8F(o, 0x87c))
            I32(o, 0x878) -= cnt - 1;
        {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            ((void (*)(u8 *, u32, Vec_0202999c *))AudioManager_PlayEffect3D)((*(u8 * *)&gAudioManager), 0x3fb5167c, &v);
        }
        break;
    }
    case 13:
    case 14:
    case 15:
        if (I32(o, 0x878) == 3 && I32(o, 0x880) >= 30) {
            big = TRUE;
            ((void (*)(u8 *, u8 *, s32))ProjectilePool_AdvanceProjectile)(data_027e0068, ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), 0xa000, unit, TRUE, extra), extraV);
            unit = ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), 0x6000, 0, TRUE, extra);
            ((void (*)(u8 *, u8 *, s32))ProjectilePool_AdvanceProjectile)(data_027e0068, unit, extraV);
            if (!U8F(o, 0x87c))
                I32(o, 0x878) -= 2;
        }
        ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), 0x8000, 0, big, 0);
        ((void (*)(u8 *, u8 *, s32))ProjectilePool_AdvanceProjectile)(data_027e0068, unit, extraV);
        if (I32(o, 0x938) == 15) {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            ((void (*)(u8 *, u32, Vec_0202999c *))AudioManager_PlayEffect3D)((*(u8 * *)&gAudioManager), 0x61daa348, &v);
        } else {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            ((void (*)(u8 *, u32, Vec_0202999c *))AudioManager_PlayEffect3D)((*(u8 * *)&gAudioManager), 0xe1b857bb, &v);
        }
        break;
    case 6:
    case 12:
        if (I32(o, 0x878) == 3 && I32(o, 0x880) >= 30) {
            big = TRUE;
            ((void (*)(u8 *, u8 *, s32))ProjectilePool_AdvanceProjectile)(data_027e0068, ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), xoff + 0x800, unit, TRUE, extra), extraV);
            ((void (*)(u8 *, u8 *, s32))ProjectilePool_AdvanceProjectile)(data_027e0068, ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), xoff + 0xf800, unit, TRUE, extra), extraV);
            if (!U8F(o, 0x87c))
                I32(o, 0x878) -= 2;
        }
    case 4:
    case 5:
    case 9:
    case 11:
    case 19:
        ((void (*)(u8 *, u8 *, s32))ProjectilePool_AdvanceProjectile)(data_027e0068, ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), xoff, 0, big, extra), extraV);
        if (I32(o, 0x938) != 4) {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            ((void (*)(u8 *, u32, Vec_0202999c *))AudioManager_PlayEffect3D)((*(u8 * *)&gAudioManager), 0x3fb5167c, &v);
        } else {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            ((void (*)(u8 *, u32, Vec_0202999c *))AudioManager_PlayEffect3D)((*(u8 * *)&gAudioManager), 0x4ce7eb0a, &v);
        }
        break;
    case 1:
    case 2:
        Boost_0202999c(o, 0x1000);
        break;
    case 3:
        I32(o, 0x94c) = 420 - extraV;
        if (I32(o, 0x94c) < 0)
            I32(o, 0x94c) = 0;
        if (I32(o, 0x834) == 0)
            ((void (*)(u32, s32, s32))STAudio_Play)(0x992c03ea, 0, 0);
        break;
    case 18: {
        BOOL skip;
        I32(o, 0x958) = 600;
        AudioUtil_SNPrintf(buf, 0x40, data_0210676c, data_02106140[I32(o, 0x83c)].w[0]);
        Debug_Printf(data_02106774, buf);
        AudioManager_StartRevengeMusic((UnkStruct_0205f1c0 *)(*(u8 * *)&gAudioManager), (void *)((u32 (*)(const char *))Audio_HashString)(buf));
        ((void (*)(u32, s32, s32))STAudio_Play)(0x60c4cf08, 0, 0);
        if (I32(o, 0x834) == 0) {
            skip = FALSE;
            if (*(vu16 *)DSSHARED(0x02fffc40) == 2)
                skip = TRUE;
            if (!skip) {
                Announce_0202999c(o);
            }
            { u8 *p = (*(u8 * *)&gGameData) + 0x174; ((void (*)(u8 *, u8 *))SaveData_IncrementU32)(p, p + 0xe8); }
        }
        ((void (*)(u8 *))RacerAnimator_StartAllStar)(PTR(o, 0x764));
        if (PTR(o, 0x76c) != 0)
            ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 0);
        U8F(o, 0x87c) = 1;
        U8F(o, 0x974) = 1;
        I32(o, 0x928) = 0;
        I32(o, 0x9cc) = 0;
        I32(o, 0x950) = 0;
        I32(o, 0x95c) = 0;
        I32(o, 0x960) = 0;
        I32(o, 0x968) = 0;
        I32(o, 0x964) = 0;
        I32(o, 0x954) = 0;
        I32(o, 0x94c) = 0;
        break;
    }
    case 20:
    case 21:
        return;
    case 22:
    case 32:
        if (I32(o, 0x814) != 1 && I32(o, 0x8ac) == 0) {
            I32(o, 0x8ac) = 80;
            Boost_0202999c(o, 0x400);
        } else {
            setTimer = FALSE;
        }
        break;
    case 23:
        if (I32(PTR(o, 0x764), 0x108) == 30)
            break;
        ((void (*)(u8 *))RacerAnimator_PlayAllStarAction)(PTR(o, 0x764));
        ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        I32(o, 0x82c) = 0x52f663f9;
        I32(o, 0x824) = 10;
        I32(o, 0x828) = 0;
        break;
    case 24:
        if (I32(o, 0x814) == 1)
            break;
        if (I32(PTR(o, 0x764), 0x108) == 30)
            break;
        Boost_0202999c(o, 0x800);
        ((void (*)(u8 *))RacerAnimator_PlayAllStarAction)(PTR(o, 0x764));
        I32(o, 0x82c) = 0x52f663f9;
        I32(o, 0x824) = 30;
        I32(o, 0x828) = 0;
        if (PTR(o, 0x76c) != 0)
            ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 3);
        break;
    case 25: {
        Vec_0202999c v = *(Vec_0202999c *)(o + 4);
        ((void (*)(u8 *, u32, Vec_0202999c *))AudioManager_PlayEffect3D)((*(u8 * *)&gAudioManager), 0x3fb5167c, &v);
        if (Rand_0202999c((Rnd_0202999c *)(o + 0xa80), 100) < 50) {
            ((void (*)(u8 *))RacerAnimator_PlayAllStarAction)(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 3);
        } else {
            ((void (*)(u8 *))RacerAnimator_PlayAllStarAction2)(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 4);
        }
        ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        break;
    }
    case 29:
        if (I32(PTR(o, 0x764), 0x108) == 30)
            break;
        ((void (*)(u8 *))RacerAnimator_PlayAllStarAction)(PTR(o, 0x764));
        ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        I32(o, 0x82c) = 0x52f663f9;
        I32(o, 0x824) = 15;
        I32(o, 0x828) = 0;
        if (PTR(o, 0x76c) != 0)
            ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 3);
        break;
    case 26:
        ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        I32(o, 0x82c) = 0x3fb5167c;
        I32(o, 0x824) = 15;
        I32(o, 0x828) = 0;
        break;
    case 27:
        ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        I32(o, 0x82c) = 0x3fb5167c;
        I32(o, 0x824) = 15;
        I32(o, 0x828) = 0;
        break;
    case 28:
        if (I32(PTR(o, 0x764), 0x108) == 30 || I32(PTR(o, 0x764), 0x108) == 31)
            break;
        Boost_0202999c(o, 0x800);
        if (I32(o, 0x840) < data_02105dd0[0x68 / 4]) {
            ((void (*)(u8 *))RacerAnimator_PlayAllStarAction)(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 3);
        } else {
            ((void (*)(u8 *))RacerAnimator_PlayAllStarAction2)(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 4);
        }
        break;
    case 30:
        if (I32(PTR(o, 0x764), 0x108) == 30)
            break;
        Boost_0202999c(o, 0x800);
        ((void (*)(u8 *))RacerAnimator_PlayAllStarAction)(PTR(o, 0x764));
        if (PTR(o, 0x76c) != 0)
            ASFXProp_SetState((UnkStruct_0203b75c *)PTR(o, 0x76c), 3);
        break;
    case 31: {
        if (I32(o, 0x840) < data_02105dd0[0x58 / 4])
            ((void (*)(u8 *))RacerAnimator_PlayAllStarAction)(PTR(o, 0x764));
        else
            ((void (*)(u8 *))RacerAnimator_PlayAllStarAction2)(PTR(o, 0x764));
        ((u8 * (*)(u8 *, u8 *, int, int, u8 *, u8, s32 *))ProjectilePool_Fire)(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            ((void (*)(u8 *, u32, Vec_0202999c *))AudioManager_PlayEffect3D)((*(u8 * *)&gAudioManager), 0x3fb5167c, &v);
        }
        break;
    }
    case 0:
        break;
    case 16:
    case 17:
        break;
    }

    if (setTimer)
        I32(o, 0x874) = 30;
    if (I32(o, 0x938) != 3)
        I32(o, 0x94c) = I32(o, 0x94c) > 16 ? 16 : I32(o, 0x94c);
    if (I32(o, 0x938) == 9) {
        I32(o, 0x938) = 0x13;
        return;
    }
    if (!U8F(o, 0x87c)) {
        if (--I32(o, 0x878) == 0)
            I32(o, 0x938) = 0;
    }
}
#pragma thumb reset

static inline void VSet_0202a7d4(s32 *p, fx32 x, fx32 y, fx32 z)
{
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

static inline void VCopy_0202a7d4(s32 *d, const s32 *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static inline void FxMulI_0202a7d4(s32 *r, s32 a, s32 b)
{
    *r = (a * b) >> 12;
}

#pragma thumb on
#pragma opt_propagation off
void Racer_ActivateAllStar(UnkObj_0202a7d4 *o)
{
    VecFx32 a;
    s32 t;
    s32 i;
    s32 one;

    o->f958 = 600;
    o->f91c = o->f72c;
    one = 0x1000;
    if (o->f854 < one) {
        o->f854 = one;
    }
    FxMulI_0202a7d4((s32 *)&t, one, o->f72c / 4);
    if (o->f91c < t) {
        o->f91c = t;
    }
    Racer_SetDriveState((Obj_02029364_Racer_SetDriveState *)o, 1);
    if (sRacerShared.f14 != 0 && o->f814 != 2) {
        o->f91c += 2500;
        if (o->f91c > o->f72c) {
            o->f91c = o->f72c;
        }
    }
    if (o->f834 == 0) {
        STAudio_Play((const char *)0xcb11cc6a, 0, 0);
    }
    VSet_0202a7d4((s32 *)&a, 0, 0, 0);
    RacerCounters_Add((UnkStruct_02020900 *)o->sub, 0xb, 1);
    switch (o->f83c) {
    case 0:
        if (o->f834 == 0) {
            UnkEnt_0202a7d4 *e = (UnkEnt_0202a7d4 *)&gTrackTable->infos.entries[gTrackTable->current];
            if (e->f18 == 0 && e->f1c == 0 && o->f7e4 >= 2) {
                SaveData_UnlockChallenge((SaveData *)((*(u8 * *)&gGameData) + 0x174), 0x2a);
            }
        }
    case 6: {
        VecFx32 b;
        o->f938 = 0x16;
        VSet_0202a7d4((s32 *)&b, 0, 0x14000, 0);
        o->f768->base.visible = 1;
        VCopy_0202a7d4((s32 *)&a, (s32 *)&b);
        {
            Trail *s = o->f768;
            s->offset.x = a.x;
            s->offset.y = a.y;
            s->offset.z = a.z;
        }
        o->f768->colour = 0x3ff;
        o->f768->length = 0x1f;
        Trail_Reset(o->f768);
        break;
    }
    case 1:
    case 9:
    case 13:
    case 14:
    case 18:
        o->f938 = 0x14;
        break;
    case 2:
    case 12:
        o->f938 = 0x15;
        if ((*(UnkG2_0202a7d4 * *)&gRace)->f774 > 0) {
        i = 0;
        do {
            UnkObj_0202a7d4 *e = (UnkObj_0202a7d4 *)gRacers[i];
            if (e->f958 <= 0) {
                if (o->f83c == 0xc) {
                    e->f95c = 600;
                    e->h7a4 = 0x3c1f;
                } else {
                    e->f95c = 600;
                    e->h7a4 = 0x3ff;
                }
            }
        } while (++i < (*(UnkG2_0202a7d4 * *)&gRace)->f774);
        }
        break;
    case 10:
        o->f958 = 900;
        o->f938 = 0x17;
        break;
    case 17:
        o->f938 = 0x18;
        break;
    case 8:
        o->f938 = 0x19;
        break;
    case 4:
        o->f958 = 900;
        o->f938 = 0x1a;
        break;
    case 11:
        o->f958 = 900;
        o->f938 = 0x1b;
        break;
    case 16:
        o->f938 = 0x1c;
        break;
    case 7: {
        VecFx32 c;
        o->f938 = 0x1d;
        o->f768->base.visible = 1;
        VSet_0202a7d4((s32 *)&c, 0, 0x14000, 0);
        VCopy_0202a7d4((s32 *)&a, (s32 *)&c);
        {
            Trail *s = o->f768;
            s->offset.x = a.x;
            s->offset.y = a.y;
            s->offset.z = a.z;
        }
        o->f768->colour = 0x3e0;
        o->f768->length = 0x1f;
        Trail_Reset(o->f768);
        break;
    }
    case 5:
        o->f938 = 0x1e;
        break;
    case 3:
        o->f938 = 0x1f;
        break;
    case 19:
        o->f938 = 0x20;
        break;
    case 15:
        o->f938 = 0x14;
        o->f82c = 0x52f663f9;
        o->f824 = 0x23;
        o->f828 = 0x4b;
        break;
    default:
        o->f938 = 0x14;
        break;
    }
    if (Pickup_IsAllStarAttack(o->f938)) {
        UnkG2_0202a7d4 *g = (*(UnkG2_0202a7d4 * *)&gRace);
        if (g->f48->f24 == o) {
            ((void (*)(void *))Hud_ShowAllStarOverlay)(g->f4c);
        }
    }
}
#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

BOOL Racer_IsInvulnerable(Racer *p)
{
    BOOL t;
    if (p->allStarTimer > 0)
        return TRUE;
    t = TRUE;
    if (p->animator->allStarState != 0 && p->animator->allStarState != 3)
        t = FALSE;
    if (!t)
        return TRUE;
    if (p->immunityTimer > 0)
        return TRUE;
    return FALSE;
}

#pragma thumb reset

static inline void VecSet_0202ab14(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Copy_0202ab14(VecFx32 *d, const VecFx32 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static inline void VSub_0202ab14(s32 *out, const s32 *a, const s32 *b)
{
    VecSet_0202ab14(out, a[0] - b[0], a[1] - b[1], a[2] - b[2]);
}

static inline void Add_0202ab14(s32 *out, const s32 *a, const s32 *b)
{
    VecSet_0202ab14(out, a[0] + b[0], a[1] + b[1], a[2] + b[2]);
}

static inline void Div_0202ab14(s32 *out, const s32 *in, fx32 k)
{
    VecSet_0202ab14(out, ((fx32 (*)(fx32, fx32))FX_Div)(in[0], k), ((fx32 (*)(fx32, fx32))FX_Div)(in[1], k), ((fx32 (*)(fx32, fx32))FX_Div)(in[2], k));
}

static inline Sub_0202ab14 *GetSub_0202ab14(Obj_0202ab14 *o)
{
    return (Sub_0202ab14 *)((u8 *)o + 0x10);
}

static inline void SetDir_0202ab14(GhostNode *p, s32 x, s32 z)
{
    p->dirX = x;
    p->dirZ = z;
}

static inline void SetTime_0202ab14(Rec_0202ab14 *r, u32 idx, u32 t)
{
    if (idx < 5) {
        r->t[idx] = t;
    }
}

#pragma optimization_level 3
#pragma thumb on

void Racer_CompleteLap(Obj_0202ab14 *o)
{
    if (o->f834 == 0 && o->f83c == 8) {
        G94_0202ab14 *g = (G94_0202ab14 *)gTrackTable;
        s32 c = g->cur;
        if ((g->tab + c)->f18 == 5 && (g->tab + c)->f1c == 1 && o->f898 == 0) {
            G64_0202ab14 *h = (*(G64_0202ab14 * *)&gGameData);
            if (h->rec.f50 != 0) {
                SaveData_UnlockChallenge((SaveData *)h->f174, 0x2c);
            }
        }
    }
    o->f898 = 0;
#ifdef PLATFORM_DC
    if (o->f834 == 0 && IS_SECOND_PLAYER()) {   /* the lap table of the results is that of player 1 */
        s32 laps = (*(G64_0202ab14 * *)&gGameData)->rec.lim;
        if (laps == 0 || o->fac0 + 1 != laps) {
            Hud_ShowLapTime((u8 *)gRace->hud, o->fa98, o->faa0);
        }
    }
#endif
    if (o->f834 == 0 && !IS_SECOND_PLAYER()) {
        SetTime_0202ab14(&(*(G64_0202ab14 * *)&gGameData)->rec, o->fac0, o->fa98);
        (*(G64_0202ab14 * *)&gGameData)->rec.n = o->fac0 + 1;
        if ((*(G64_0202ab14 * *)&gGameData)->rec.lim == 0 || o->fac0 + 1 != (*(G64_0202ab14 * *)&gGameData)->rec.lim) {
            Hud_ShowLapTime((u8 *)gRace->hud, o->fa98, o->faa0);
        }
    }
    if (o->fa98 < o->faa0 || o->faa0 == 0) {
        o->faa0 = o->fa98;
        o->fab8 = o->fab0;
        o->fabc = o->fab4;
    }
    if (o->fa98 < o->faa4 && o->bc24 != 0 && o->trail[0].n > 0) {
        fx32 k;
        o->faa4 = o->fa98;
        k = ((fx32 (*)(fx32, fx32))FX_Div)(o->fa98 << 12, 0x20000) & 0xfff;
        if (k != 0) {
            GhostNode *pp = &o->trail[0].pts[o->trail[0].n - 1];
            VecFx32 prev;
            VecFx32 s;
            VecFx32 r;
            VecFx32 d;
            VecSet_0202ab14((s32 *)&prev, pp->x << 12, pp->y << 12, pp->z << 12);
            VSub_0202ab14((s32 *)&d, (s32 *)&o->pos, (s32 *)&prev);
            Div_0202ab14((s32 *)&r, (s32 *)&d, k);
            Add_0202ab14((s32 *)&s, (s32 *)&prev, (s32 *)&r);
            GhostNode *p = &o->trail[0].pts[o->trail[0].n];
            p->x = s.x >> 12;
            p->y = s.y >> 12;
            p->z = s.z >> 12;
        } else {
            GhostNode *p = &o->trail[0].pts[o->trail[0].n];
            p->x = o->pos.x >> 12;
            p->y = o->pos.y >> 12;
            p->z = o->pos.z >> 12;
        }
        {
            VecFx32 v;
            Copy_0202ab14(&v, &GetSub_0202ab14(o)->vel);
            VEC_Normalize(&v, &v);
            {
                s32 z = v.z;
                GhostNode *p = &o->trail[0].pts[o->trail[0].n];
                p->dirX = v.x >> 6;
                p->dirZ = z >> 6;
            }
            o->trail[0].n++;
            {
                GhostNode *tp = o->trail[0].pts;
                s32 tn = o->trail[0].n;
                o->trail[0].pts = o->trail[1].pts;
                o->trail[1].pts = tp;
                o->trail[0].n = o->trail[1].n;
                o->trail[1].n = tn;
            }
        }
        o->bc25 = 1;
        if (o->bc3c == 0) {
            Spark_0202ab14 *sp;
            o->bc3c = 1;
            sp = o->fbdc;
            o->fbdc = o->fbe0;
            o->fbe0 = sp;
            o->fbdc->on = 1;
            o->fbe0->on = 0;
        }
    }
    if (o->bc24 != 0) {
        o->bc25 = 1;
    }
    o->trail[0].n = 0;
    if (NetManager_GetRemoteLinkType((u8 *)(*(void * *)data_027e018c))) {
        o->fa9c = *(vu32 *)DSSHARED(0x02fffc3c);
    }
    o->fa98 = 0;
    o->fab0 = 0;
    o->fab4 = 0;
    o->fac0 = o->fac0 + 1;
    if ((*(G64_0202ab14 * *)&gGameData)->rec.lim != 0 && o->fac0 >= (*(G64_0202ab14 * *)&gGameData)->rec.lim) {
        Racer_FinishRace((Racer *)o, 1, FALSE);
    }
    if (o->f834 == 0 && (u32)(o->f814 - 1) <= 1) {
        if (++o->f9b8 == 3) {
            SaveData_UnlockChallenge((SaveData *)(*(G64_0202ab14 * *)&gGameData)->f174, 0x1e);
        }
    } else {
        o->f9b8 = 0;
    }
}

#pragma thumb reset
#pragma optimization_level reset

#pragma thumb on

s32 Racer_GetCompletedLaps(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xac4) != 1) {
        return (*(u32 *)((u8 *)p0 + 0xac0) - 0x1);
    }
    return *(u32 *)((u8 *)p0 + 0xac0);
}

s32 Racer_GetPathDistance(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xb50);
    if (t0 == 0) {
        return *(u32 *)((u8 *)*(u32 *)((u8 *)&gTrack) + 0x2720);
    }
    return *(u32 *)((u8 *)(*(u32 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gTrack) + 0x2658) + (t0 << 5)) + 0x1c);
}

static inline u8 Done_0202ae9c(Racer *o) {
    if (o->isEliminated != 0) return o->isEliminated;
    if (o->isDisconnected != 0) return TRUE;
    if (o->controllerType == 2) {
        o->isDisconnected = NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), o->netPlayer) == FALSE;
        return o->isDisconnected;
    }
    return FALSE;
}

static inline s32 Lap_0202ae9c(Racer *o) {
    return o->lapDirection != 1 ? o->completedLaps - 1 : o->completedLaps;
}

static inline s32 Prog_0202ae9c(Racer *o) {
    if (o->pathNode == 0) return gTrack->length;
    return gTrack->path->nodes[o->pathNode].distance;
}

BOOL Racer_IsAheadOnTrack(Racer *a, Racer *b) {
    u8 da = Done_0202ae9c(a);
    u8 db = Done_0202ae9c(b);
    if (da && db) {
        if ((u32)a->raceTime > (u32)b->raceTime) return TRUE;
        if ((u32)a->raceTime < (u32)b->raceTime) return FALSE;
        return a > b;
    }
    if (da) return FALSE;
    if (db) return TRUE;
    if (a->isFinished && b->isFinished) {
        { s32 la = Lap_0202ae9c(a); s32 lb = Lap_0202ae9c(b); if (la > lb) return TRUE; }
        { s32 la = Lap_0202ae9c(a); s32 lb = Lap_0202ae9c(b); if (la < lb) return FALSE; }
        if ((u32)a->raceTime < (u32)b->raceTime) return TRUE;
        if ((u32)a->raceTime > (u32)b->raceTime) return FALSE;
        return a > b;
    }
    if (a->isFinished) return TRUE;
    if (b->isFinished) return FALSE;
    { s32 la = Lap_0202ae9c(a); s32 lb = Lap_0202ae9c(b); if (la > lb) return TRUE; }
    { s32 la = Lap_0202ae9c(a); s32 lb = Lap_0202ae9c(b); if (la < lb) return FALSE; }
    if (Prog_0202ae9c(a) > Prog_0202ae9c(b)) return TRUE;
    if (Prog_0202ae9c(a) < Prog_0202ae9c(b)) return FALSE;
    if (a->pathFraction > b->pathFraction) return TRUE;
    if (a->pathFraction < b->pathFraction) return FALSE;
    return a > b;
}

static inline u8 Done_0202b0fc(Racer *o) {
    if (o->isEliminated != 0) return o->isEliminated;
    if (o->isDisconnected != 0) return TRUE;
    if (o->controllerType == 2) {
        o->isDisconnected = NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), (u32)o->netPlayer) == FALSE;
        return *(volatile u8 *)&o->isDisconnected;
    }
    return FALSE;
}

static inline s32 Lap_0202b0fc(Racer *o) {
    return o->lapDirection != 1 ? o->completedLaps - 1 : o->completedLaps;
}

static inline s32 Prog_0202b0fc(Racer *o) {
    if (o->pathNode == 0) return gTrack->length;
    return gTrack->path->nodes[o->pathNode].distance;
}

BOOL Racer_IsAheadOf(Racer *a, Racer *b) {
    u8 fa;
    u8 fb;
    u8 da;
    u8 db;
    switch ((*(UnkG64_0202b0fc * *)&gGameData)->fb08) {
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    default:
        return Racer_IsAheadOnTrack(a, b);
    }
    da = Done_0202b0fc(a);
    db = Done_0202b0fc(b);
    fa = a->isFinished;
    fb = b->isFinished;
    if (da && db) {
        switch ((*(UnkG64_0202b0fc * *)&gGameData)->fb08) {
        case 0: case 1: case 2: case 4: case 5: case 6: case 7: case 8: case 9: case 11: case 12: case 15:
            break;
        case 3:
        case 10:
        case 13:
        case 14:
            if ((u32)a->raceTime > (u32)b->raceTime) return TRUE;
            if ((u32)a->raceTime < (u32)b->raceTime) return FALSE;
            break;
        }
        goto common;
    }
    if (da) return FALSE;
    if (db) return TRUE;
    if (fa && fb) {
        { s32 la = Lap_0202b0fc(a); s32 lb = Lap_0202b0fc(b); if (la > lb) return TRUE; }
        { s32 la = Lap_0202b0fc(a); s32 lb = Lap_0202b0fc(b); if (la < lb) return FALSE; }
        if ((u32)a->raceTime < (u32)b->raceTime) return TRUE;
        if ((u32)a->raceTime > (u32)b->raceTime) return FALSE;
        return (u32)a->netPlayer > (u32)b->netPlayer;
    }
    if (fa) return TRUE;
    if (fb) return FALSE;
common:
    switch ((*(UnkG64_0202b0fc * *)&gGameData)->fb08) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 11: case 12: case 13: case 15:
        break;
    case 10:
    case 14:
        if (a->health > b->health) return TRUE;
        if (a->health < b->health) return FALSE;
        break;
    }
    { s32 la = Lap_0202b0fc(a); s32 lb = Lap_0202b0fc(b); if (la > lb) return TRUE; }
    { s32 la = Lap_0202b0fc(a); s32 lb = Lap_0202b0fc(b); if (la < lb) return FALSE; }
    if (Prog_0202b0fc(a) > Prog_0202b0fc(b)) return TRUE;
    if (Prog_0202b0fc(a) < Prog_0202b0fc(b)) return FALSE;
    if (a->pathFraction > b->pathFraction) return TRUE;
    if (a->pathFraction < b->pathFraction) return FALSE;
    return (u32)a->netPlayer > (u32)b->netPlayer;
}
#pragma thumb reset

struct Save_0202b428_Racer_FinishRace;

struct Save_0202b428_Racer_FinishRace {
    u8 pad0[0xba];
    u16 fba;
    u8 padbc[0xbe - 0xbc];
    u16 fbe;
    u8 padc0[0xc6 - 0xc0];
    u16 fc6;
    u16 fc8;
    u16 fca;
    u16 fcc;

    s32 Total() { return fc6 + fc8 + fca + fcc; }
    void Check() { if (Total() >= 100) SaveData_UnlockChallenge((SaveData *)this, 0x29); }
    void AddA() { SaveData_IncrementU16((s32)this, (u8 *)&fc6); Check(); }
    void AddB() { SaveData_IncrementU16((s32)this, (u8 *)&fc8); Check(); }
    void AddC() { SaveData_IncrementU16((s32)this, (u8 *)&fca); Check(); }
    void AddD() { SaveData_IncrementU16((s32)this, (u8 *)&fcc); Check(); }
    void AddE() { SaveData_IncrementU16((s32)this, (u8 *)&fbe); }
    void AddF() { SaveData_IncrementU16((s32)this, (u8 *)&fba); }
};

struct G64_0202b428 {
    u8 pad0[0x174];
    Save_0202b428_Racer_FinishRace save;
    u8 pad242[0xb08 - 0x174 - sizeof(Save_0202b428_Racer_FinishRace)];
    s32 fb08;
    u8 padb0c[0xbd8 - 0xb0c];
    u32 fbd8;
    BOOL IsTA()
    {
        switch (fb08) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 16:
            return FALSE;
        case 12: case 13: case 14: case 15:
            return TRUE;
        }
        return FALSE;
    }
};

#pragma optimization_level 3
#pragma thumb on

void Racer_FinishRace(Racer *obj, u8 a1, BOOL a2)
{
    PLAYER_SCOPE(obj);
    u32 n;
    u32 v;
    s32 i;
    s32 j;

    if (a2 == 0 && obj->controllerType == 2) {
        return;
    }
    n = ResultList_GetNetPlayer((u8 *)RaceResults_GetCurrent((s32)gRaceResults), 0);
    if ((*(G64_0202b428 * *)&gGameData)->IsTA()) {
        Racer *p = Race_FindRacerByNetPlayer(gRace, n);
        if (p != NULL) {
            n = p->gridIndex;
        } else {
            n = 0;
        }
    }
    if (obj->gridIndex < n) {
        v = obj->gridIndex + 1;
    } else if (n == obj->gridIndex) {
        v = 0;
    } else {
        v = obj->gridIndex;
    }
    ResultList_SetFinished((u8 *)RaceResults_GetCurrent((s32)gRaceResults), v, a1);
    if (obj->controllerType == 0) {
        switch ((*(G64_0202b428 * *)&gGameData)->fb08) {
        case 0:
        case 12:
        case 15:
            (*(G64_0202b428 * *)&gGameData)->save.AddA();
            break;
        case 1:
            (*(G64_0202b428 * *)&gGameData)->save.AddB();
            break;
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            (*(G64_0202b428 * *)&gGameData)->save.AddC();
            break;
        case 13:
        case 14:
            (*(G64_0202b428 * *)&gGameData)->save.AddD();
            break;
        case 16:
            break;
        }
        if (((*(G64_0202b428 * *)&gGameData)->fb08 == 0 || (*(G64_0202b428 * *)&gGameData)->fb08 == 12) && obj->racePosition == 1 && obj->character == 1) {
            if ((*(Tab_0202b428 * *)&gTrackTable)->tab[(*(Tab_0202b428 * *)&gTrackTable)->cur].f18 == 4 && (*(Tab_0202b428 * *)&gTrackTable)->tab[(*(Tab_0202b428 * *)&gTrackTable)->cur].f1c == 0 && obj->bumperHits >= 4) {
                SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x2b);
            }
        }
        if (obj->racePosition == 1) {
            if ((*(G64_0202b428 * *)&gGameData)->fb08 == 12 || (*(G64_0202b428 * *)&gGameData)->fb08 == 14 || (*(G64_0202b428 * *)&gGameData)->fb08 == 13) {
                if (gRaceResults->isWfcMode != 0) {
                    SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x13);
                }
                (*(G64_0202b428 * *)&gGameData)->save.AddE();
            }
        }
        if (obj->racePosition == 1 && obj->ledLastTwoLaps != 0) {
            if ((*(G64_0202b428 * *)&gGameData)->fb08 == 0 || (*(G64_0202b428 * *)&gGameData)->fb08 == 12 || (*(G64_0202b428 * *)&gGameData)->fb08 == 2) {
                SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x27);
            }
        }
        if (obj->racePosition == 1 && gRace->modeId == 0) {
            (*(G64_0202b428 * *)&gGameData)->save.AddF();
            if (obj->wasLastAfterLap1 != 0) {
                SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x26);
            }
            if (obj->allStarTimer > 0) {
                SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x25);
            }
            if (obj->isReversing != 0) {
                SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x24);
            }
        }
        if ((u32)gRace->modeId <= 1) {
            if (obj->hasCollided == 0) {
                SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x28);
            }
            if (obj->character == 14) {
                if ((*(Tab_0202b428 * *)&gTrackTable)->tab[(*(Tab_0202b428 * *)&gTrackTable)->cur].f18 == 2 && (*(Tab_0202b428 * *)&gTrackTable)->tab[(*(Tab_0202b428 * *)&gTrackTable)->cur].f1c == 1 && obj->hasFallen == 0) {
                    SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x2d);
                }
            }
        }
        if (gRace->modeId == 15 || gRace->modeId == 12 || (u32)gRace->modeId <= 1) {
            SaveData_SetRacerPlayed((s32)&(*(G64_0202b428 * *)&gGameData)->save, obj->character);
            for (i = 0; i < 20; i++) {
                if (!SaveData_IsRacerPlayed((u8 *)&(*(G64_0202b428 * *)&gGameData)->save, i)) {
                    break;
                }
            }
            for (j = 0; j < 20; j++) {
                SaveData_IsRacerPlayed((u8 *)&(*(G64_0202b428 * *)&gGameData)->save, j);
            }
            if (i == 20) {
                SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x18);
            }
        }
        if ((u32)gRace->modeId <= 1) {
            SaveData_SetTrackPlayed((s32)&(*(G64_0202b428 * *)&gGameData)->save, (*(G64_0202b428 * *)&gGameData)->fbd8);
            for (i = 0; i < (*(Tab_0202b428 * *)&gTrackTable)->count; i++) {
                if (!SaveData_IsTrackPlayed((u8 *)&(*(G64_0202b428 * *)&gGameData)->save, i)) {
                    break;
                }
            }
            if (i == 24) {
                SaveData_UnlockChallenge((SaveData *)&(*(G64_0202b428 * *)&gGameData)->save, 0x19);
            }
        }
    }
    {
        CameraManager *p = gRace->cameras;
        if (p->target == (Entity *)obj) {
            CameraManager_ResetCurrent((u8 *)p);
        }
    }
    obj->isFinished = 1;
    obj->hasPassed = a1;
}
#pragma thumb reset
#pragma optimization_level reset

#pragma thumb on

s32 Racer_IsCameraTarget(s32 p0) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x48) + 0x24) == (s32)p0) {
        return 1;
    }
#ifdef PLATFORM_DC
    return LocalSplit_IsViewed((const void *)p0);
#else
    return 0;
#endif
}

void Racer_unk_0202b8a8(void) {
}

#pragma thumb reset

struct Unk0202b8ac_V {
    fx32 x, y, z;
    Unk0202b8ac_V() {}
    Unk0202b8ac_V(const Unk0202b8ac_V &o) : x(o.x), y(o.y), z(o.z) {}
    Unk0202b8ac_V &operator=(const Unk0202b8ac_V &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

typedef struct {
    Unk0202b8ac_M33 r;
    Unk0202b8ac_V t;
} Unk0202b8ac_M43_Racer_AnimateModelPart;

typedef struct {
    u8 pad0[0x4c];
    u16 f4c;
    u16 f4e;
    Unk0202b8ac_V f50;
} Unk0202b8ac_Node2_Racer_AnimateModelPart;

typedef struct {
    u8 pad0[4];
    Unk0202b8ac_V pos;          /* 0x04 */
    Unk0202b8ac_M33 rot;        /* 0x10 */
    Unk0202b8ac_V scl;          /* 0x34 */
    Unk0202b8ac_Node2_Racer_AnimateModelPart *f40;     /* 0x40 */
    u8 pad44[5];
    u8 f49;             /* 0x49 */
} Unk0202b8ac_Obj_Racer_AnimateModelPart;

struct Unk0202b8ac_Kart_Racer_AnimateModelPart {
    u8 pad0[0x40];
    RacerFinishState *f40;          /* 0x040 */
    u8 pad44[0x74c - 0x44];
    u32 h74c;               /* 0x74c */
    u32 h750;               /* 0x750 */
    u32 h754;               /* 0x754 */
    u32 h758;               /* 0x758 */
    u32 h75c;               /* 0x75c */
    u8 pad760[0x770 - 0x760];
    Unk0202b8ac_Obj_Racer_AnimateModelPart *f770;          /* 0x770 */
    Unk0202b8ac_Obj_Racer_AnimateModelPart *f774[2];       /* 0x774 */
    Unk0202b8ac_V f77c;             /* 0x77c */
    Unk0202b8ac_V f788;             /* 0x788 */
    u16 f794;               /* 0x794 */
    u16 f796;               /* 0x796 */
    s32 f798;               /* 0x798 */
    u8 pad79c[4];
    Unk0202b8ac_Obj_Racer_AnimateModelPart *f7a0;          /* 0x7a0 */
    u16 f7a4;               /* 0x7a4 */
    u8 pad7a6[0x834 - 0x7a6];
    s32 f834;               /* 0x834 */
    u8 pad838[4];
    u8 pad83c[0x8c8 - 0x83c];
    fx32 f8c8;              /* 0x8c8 */
    u8 pad8cc[0x900 - 0x8cc];
    fx32 f900;              /* 0x900 */
};

static inline fx32 FxMul_0202b8ac(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline u16 RadToIdx_0202b8ac(fx32 r)
{
    return (u16)(((s64)r * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
}

static inline void Rot_0202b8ac(Unk0202b8ac_M33 *mm, u16 x, u16 y, u16 z)
{
    s32 *m = mm->m;
    /* negated in place before the table lookups, as in the original order */
    x = (u16)-x;
    z = (u16)-z;
    s32 cA = FX_SinCosTable_[(x >> 4) * 2 + 1];
    s32 sA = FX_SinCosTable_[(x >> 4) * 2];
    s32 cB = FX_SinCosTable_[(y >> 4) * 2 + 1];
    s32 sB = FX_SinCosTable_[(y >> 4) * 2];
    s32 cC = FX_SinCosTable_[(z >> 4) * 2 + 1];
    s32 sC = FX_SinCosTable_[(z >> 4) * 2];
    s32 t0 = (cA * sB) >> 12;
    s32 t1 = (sA * sB) >> 12;
    m[0] = (cB * cC) >> 12;
    m[1] = (-cB * sC) >> 12;
    m[2] = -sB;
    m[3] = (-t1 * cC + cA * sC) >> 12;
    m[4] = (t1 * sC + cA * cC) >> 12;
    m[5] = (-sA * cB) >> 12;
    m[6] = (t0 * cC + sA * sC) >> 12;
    m[7] = (-t0 * sC + sA * cC) >> 12;
    m[8] = (cA * cB) >> 12;
}

static inline void Scale_0202b8ac(fx32 *o, const Unk0202b8ac_V *v, fx32 s)
{
    fx32 rz = FxMul_0202b8ac(v->z, s);
    fx32 ry = FxMul_0202b8ac(v->y, s);
    fx32 rx = FxMul_0202b8ac(v->x, s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void SetScl_0202b8ac(Unk0202b8ac_Node2_Racer_AnimateModelPart *n, u16 a, u16 b, Unk0202b8ac_V v)
{
    n->f4c = a;
    n->f4e = b;
    n->f50 = *(Unk0202b8ac_V *)(fx32 *)&v; /* the cast keeps the by-value copy in memory */
}

static inline void SetS_0202b8ac(Unk0202b8ac_Obj_Racer_AnimateModelPart *o, const Unk0202b8ac_V &v)
{
    o->scl.x = v.x;
    o->scl.y = v.y;
    o->scl.z = v.z;
}

static inline void Add_0202b8ac(const fx32 *a, const fx32 *b, fx32 *o)
{
    fx32 z = a[2] + b[2];
    fx32 y = a[1] + b[1];
    fx32 x = a[0] + b[0];
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void MulAdd_0202b8ac(Unk0202b8ac_Kart_Racer_AnimateModelPart *p, const Unk0202b8ac_V *pos, fx32 off, fx32 *o)
{
    Unk0202b8ac_M43_Racer_AnimateModelPart *mt = (*(Unk0202b8ac_M43_Racer_AnimateModelPart * *)&p->f40->counters[2]);
    const Unk0202b8ac_V *row = (const Unk0202b8ac_V *)&mt->r.m[3];
    fx32 k = pos->y + off;
    Unk0202b8ac_V c(*row);
    c.x = FxMul_0202b8ac(c.x, k);
    c.y = FxMul_0202b8ac(c.y, k);
    c.z = FxMul_0202b8ac(c.z, k);
    Add_0202b8ac((fx32 *)(*(Unk0202b8ac_V * *)&p->f40->counters[1]), (fx32 *)&c, o);
}

#pragma thumb on

void Racer_AnimateModelPart(Unk0202b8ac_Kart_Racer_AnimateModelPart *p, Unk0202b8ac_Hash h, const Unk0202b8ac_V *pos, s32 unused, u16 *rx, u16 *ry, u16 *rz)
{
    Unk0202b8ac_V v;
    Unk0202b8ac_M33 m;
    Unk0202b8ac_V s;
    Unk0202b8ac_V w;
    Unk0202b8ac_V off;
    Unk0202b8ac_V r770;
    Unk0202b8ac_V r7a0;
    Unk0202b8ac_V s7a0;
    Unk0202b8ac_V u;
    Unk0202b8ac_V t;
    Unk0202b8ac_V r;
    Unk0202b8ac_V dd;
    s32 i;

    if (h.v == p->h750 || h.v == p->h74c) {
        *ry += RadToIdx_0202b8ac(FX_Mul(p->f8c8, (*(Unk0202b8ac_Prm *)data_02105dd0).f4c));
        *rx += RadToIdx_0202b8ac(p->f900);
    } else if (h.v == p->h754) {
        *rx += RadToIdx_0202b8ac(p->f900);
    } else if (h.v == p->h758) {
        *rz += RadToIdx_0202b8ac(p->f900);
    }
    if (h.v != p->h75c && p->f40->passed <= 0) {
        return;
    }
    p->f798 = 2;
    if (p->f77c.x > 0x100) {
        Rot_0202b8ac(&m, *rx, *ry, *rz);
        Mtx33_Mul((const Mtx33_01ffeb98 *)&m, (const Mtx33_01ffeb98 *)(*(Unk0202b8ac_M43_Racer_AnimateModelPart * *)&p->f40->counters[2]), (Mtx33_01ffeb98 *)&m);
        MTX_MultVec33((const VecFx32 *)pos, (const fx32 *)(*(Unk0202b8ac_M43_Racer_AnimateModelPart * *)&p->f40->counters[2]), (VecFx32 *)&v);
        Scale_0202b8ac((fx32 *)&s, (Unk0202b8ac_V *)&m.m[6], (*(Unk0202b8ac_Prm *)data_02105dd0).f34);
        for (i = 0; i < 2; i++) {
            if (p->f774[i] != 0) {
                off.x = p->f788.x;
                off.y = p->f788.y;
                off.z = p->f788.z;
                if (i > 0) {
                    off.x = -off.x;
                }
                MTX_MultVec33((const VecFx32 *)&off, (const fx32 *)&m, (VecFx32 *)&w);
                Add_0202b8ac((fx32 *)(*(Unk0202b8ac_V * *)&p->f40->counters[1]), (fx32 *)&w, (fx32 *)&t);
                Add_0202b8ac((fx32 *)&t, (fx32 *)&v, (fx32 *)&u);
                p->f774[i]->pos = u;
                p->f774[i]->rot = m;
                if (p->f834 != 0) {
                    fx32 d = FX_Mul(p->f40->counters[11], (*(Unk0202b8ac_Prm *)data_02105dd0).f20);
                    dd.x = d;
                    dd.y = d;
                    dd.z = d;
                    Add_0202b8ac((fx32 *)&p->f77c, (fx32 *)&dd, (fx32 *)&r);
                    SetS_0202b8ac(p->f774[i], r);
                } else {
                    SetS_0202b8ac(p->f774[i], p->f77c);
                }
                SetScl_0202b8ac(p->f774[i]->f40, p->f796, p->f794, s);
            }
        }
    }
    if (p->f770->f49 != 0) {
        MulAdd_0202b8ac(p, pos, 0x5000, (fx32 *)&r770);
        p->f770->pos = r770;
        p->f770->rot = (*(Unk0202b8ac_M43_Racer_AnimateModelPart * *)&p->f40->counters[2])->r;
    }
    if (p->f7a0->f49 != 0) {
        MulAdd_0202b8ac(p, pos, 0xf000, (fx32 *)&r7a0);
        p->f7a0->pos = r7a0;
        p->f7a0->rot = (*(Unk0202b8ac_M43_Racer_AnimateModelPart * *)&p->f40->counters[2])->r;
        Scale_0202b8ac((fx32 *)&s7a0,(Unk0202b8ac_V *)&(*(Unk0202b8ac_M43_Racer_AnimateModelPart * *)&p->f40->counters[2])->r.m[6], (*(Unk0202b8ac_Prm2 *)&data_02105d50).f14);
        SetScl_0202b8ac(p->f7a0->f40, 0x7fff, p->f7a4, s7a0);
    }
}

void Racer_AnimateEggPart(Racer *p, NameHash h, s32 a2, s32 a3, u16 *out)
{
    if (!(sEggPartHashGuard & 1)) {
        sEggPartHash.hash = NameHash_FromString(&sEggPartHash, (const s8 *)data_0210678c);
        sEggPartHashGuard |= 1;
    }
    if (h.hash == sEggPartHash.hash)
        *out += (u16)(((s64)p->wheelAngle * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
}

#pragma thumb reset

static inline fx32 FxMul_0202bed8(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void SetV_0202bed8(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void FromS16_0202bed8(s32 *v, const s16 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void FromS32_0202bed8(s32 *v, const s32 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void Scale_0202bed8(s32 *out, const VecFx32 *v, fx32 s)
{
    fx32 z = FxMul_0202bed8(v->z, s);
    fx32 y = FxMul_0202bed8(v->y, s);
    fx32 x = FxMul_0202bed8(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0202bed8(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void NodePos_0202bed8(s32 *o, const Node_0202bed8 *n)
{
    SetV_0202bed8(o, n->pos[0] << 12, n->pos[1] << 12, n->pos[2] << 12);
}

static inline void NodeDir_0202bed8(VecFx32 *o, const Node_0202bed8 *n)
{
    SetV_0202bed8((s32 *)o, (n->dx << 6) + 0x1f, 0, (n->dz << 6) + 0x1f);
    o->y = FX_Sqrt(-FX_Mul(o->x, o->x) - FX_Mul(o->z, o->z));
}

static inline fx32 Sum_0202bed8(fx32 a, fx32 b, fx32 d, fx32 e)
{
    a += b;
    a += d;
    a += e;
    return a;
}

/* Cubic through p1..p2 (p0/p3 are the outer control points), t in [0, 1). */
static inline void Spline_0202bed8(VecFx32 *o, const VecFx32 *p0, const VecFx32 *p1, const VecFx32 *p2, const VecFx32 *p3, fx32 t)
{
    fx32 sq = FX_Mul(t, t);
    fx32 h = FX_Mul(FX_Mul(t, 0x800), 0x1000 - t);
    fx32 c = FX_Mul(t, h);
    fx32 k = FX_Mul(c, 0x3000);
    k += sq;
    sq = k;
    k = (*(Cfg1_0202bed8 *)&data_02105d50).f20 - sq; /* reusing k (not a new local) fixes its stack slot */
    o->x = Sum_0202bed8(FX_Mul(c - h, p0->x), FX_Mul(k, p1->x), FX_Mul(sq + h, p2->x), FX_Mul(-c, p3->x));
    o->y = Sum_0202bed8(FX_Mul(c - h, p0->y), FX_Mul(k, p1->y), FX_Mul(sq + h, p2->y), FX_Mul(-c, p3->y));
    o->z = Sum_0202bed8(FX_Mul(c - h, p0->z), FX_Mul(k, p1->z), FX_Mul(sq + h, p2->z), FX_Mul(-c, p3->z));
}

static inline void Ortho_0202bed8(Mtx_0202bed8 *m, VecFx32 *a, VecFx32 *b, VecFx32 *t1, VecFx32 *t2)
{
    FromS32_0202bed8((s32 *)t1, (s32 *)(VecFx32 *)((u32)&m->r[1]));
    VEC_Normalize(t1, t1);
    FromS32_0202bed8((s32 *)a, (s32 *)t1);
    FromS32_0202bed8((s32 *)t2, (s32 *)(VecFx32 *)((u32)&m->r[2]));
    VEC_Normalize(t2, t2);
    FromS32_0202bed8((s32 *)b, (s32 *)t2);
    VEC_CrossProduct(a, b, &m->r[0]);
    VEC_Normalize(&m->r[0], &m->r[0]);
    VEC_CrossProduct(&m->r[0], a, &m->r[2]);
    VEC_Normalize(&m->r[2], &m->r[2]);
    m->r[1].x = a->x;
    m->r[1].y = a->y;
    m->r[1].z = a->z;
}

static inline void Cpy_0202bed8(VecFx32 *d, const VecFx32 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

#pragma thumb on

void Racer_UpdateGhost(Cam_0202bed8 *p)
{
    VecFx32 pos;
    VecFx32 up;
    VecFx32 nrm;
    VecFx32 side;
    VecFx32 p0, p1, p2, p3;
    VecFx32 s1, d1, s2, d2;
    VecFx32 tmp;
    VecFx32 add;
    VecFx32 v;
    VecFx32 t2, t1, b, a;
    s32 i;

    if (Race_IsBeforeStart(gRace) != 0 || p->fbdc[0] == 0) {
        return;
    }
    if (p->fc24 != 0 && (p->fa98 & 0x1f) == 0) {
        if (p->fbe8 == 0x1f3) {
            p->fc24 = 0;
        }
        {
            Mtx_0202bed8 *m = &p->mtx;
            FromS32_0202bed8((s32 *)&v, (s32 *)(VecFx32 *)((u32)&m->r[2]));
        }
        VEC_Normalize(&v, &v);
        {
            fx32 vx = v.x;
            fx32 vz = v.z;
            Node_0202bed8 *r = &p->fbe4[p->fbe8];
            r->pos[0] = p->pos.x >> 12;
            r->pos[1] = p->pos.y >> 12;
            r->pos[2] = p->pos.z >> 12;
            r = &p->fbe4[p->fbe8];
            r->dx = vx >> 6;
            r->dz = vz >> 6;
        }
        p->fbe8++;
    }
    if (p->fc25 != 0) {
        fx32 t = ((fx32 (*)(fx32, fx32))FX_Div)(p->fa98 << 12, 0x20000);
        s32 i1 = t >> 12;
        s32 i2 = i1 + 1;
        s32 i3 = i2 + 1;
        s32 i0 = i1 - 1;
        s32 n = p->fbf0;
        if (i3 < n && p->facc == 0) {
            fx32 frac;
            s32 idx;
            if (i1 >= n) {
                i1 = n - 1;
            }
            if (i2 >= n) {
                i2 = n - 1;
            }
            if (i0 >= n) {
                i0 = n - 1;
            }
            if (i0 < 0) {
                i0 = 0;
            }
            frac = t & 0xfff;
            NodePos_0202bed8((s32 *)&p3, &p->fbec[i3]);
            NodePos_0202bed8((s32 *)&p2, &p->fbec[i2]);
            NodePos_0202bed8((s32 *)&p1, &p->fbec[i1]);
            NodePos_0202bed8((s32 *)&p0, &p->fbec[i0]);
            Spline_0202bed8(&pos, &p0, &p1, &p2, &p3, frac);

            NodeDir_0202bed8(&d2, &p->fbec[i2]);
            Scale_0202bed8((s32 *)&s2, &d2, frac);
            NodeDir_0202bed8(&d1, &p->fbec[i1]);
            Scale_0202bed8((s32 *)&s1, &d1, (int)0x1000 - (int)frac); /* int, not s32: keeps it from sharing Spline's 1 - t */
            Add_0202bed8((s32 *)&up, &s1, &s2);
            VEC_Normalize(&up, &up);

            idx = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)&pos);
            if (idx >= 0) {
                FromS16_0202bed8((s32 *)&tmp, gTrack->path->nodes[idx].up);
                Cpy_0202bed8(&nrm, &tmp);
            } else {
                SetV_0202bed8((s32 *)&nrm, 0, 0x1000, 0);
            }
            p->fc40.x = FxMul_0202bed8(p->fc40.x, (*(Cfg1_0202bed8 *)&data_02105d50).f68);
            p->fc40.y = FxMul_0202bed8(p->fc40.y, (*(Cfg1_0202bed8 *)&data_02105d50).f68);
            p->fc40.z = FxMul_0202bed8(p->fc40.z, (*(Cfg1_0202bed8 *)&data_02105d50).f68);
            Scale_0202bed8((s32 *)&add, &nrm, (*(Cfg2_0202bed8 *)&data_02105ed0).f34);
            p->fc40.x += add.x;
            p->fc40.y += add.y;
            p->fc40.z += add.z;
            VEC_CrossProduct(&up, &p->fc40, &side);
            Cpy_0202bed8(&p->fc00.r[0], &side);
            Cpy_0202bed8(&p->fc00.r[1], &p->fc40);
            Cpy_0202bed8(&p->fc00.r[2], &up);
            Ortho_0202bed8(&p->fc00, &a, &b, &t1, &t2);
            Cpy_0202bed8(&p->fbf4, &pos);
            p->fbdc[0]->unk_4 = p->fbdc[0]->unk_4 == 0;
        } else {
            p->fbdc[0]->unk_4 = 0;
            p->fc25 = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        s32 j = i;
        if (p->fc3c) {
            j = 1 - i;
        }
        *p->fc28[i] = p->fbdc[j]->unk_4;
    }
}

s32 Racer_GetGhostData(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xbf0) != 0) {
        return *(u32 *)((u8 *)p0 + 0xbec);
    }
    return 0;
}

s32 Racer_GetGhostDataSize(s32 p0) {
    return (*(u32 *)((u8 *)p0 + 0xbf0) << 3);
}

void Racer_SetMinimapType(s32 p0, s32 p1) {
    Minimap_RemoveItem((Minimap *)*(u32 *)((u8 *)&gMinimap), (MinimapItem *)((u8 *)p0 + 0x7e8));
    *(u32 *)((u8 *)p0 + 0x7ec) = p1;
    Minimap_AddItem((u8 *)*(u32 *)((u8 *)&gMinimap), ((u8 *)p0 + 0x7e8));
}

s32 Racer_IsDisconnected(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0xba5) != 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0x834) == 2) {
        s32 t0 = NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
        s32 t1 = NetSession_IsPlayerActive(t0, *(u32 *)((u8 *)p0 + 0xba0));
        s32 v2 = 1;
        if (t1 != 0) {
            v2 = 0;
        }
        *(u8 *)((u8 *)p0 + 0xba5) = v2;
        return *(u8 *)((u8 *)p0 + 0xba5);
    }
    return 0;
}

#pragma thumb reset

struct VObj_0202c5c4 {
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
    virtual void v14(BOOL on);
};

struct UnkStruct_0202c5c4_Racer_OnDisconnected {
    u8 pad0[0x7a8];
    VObj_0202c5c4 *f7a8;
    VObj_0202c5c4 *f7ac;
    VObj_0202c5c4 *f7b0;
    u8 pad7b4[0x7e8 - 0x7b4];
    u8 f7e8;
    u8 pad7e9[0x810 - 0x7e9];
    u8 f810;
    u8 pad811[0x8fc - 0x811];
    s32 f8fc;
    u8 pad900[0x975 - 0x900];
    u8 f975;
    u8 pad976[0xba5 - 0x976];
    u8 fba5;
};

#pragma thumb on

static inline void SetMode_0202c5c4(UnkStruct_0202c5c4_Racer_OnDisconnected *p, s32 m)
{
    if (p->f8fc != m) {
        p->f8fc = m;
        if (p->f7a8 != 0)
            p->f7a8->v14(m == 1);
        if (p->f7a8 != 0)
            p->f7ac->v14(m == 2);
        if (p->f7a8 != 0)
            p->f7b0->v14(m == 3);
        Racer_UpdateHealthProps((Obj_0202d830 *)p);
    }
}

extern "C" void Racer_OnDisconnected(UnkStruct_0202c5c4_Racer_OnDisconnected *p)
{
    p->fba5 = 1;
    if (p->f975 != 0)
        return;
    p->f975 = 1;
    {
        s32 m = 0;
        p->f7e8 = 0;
        if (p->f975)
            m = 0;
        SetMode_0202c5c4(p, m);
    }
    p->f810 = 0;
}

#pragma thumb reset

static inline s32 Abs_0202c660(s32 v) { return v < 0 ? -v : v; }
#define MAX_0202c660(a, b) ((a) >= (b) ? (a) : (b))

static inline void VecSet_0202c660(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void VSub_0202c660(const VecFx32 *a, const VecFx32 *b, s32 *out)
{
    VecSet_0202c660(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void Copy_0202c660(s32 *d, const s32 *a)
{
    d[0] = a[0];
    d[1] = a[1];
    d[2] = a[2];
}

static inline BOOL Busy_0202c660(Racer *r)
{
    return r->state == 2 || r->state == 1;
}

static inline void Warp_0202c660(Racer *o, VecFx32 *pos, Mtx_0202c660 *m)
{
    o->base.pos.x = pos->x;
    o->base.pos.y = pos->y;
    o->base.pos.z = pos->z;
    (*(Mtx_0202c660 *)&o->leanRot) = *m;
    (*(Mtx_0202c660 *)&o->visualRot) = (*(Mtx_0202c660 *)&o->leanRot);
    (*(Mtx_0202c660 *)&o->base.rot) = (*(Mtx_0202c660 *)&o->visualRot);
    Vehicle_ResetMotion((Vehicle *)o);
}

#pragma thumb on
extern "C" void Racer_ApplyNetState(Racer *r, VecFx32 *a, VecFx32 *b, Mtx_0202c660 *m, State_0202c660 *st, s32 d)
{
    VecFx32 diff;
    Mtx_0202c660 inv;
    Mtx_0202c660 out;
    s32 dx, dy, dz;
    s32 n;

    (void)((*(vu16 *)DSREG(0x04000130) | *(vu16 *)DSSHARED(0x02ffffa8)) ^ 0x2fff);
    dx = Abs_0202c660(a->x - r->base.pos.x);
    dy = Abs_0202c660(a->y - r->base.pos.y);
    dz = Abs_0202c660(a->z - r->base.pos.z);
    if (MAX_0202c660(dx, MAX_0202c660(dy, dz)) > (*(P3_0202c660 *)&data_02105d50).f8) {
        Warp_0202c660(r, b, m);
    }
    { VecFx32 *p = &r->base.bodyPos; VSub_0202c660(a, p, (s32 *)&diff); }
    MTX_Transpose33_((const fx32 *)&(*(Mtx_0202c660 *)&r->base.bodyRot), (fx32 *)&inv);
    Mtx33_Mul((const Mtx33_01ffeb98 *)&inv, (const Mtx33_01ffeb98 *)m, (Mtx33_01ffeb98 *)&out);
    if (st->fl.b1) {
        if (r->useSurfaceGravity == 0) {
            VecFx32 v;
            VecFx32 side;
            VecFx32 up;
            Copy_0202c660((s32 *)&v, &out.m[6]);
            v.y = 0;
            VEC_Normalize(&v, &v);
            VecSet_0202c660((s32 *)&side, v.z, v.y, -v.x);
            VecSet_0202c660((s32 *)&up, 0, 0x1000, 0);
            VecSet_0202c660(&out.m[0], side.x, side.y, side.z);
            VecSet_0202c660(&out.m[3], up.x, up.y, up.z);
            VecSet_0202c660(&out.m[6], v.x, v.y, v.z);
        }
        r->airFrames = 0;
        r->base.onGround = 1;
    }
    r->netVelocity = diff;
    (*(Mtx_0202c660 *)&r->netTurn) = out;
    r->isSliding = st->fl.b0 ? 1 : 0;
    r->driftTime = st->f38.f0;
    r->brake = st->fl.b3 ? 1 : 0;
    if (st->fl.b6) {
        if (!Busy_0202c660(r)) {
            if ((*(P1_0202c660 *)&data_02105ed0).f20) {
                r->boostMeter = r->maxBoost;
            } else if (r->boostMeter < 1) {
                r->boostMeter = 1;
            }
            if (st->fl.b7) {
                r->state = 1;
            } else if (r->state == 1) {
                r->state = 0;
            }
        }
    } else if (Busy_0202c660(r)) {
        r->boostMeter = 0;
        if (r->state == 1) {
            r->state = 0;
        }
    }
    if (st->fl.f13 != 0x3f) {
        if (r->fireDelay > 0) {
            return;
        }
        r->pickupCount = st->fl.f19;
        r->fireHeldFrames = st->fl.f13;
        n = st->fl.f27 + d;
        r->heldPickup = st->fl.f8;
        r->pitchBackInput = st->fl.b5 ? 1 : 0;
        r->netShotAge = n;
        r->netShotPos.x = b->x;
        r->netShotPos.y = b->y;
        r->netShotPos.z = b->z;
        r->netTargets[0] = st->fl.f21;
        r->netTargets[1] = st->fl.f23;
        r->netTargets[2] = st->fl.f25;
        if (Pickup_FiresOnPress(r->heldPickup) || r->allStarTimer > 0) {
            r->fireHeld = 1;
            r->prevFire = 0;
        } else {
            r->fireHeld = 0;
            r->prevFire = 1;
        }
    } else {
        if (st->fl.f8 != r->heldPickup || st->fl.f19 != r->pickupCount) {
            Racer_SetPickup(r, st->fl.f8, 1);
            r->pickupCount = st->fl.f19;
        }
        r->fireHeld = 0;
        r->prevFire = 0;
        r->fireHeldFrames = 0;
    }
}

void Racer_SetTransform(Racer *o, VecFx32 *pos, Mtx_0202c9cc *m)
{
    o->base.pos.x = pos->x;
    o->base.pos.y = pos->y;
    o->base.pos.z = pos->z;
    (*(Mtx_0202c9cc *)&o->leanRot) = *m;
    (*(Mtx_0202c9cc *)&o->visualRot) = (*(Mtx_0202c9cc *)&o->leanRot);
    (*(Mtx_0202c9cc *)&o->base.rot) = (*(Mtx_0202c9cc *)&o->visualRot);
    Vehicle_ResetMotion((Vehicle *)o);
}
#pragma thumb reset

struct Vec_0202ca2c {
    fx32 x, y, z;
    Vec_0202ca2c() {}
    Vec_0202ca2c(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_0202ca2c(const Vec_0202ca2c &o) : x(o.x), y(o.y), z(o.z) {}
};

typedef struct {
    u8 pad0[4];
    Vec_0202ca2c pos;
    Mtx_0202ca2c mtx;
    u8 pad34[0x40 - 0x34];
    Ctl_0202ca2c *ctl;
    u8 pad44[0x120 - 0x44];
    u8 f120;
    u8 pad121[0x724 - 0x121];
    s32 f724;
    s32 f728;
    u8 pad72c[0x764 - 0x72c];
    RacerAnimator *f764;
    u8 pad768[0x814 - 0x768];
    s32 mode;
    u8 pad818[0x844 - 0x818];
    u8 f844;
    u8 f845;
    u8 pad846[0x858 - 0x846];
    u8 f858;
    u8 pad859;
    u8 f85a;
    u8 pad85b;
    s32 f85c;
    u8 pad860[0x874 - 0x860];
    s32 kind;
    s32 f878;
    u8 pad87c[0x894 - 0x87c];
    u8 f894;
    u8 f895;
    u8 f896;
    u8 pad897[0x938 - 0x897];
    s32 f938;
    s32 f93c;
    s32 f940;
    s32 f944;
    u8 f948;
    u8 pad949[0xa60 - 0x949];
    Vec_0202ca2c fa60;
    Vec_0202ca2c fa6c;
    u8 fa78;
    u8 pada79[0xba0 - 0xa79];
    s32 fba0;
    u8 padba4[0xbd8 - 0xba4];
    s32 fbd8;
} Kart_0202ca2c_RacerController_SendState;

typedef struct {
    s32 time;
    Vec_0202ca2c pos;
    Vec_0202ca2c vel;
    Vec_0202ca2c acc;
    u16 rot[4];
    s32 f30;
    u32 a : 5;
    u32 b : 6;
    u32 c : 2;
    u32 d : 5;
    u32 e : 2;
    u32 f : 2;
    u32 g : 2;
    u32 h : 5;
    u32 i : 1;
    u32 j : 1;
    u32 k : 1;
    u32 l : 9;
    u32 m : 1;
    u32 n : 1;
    u32 o : 1;
    u32 p : 1;
    u32 q : 1;
    u32 r : 1;
} Rec_0202ca2c_RacerController_SendState;

struct Self_0202ca2c_RacerController_SendState {
    u8 pad0[4];
    Kart_0202ca2c_RacerController_SendState *kart;
    Vec_0202ca2c prevPos;
    Vec_0202ca2c prevVel;
};

struct Hook_0202ca2c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void OnRecord(Rec_0202ca2c_RacerController_SendState *rec, Kart_0202ca2c_RacerController_SendState *kart);
};

typedef struct {
    u8 pad0[0x60];
    Hook_0202ca2c *hook;
} Ctx_0202ca2c_RacerController_SendState;

static inline void Sub_0202ca2c_(const Vec_0202ca2c *a, const Vec_0202ca2c *b, Vec_0202ca2c *out)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

#pragma thumb on

void RacerController_SendState(Self_0202ca2c_RacerController_SendState *self)
{
    Mtx_0202ca2c m;
    Quat q1;
    Rec_0202ca2c_RacerController_SendState *rec;
    Kart_0202ca2c_RacerController_SendState *kart;
    u32 now;
    s32 v;
    Info_0202ca2c *info;
    Sub_0202ca2c *sub;

    rec = (Rec_0202ca2c_RacerController_SendState *)NetSession_GetPlayerData(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), self->kart->fba0);
    now = *(u32 *)DSSHARED(0x02fffc3c);
    rec->time = now - NetSession_GetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    rec->pos = self->kart->pos;
    rec->vel = self->kart->fa60;
    rec->acc = self->kart->fa6c;
    rec->i = self->kart->f120;
    rec->j = self->kart->f85a;
    rec->k = self->kart->f844;
    rec->m = self->kart->f845;
    rec->n = self->kart->fa78;
    rec->p = (self->kart->mode == 2 || self->kart->mode == 1);
    rec->q = (self->kart->mode == 1);
    rec->a = self->kart->kind > 10 ? self->kart->f93c : self->kart->f938;
    rec->b = self->kart->kind > 10 ? self->kart->f940 : 0x3f;
    rec->c = self->kart->kind > 10 ? self->kart->f944 : self->kart->f878;
    rec->o = self->kart->kind > 10 ? self->kart->f948 : self->kart->f858;
    rec->d = self->kart->kind > 10 ? 30 - self->kart->kind : 0;
    rec->e = self->kart->kind > 10 ? self->kart->f894 : self->kart->fba0;
    rec->f = self->kart->kind > 10 ? self->kart->f895 : self->kart->fba0;
    rec->g = self->kart->kind > 10 ? self->kart->f896 : self->kart->fba0;
    rec->r = (self->kart->fbd8 != 0);
    v = self->kart->f85c;
    if (self->kart->mode == 1) {
        v = self->kart->f728 + 1;
    } else if (self->kart->mode == 2) {
        v = self->kart->f724 + 1;
    }
    if (v > 0x1ff) {
        v = 0x1df;
    }
    rec->l = v;
    kart = self->kart;
    rec->h = kart->f764->current;
    info = kart->ctl->info;
    sub = info->useB ? &info->b : &info->a;
    rec->f30 = sub->val;
    if ((*(Ctx_0202ca2c_RacerController_SendState * *)&gRace)->hook != NULL) {
        (*(Ctx_0202ca2c_RacerController_SendState * *)&gRace)->hook->OnRecord(rec, self->kart);
    }
    Vec_0202ca2c d(rec->pos.x - self->prevPos.x, rec->pos.y - self->prevPos.y, rec->pos.z - self->prevPos.z);
    rec->vel = *(Vec_0202ca2c *)&d;
    self->prevPos = rec->pos;
    Vec_0202ca2c d2(rec->vel.x - self->prevVel.x, rec->vel.y - self->prevVel.y, rec->vel.z - self->prevVel.z);
    rec->acc = *(Vec_0202ca2c *)&d2;
    self->prevVel = rec->vel;
    Quat q0;
    m = self->kart->mtx;
    Quat_FromMtx33(&q1, (const Mtx33_020378cc *)&m);
    Quat_FromMtx33(&q0, (const Mtx33_020378cc *)&m);
    Quat_Pack(rec->rot, &q0);
}

void Racer_PlayNetAnimation(s32 p0, u8 *p1, s32 p2) {
    RacerAnimator_PlayAtFrame((UnkStruct_0202fc90 *)*(u32 *)((u8 *)p0 + 0x764), ((u32)(*(u32 *)((u8 *)p1 + 0x34) << 3) >> 0x1b), (*(u32 *)((u8 *)p1 + 0x30) + ((s32)p2 << 0xb)));
}

void Racer_WriteFinishState(Racer *o, RacerFinishState *c)
{
    s32 i;
    RacerCounters *t;
    c->raceTime = o->raceTime;
    c->bestLap = o->bestLap;
    c->unk_08 = o->unk_ab8[0];
    c->unk_0c = o->unk_ab8[1];
    c->completedLaps = o->completedLaps;
    c->eliminated = o->isEliminated;
    c->passed = o->hasPassed;
    t = &o->counters;
    for (i = 0; i < 12; i++) {
        c->counters[i] = t->values[i];
    }
}

struct UnkVObj_0202ce48 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(UnkStruct_0202ce48 *, RacerFinishState *);
};

struct UnkMgr_0202ce48_Racer_ReadFinishState {
    u8 pad0[0x60];
    UnkVObj_0202ce48 *f60;
};

extern "C" {

void Racer_ReadFinishState(UnkStruct_0202ce48 *o, RacerFinishState *c)
{
    s32 i;
    if (o->f834 == 2) {
        (*(UnkMgr_0202ce48_Racer_ReadFinishState * *)&gRace)->f60->v26(o, c);
        o->faa8 = c->raceTime;
        o->faa0 = c->bestLap;
        o->fab8 = c->unk_08;
        o->fabc = c->unk_0c;
        o->fac0 = c->completedLaps;
        o->face = c->eliminated != 0 ? 1 : 0;
        o->facd = c->passed != 0 ? 1 : 0;
        for (i = 0; i < 12; i++) {
            RacerCounters_Set((UnkStruct_020208e0 *)o->t7b4, i, c->counters[i], 1);
        }
        ResultList_IsFinished((u8 *)RaceResults_GetCurrent((s32)gRaceResults), o->f69c);
        Racer_FinishRace((Racer *)o, o->facd, 1);
    }
}

}

static inline void copy_0202cf00(Vec_0202cf00 *d, const Vec_0202cf00 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

BOOL Racer_UpdateSoundSource(void *unused, UnkStruct_0202cf00 *s, Vec_0202cf00 *v)
{
    Vec_0202cf00 tmp;
    if (v->z == 0) {
        return FALSE;
    }
    switch (s->state) {
    case 0:
        if (s->v.x != v->x || (u32)(s->v.y >> 12) >= 2000) {
            s->state = 2;
        } else {
            copy_0202cf00(&s->v, v);
        }
        break;
    case 1:
        s->f0 += 300;
        if (s->f0 >= 5000) {
            s->f0 = 5000;
            s->state = 0;
        }
        break;
    case 2:
        s->f0 -= 300;
        if (s->f0 <= 0) {
            s->f0 = 0;
            tmp.x = 0; /* never set in the original */
            s->v.x = tmp.x;
            s->v.y = 0x7d0000;
            s->v.z = 0;
            tmp.y = 0x7d0000;
            *(volatile s32 *)&tmp.z = 0;
            if ((u32)(v->y >> 12) < ((u32)0x7d0000 >> 12)) {
                copy_0202cf00(&s->v, v);
                s->state = 1;
            }
            return TRUE;
        }
        break;
    }
    return FALSE;
}

#define ABS_0202cfb0(a) ((a) < 0 ? -(a) : (a))
#define MAX_0202cfb0(a, b) ((a) >= (b) ? (a) : (b))

static inline s32 Dist_0202cfb0(s32 x, s32 y, s32 z, s32 bx, s32 by, s32 bz) {
    s32 dx = ABS_0202cfb0(x - bx);
    s32 dy = ABS_0202cfb0(y - by);
    s32 dz = ABS_0202cfb0(z - bz);
    return MAX_0202cfb0(dx, MAX_0202cfb0(dy, dz));
}

static inline void CopyRes_0202cfb0(UnkRes_0202cfb0 *d, const UnkRes_0202cfb0 *s) {
    d->val = s->val;
    d->dist = s->dist;
    d->who = s->who;
}

static inline void SetPitch_0202cfb0(u32 id, s32 p) {
    s32 a = p;
    ((void (*)(u32, s32 *))STAudio_SetFreqOffset)(id, &a);
}

void Racer_UpdateOpponentSound(UnkObj_0202cfb0 *o) {
    UnkRes_0202cfb0 best;
    s32 r2[3];
    s32 i;
    BOOL found;
    s32 x;
    s32 y;
    s32 z;
    best.who = 0;
    best.dist = 0x7fffffff;
    x = o->pos.x;
    y = o->pos.y;
    z = o->pos.z;
    for (i = 0; i < gRace->racerCount; i++) {
        UnkObj_0202cfb0 *e = (UnkObj_0202cfb0 *)gRacers[i];
        if (e != o) {
            s32 bx = e->pos.x;
            s32 by = e->pos.y;
            s32 bz = e->pos.z;
            s32 d = Dist_0202cfb0(x, y, z, bx, by, bz);
            if (d < best.dist) {
                best.who = e;
                best.val = e->f838;
                best.dist = d;
            }
        }
    }
    found = FALSE;
    if (Racer_UpdateSoundSource(o, (UnkStruct_0202cf00 *)&o->f668, (Vec_0202cf00 *)&best)) {
        STAudio_Stop(0xbca8dfba);
        STAudio_Stop(0xdb9f0605);
        STAudio_Stop(0x0ed22f21);
        found = TRUE;
    }
    if (o->f674 != 0) {
        u8 *q = o->f674;
        u32 vol = 5000 - o->f668;
        u32 t = o->f670 >> 12;
        s32 v;
        s32 pitch;
        if (t > 200) {
            vol += (t - 200) * 5000 / 1800;
            if (vol > 5000) vol = 5000;
        }
        v = *(s32 *)(q + 0x8c4);
        vol += 100;
        pitch = FX_Mul(((s32 (*)(s32, s32))FX_Div)(v - 0x3000, 0x11000), (*(UnkStruct_02105dd0 *)data_02105dd0).f40) + 0x1000;
        if (pitch > (*(UnkStruct_02105dd0 *)data_02105dd0).f3c) pitch = 0x1333;
        if (v < 0x3000) vol = 10000;
        ((void (*)(u32, u16))STAudio_SetVolume)(0xbca8dfba, vol);
        SetPitch_0202cfb0(0xbca8dfba, pitch);
        ((void (*)(u32, u16))STAudio_SetVolume)(0xdb9f0605, vol);
        SetPitch_0202cfb0(0xdb9f0605, pitch);
        ((void (*)(u32, u16))STAudio_SetVolume)(0x0ed22f21, vol);
        SetPitch_0202cfb0(0x0ed22f21, pitch);
        if (found == TRUE) {
            switch (o->f66c) {
            case 2:
                STAudio_Play((const char *)0xbca8dfba, 0, 0);
                break;
            case 1:
                STAudio_Play((const char *)0xdb9f0605, 0, 0);
                break;
            case 3:
                STAudio_Play((const char *)0x0ed22f21, 0, 0);
                break;
            }
        }
    }
    Racer_UpdateSoundSource(o, (UnkStruct_0202cf00 *)o->f67c, (Vec_0202cf00 *)&o->r690);
    r2[0] = 0; /* never set in the original */
    r2[1] = 0x7d0000;
    r2[2] = 0;
    CopyRes_0202cfb0(&o->r690, (UnkRes_0202cfb0 *)r2);
}

#define ABS_0202d19c(a) ((a) < 0 ? -(a) : (a))
#define MAX_0202d19c(a, b) ((a) >= (b) ? (a) : (b))

void Racer_UpdateNearestTrap(Racer *o, Trap *p)
{
    s32 d, ax, ay, az, bx, by, bz;
    if (o->controllerType == 0) {
        ax = o->base.pos.x;
        bx = p->base.position.x;
        ay = o->base.pos.y;
        az = o->base.pos.z;
        by = p->base.position.y;
        bz = p->base.position.z;
        ax = ABS_0202d19c(ax - bx);
        ay = ABS_0202d19c(ay - by);
        az = ABS_0202d19c(az - bz);
        d = MAX_0202d19c(ax, MAX_0202d19c(ay, az));
        if (d < o->nearestTrapDistance) {
            o->nearestTrapType = p->kind;
            o->nearestTrap = p;
            o->nearestTrapDistance = d;
        }
    }
}

static inline void UpdA_0202d1fc(Snd_0202d1fc *s, u16 v)
{
    SaveData_SetMaxU16((s32)s, (u8 *)&s->fd4, v);
}

static inline void UpdB_0202d1fc(Snd_0202d1fc *s, u16 v)
{
    SaveData_SetMaxU16((s32)s, (u8 *)&s->fd8, v);
}

static inline void UpdC_0202d1fc(Snd_0202d1fc *s, u16 v)
{
    SaveData_SetMaxU16((s32)s, (u8 *)&s->fd6, v);
}

static inline void AddTime_0202d1fc(Snd_0202d1fc *s, u32 v)
{
    u64 t = s->time + v;
    if (t > 0xffffffffULL) {
        t = 0xffffffff;
    }
    s->time = t;
}

static inline u8 Done_0202d1fc(Racer *o)
{
    if (o->isDisconnected != 0) {
        return TRUE;
    }
    if (o->controllerType == 2) {
        o->isDisconnected = NetSession_IsPlayerActive(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), o->netPlayer) == FALSE;
        return o->isDisconnected;
    }
    return FALSE;
}

static inline s32 Lap_0202d1fc(Racer *o)
{
    return o->lapDirection != 1 ? o->completedLaps - 1 : o->completedLaps;
}

static inline s32 Prog_0202d1fc(Racer *o)
{
    if (o->pathNode == 0) {
        return gTrack->length;
    }
    return gTrack->path->nodes[o->pathNode].distance;
}

void Racer_UpdateStatistics(Racer *o)
{
    BOOL found;
    s32 my;
    s32 i;

    if (o->controllerType != 0) {
        return;
    }
    if (o->driftTime >= 600) {
        SaveData_UnlockChallenge((SaveData *)&(*(G64_0202d1fc * *)&gGameData)->snd, 0x1a);
    }
    UpdA_0202d1fc(&(*(G64_0202d1fc * *)&gGameData)->snd, o->driftTime);
    if (o->base.onGround == 0) {
        UpdB_0202d1fc(&(*(G64_0202d1fc * *)&gGameData)->snd, o->base.airTime);
    }
    UpdC_0202d1fc(&(*(G64_0202d1fc * *)&gGameData)->snd, o->wheelieTime);
    AddTime_0202d1fc(&(*(G64_0202d1fc * *)&gGameData)->snd, o->speed >> 12);
    if (o->vehicleType == 3 && o->wheelieTime >= 360) {
        SaveData_UnlockChallenge((SaveData *)&(*(G64_0202d1fc * *)&gGameData)->snd, 0x1b);
    }
    if (Lap_0202d1fc(o) > 0 && o->racePosition == gRace->racerCount) {
        o->wasLastAfterLap1 = 1;
    }
    if (Lap_0202d1fc(o) >= (*(G64_0202d1fc * *)&gGameData)->fb10 - 2 && o->racePosition != 1) {
        o->ledLastTwoLaps = 0;
    }
    if (!NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) || gRaceResults->isWfcMode == 0 || (*(G64_0202d1fc * *)&gGameData)->fb08 != 12 ||
        gRace->state != 2) {
        return;
    }
    found = FALSE;
    if (SaveData_IsChallengeUnlocked((u8 *)&(*(G64_0202d1fc * *)&gGameData)->snd, 0x14) == 0) {
        my = Prog_0202d1fc(o);
        for (i = 0; i < gRace->racerCount; i++) {
            Racer *q = gRacers[i];
            s32 d;
            if (q == o || q->isFinished != 0 || Done_0202d1fc(q)) {
                continue;
            }
            {
                s32 lq = Lap_0202d1fc(q);
                d = lq - Lap_0202d1fc(o);
            }
            if (d >= 0) {
                continue;
            }
            s32 pq = Prog_0202d1fc(q);
            if (my - (pq + d * gTrack->length) > gTrack->length) {
                s32 c = ++o->lappedRacerFrames;
                found = TRUE;
                if (c == 60) {
                    SaveData_UnlockChallenge((SaveData *)&(*(G64_0202d1fc * *)&gGameData)->snd, 0x14);
                    break;
                }
            }
        }
    }
    if (!found) {
        o->lappedRacerFrames = 0;
    }
}

static inline void Update_0202d554(UnkSub_0202d554 *s)
{
    SaveData_IncrementU8((s32)s, &s->ff0);
    if (s->ff0 >= 0x28)
        SaveData_UnlockChallenge((SaveData *)s, 0x15);
}

static inline void Update2_0202d554(UnkSub_0202d554 *s)
{
    SaveData_IncrementU32((s32)s, s->fe4);
}

void Racer_CreditProjectileHit(Racer *self, Racer *other, Projectile *arg)
{
    u32 i;
    u32 key;
    u32 v;
    ((void (*)(Racer *, Racer *, Projectile *))Racer_PlayAttackVoice)(self, other, arg);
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
        if (v == other->character)
            self->rivalHits++;
        if (self->animator->allStarState == 3) {
            if (++self->allStarHits == 3)
                SaveData_UnlockChallenge((SaveData *)&(*(UnkG_0202d554 * *)&gGameData)->sub, 0x20);
        }
        if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) && (*(u8 * *)&gRaceResults)[0x34c]) {
            Update_0202d554(&(*(UnkG_0202d554 * *)&gGameData)->sub);
        }
    }
    if (self->controllerType == 0) {
        Update2_0202d554(&(*(UnkG_0202d554 * *)&gGameData)->sub);
        if (arg->isAlternateFire)
            SaveData_UnlockChallenge((SaveData *)&(*(UnkG_0202d554 * *)&gGameData)->sub, 0x22);
    }
}

void Racer_SetAiChaseLocalRacer(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x834) == 1) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x6a0);
        *(u32 *)((u8 *)t0 + 0x70) = (0x40 | *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x6a0) + 0x70));
        *(u8 *)(t0 + 0x84) = 1;
    }
}

#pragma thumb reset

struct Unit_0202d678 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(int);
    u8 pad4[0x34 - 4];
    Vec_0202d678 scale;
    Sub_0202d678 *f40;
};

struct Obj_0202d678_Racer_CreateHealthProps {
    u8 pad0[0x69c];
    u8 *f69c;
    u8 pad6a0[0x7a8 - 0x6a0];
    Unit_0202d678 *units[3];
    u8 pad7b4[0x8fc - 0x7b4];
    s32 f8fc;
};

static inline UnkStruct_Handle4 Hash(const char *s) {
    UnkStruct_Handle4 h;
    h.v = ((u32 (*)(UnkStruct_Handle4 *, const char *))NameHash_FromString)(&h, s);
    return h;
}

static inline UnkStruct_Handle4 None(void) {
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

static inline void Set(u32 *d, u32 v) {
    *d = v;
}
static inline void SetScale2(Unit_0202d678 *u, const Vec_0202d678 *v) {
    u->scale.x = v->x;
    u->scale.y = v->y;
    u->scale.z = v->z;
}
static inline void SetScale(Unit_0202d678 *u, fx32 s) {
    Vec_0202d678 v;
    Set((u32 *)&v.x, s);
    Set((u32 *)&v.y, s);
    Set((u32 *)&v.z, s);
    SetScale2(u, &v);
}

#pragma thumb on
extern "C" void Racer_CreateHealthProps(Obj_0202d678_Racer_CreateHealthProps *o) {
    RacerSharedData p;
    int i;
    (*(UnkStruct_Handle4 *)&p.isAllStarModelLoaded).v = -1;
    p.unk_10 = 1;
    p.textureBuffer = 0;
    p.debugForcedPickup = 0;
    (*(u8 *)&p.unk_14) = 0;
    p.unk_18 = 0;
    (*(UnkStruct_Handle4 *)&p.isAllStarModelLoaded).v = ((u32 (*)(UnkStruct_Handle4 *, const char *))NameHash_FromString)(&(*(UnkStruct_Handle4 *)&p.isAllStarModelLoaded), data_02106310);
    p.paletteBuffer = data_0210679c;
    o->units[0] = ((Unit_0202d678 * (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4, RacerSharedData *))EntityManager_CreateEntity)(data_027e0060, Hash(data_02106324), None(), &p);
    o->units[0]->f40->f44 = 0x1ec;
    o->units[0]->f40->f84 = o->f69c + 8;
    o->units[0]->v38(0);
    p.paletteBuffer = data_021067a8;
    o->units[1] = ((Unit_0202d678 * (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4, RacerSharedData *))EntityManager_CreateEntity)(data_027e0060, Hash(data_02106324), None(), &p);
    o->units[1]->f40->f44 = 0x1ec;
    o->units[1]->f40->f84 = o->f69c + 8;
    o->units[1]->v38(0);
    p.paletteBuffer = data_021067b4;
    o->units[2] = ((Unit_0202d678 * (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4, RacerSharedData *))EntityManager_CreateEntity)(data_027e0060, Hash(data_02106324), None(), &p);
    o->units[2]->f40->f44 = 0x1ec;
    o->units[2]->f40->f84 = o->f69c + 8;
    o->units[2]->v38(1);
    for (i = 0; i < 3; i++) {
        Vec_0202d678 v;
        Set((u32 *)&v.x, 0x2000);
        Set((u32 *)&v.y, 0x2000);
        Set((u32 *)&v.z, 0x2000);
        SetScale2(o->units[i], &v);
    }
    o->f8fc = 3;
}

struct UnkVObj_0202d7a4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(BOOL);
};

struct UnkStruct_0202d7a4_Racer_SetHealth {
    u8 pad0[0x7a8];
    UnkVObj_0202d7a4 *f7a8;
    UnkVObj_0202d7a4 *f7ac;
    UnkVObj_0202d7a4 *f7b0;
    u8 pad7b4[0x8fc - 0x7b4];
    s32 f8fc;
    u8 pad900[0x975 - 0x900];
    u8 f975;
};

extern "C" {

void Racer_SetHealth(UnkStruct_0202d7a4_Racer_SetHealth *o, s32 mode)
{
    if (o->f975 != 0) {
        mode = 0;
    }
    if (o->f8fc != mode) {
        o->f8fc = mode;
        if (o->f7a8 != NULL) {
            o->f7a8->v14(mode == 1);
        }
        if (o->f7a8 != NULL) {
            o->f7ac->v14(mode == 2);
        }
        if (o->f7a8 != NULL) {
            o->f7b0->v14(mode == 3);
        }
        Racer_UpdateHealthProps((Obj_0202d830 *)o);
    }
}

}

s32 Racer_GetHealth(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x8fc);
}

#pragma thumb reset

struct Model_0202d830 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Get(VecFx32 *p, s32 *a, s32 *b);
};

struct Sub_0202d830 {
    u8 pad0[0xc];
    VecFx32 ofs;
    const VecFx32 *GetOfs() const { return &ofs; }
};

struct Obj_0202d830 {
    u8 pad0[4];
    VecFx32 pos;
    Sub_0202d830 sub;
    u8 pad28[0x40 - 0x28];
    Sub_0202d830 *GetSub() { return (Sub_0202d830 *)((u8 *)this + 0x10); }
    Model_0202d830 *f40;
    u8 pad44[0x7a8 - 0x44];
    Ent_0202d830 *ents[3];
};

#define ABS_0202d830(x) ((x) < 0 ? -(x) : (x))
#define MAX_0202d830(a, b) ((a) >= (b) ? (a) : (b))

static inline fx32 Mul_0202d830(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void VecSet_0202d830(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Scale_0202d830(s32 *out, const s32 *in, fx32 s)
{
    VecSet_0202d830(out, Mul_0202d830(in[0], s), Mul_0202d830(in[1], s), Mul_0202d830(in[2], s));
}

static inline void Copy_0202d830(VecFx32 *d, const VecFx32 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static inline void Add_0202d830(s32 *out, const s32 *a, const s32 *b)
{
    VecSet_0202d830(out, a[0] + b[0], a[1] + b[1], a[2] + b[2]);
}

#pragma thumb on

void Racer_UpdateHealthProps(Obj_0202d830 *o)
{
    VecFx32 a;
    VecFx32 res;
    VecFx32 sc;
    VecFx32 one;
    VecFx32 cp;
    VecFx32 rv;
    s32 b;
    s32 c;
    s32 i;
    fx32 s;
    fx32 dx;
    fx32 dy;
    fx32 dz;
    fx32 r;
    CameraManager *cam;

    for (i = 0; i < 3; i++) {
        if (o->ents[i] == NULL || o->ents[i]->f49 == 0) {
            continue;
        }
        o->f40->Get(&a, &b, &c);
        s = (*(P1_0202d830 *)&data_02105ed0).f38;
        Scale_0202d830((s32 *)&sc, (s32 *)o->GetSub()->GetOfs(), s);
        Add_0202d830((s32 *)&res, (s32 *)&a, (s32 *)&sc);
        o->ents[i]->pos = res;
        cam = gRace->cameras;
        if (cam->target == (Entity *)o) {
            VecSet_0202d830((s32 *)&one, 0x2000, 0x2000, 0x2000);
            { Ent_0202d830 *e = o->ents[i]; e->scale.x = one.x; e->scale.y = one.y; e->scale.z = one.z; }
        } else {
            cp = cam->view.eye;
            {
            const VecFx32 *c = &cp;
            dx = c->x - o->pos.x;
            dx = ABS_0202d830(dx);
            dy = c->y - o->pos.y;
            dy = ABS_0202d830(dy);
            dz = c->z - o->pos.z;
            }
            dz = ABS_0202d830(dz);
            r = ((fx32 (*)(fx32, fx32))FX_Div)(MAX_0202d830(dx, MAX_0202d830(dy, dz)), (*(P2_0202d830 *)data_02105dd0).f7c);
            if (r < (*(P3_0202d830 *)&data_02105d50).f40) {
                r = 0x2000;
            }
            if (r > (*(P2_0202d830 *)data_02105dd0).f24) {
                r = 0x14000;
            }
            VecSet_0202d830((s32 *)&rv, r, r, r);
            { Ent_0202d830 *e = o->ents[i]; e->scale.x = rv.x; e->scale.y = rv.y; e->scale.z = rv.z; }
        }
    }
}

static inline fx32 Mul_0202d9c8(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Scale_0202d9c8(Vec_0202d9c8 *v, s32 c, fx32 s)
{
    ((fx32 *)v)[0] = Mul_0202d9c8((c & 0x1f) << 12, s);
    ((fx32 *)v)[1] = Mul_0202d9c8(((c & 0x3e0) >> 5) << 12, s);
    ((fx32 *)v)[2] = Mul_0202d9c8(((c & 0x7c00) >> 10) << 12, s);
}

static inline u16 Blend_0202d9c8(u16 cur, s32 tgt)
{
    Vec_0202d9c8 c, b, a;
    Scale_0202d9c8(&a, tgt, 0x19a);
    Scale_0202d9c8(&b, cur, 0xe66);
    ((fx32 *)&c)[2] = b.z + a.z;
    ((fx32 *)&c)[1] = b.y + a.y;
    ((fx32 *)&c)[0] = b.x + a.x;
    return (u16)((c.x >> 12) | ((c.y >> 12) << 5) | ((c.z >> 12) << 10));
}

void Racer_UpdateAttachedProps(Obj_0202d9c8 *o)
{
    u16 col1 = 0x7fff;
    u16 col0 = 0x7de0;
    s32 t;
    s32 v;
    int i;

    if (o->val > o->thr[2] || o->mode == 1) {
        t = 0x6000;
        col1 = 0x7fff;
        col0 = 0x1f;
    } else if (o->val > o->thr[1] || o->mode == 2) {
        t = 0x4000;
        col1 = 0x7fff;
        col0 = 0x31f;
    } else if (o->val > o->thr[0]) {
        t = 0x2000;
    } else if (o->val > 0) {
        t = 0x1000;
    } else {
        t = 0;
    }
    v = FX_Mul(t - o->lv[0], 0x200);
    v += o->lv[0];
    if (o->state == 8 && o->timer > 0) {
        v = 0;
    }
    o->lv[0] = v;
    o->lv[1] = v;
    o->lv[2] = v;
    for (i = 0; i < 2; i++) {
        if (o->parts[i] != NULL) {
            o->parts[i]->vt->set(o->parts[i], (v > data_02105ed0.f3c && o->hold != 0) ? 1 : 0);
        }
    }
    o->col[0] = Blend_0202d9c8(o->col[0], col1);
    o->col[1] = Blend_0202d9c8(o->col[1], col0);
    if (o->hold == 0) {
        o->part0->vt->set(o->part0, 0);
        o->part1->vt->set(o->part1, 0);
    } else {
        o->hold--;
    }
    Racer_UpdateHealthProps((Obj_0202d830 *)o);
}

void Racer_PlaceAtStartPoint(Racer *o)
{
    RayHit hit;
    VecFx32 dir;
    VecFx32 *v;
    Ent24_0202dcf4 *e;
    fx32 s;
    fx32 ex;
    fx32 ez;
    s32 ang;
    fx32 c;

    if ((*(G94_0202dcf4 * *)&gTrackTable)->tab[(*(G94_0202dcf4 * *)&gTrackTable)->cur].f24 == 0) {
        return;
    }
    if (gRace->hasStartPositions == 0) {
        return;
    }
    v = &gRace->startPositions[o->gridIndex];
    o->base.pos.x = v->x;
    o->base.pos.y = v->y;
    o->base.pos.z = v->z;
    e = &((Ent24_0202dcf4 *)&gRace->startRotations)[o->gridIndex];
    {
        VecFx32 *d = &e->dir;
        ex = d->x;
        ez = d->z;
    }
        dir.x = 0;
    dir.y = -0xa000;
    dir.z = 0;
    if (Track_Raycast((World_01ffe080_Track_Raycast *)gTrack, (const Vec_01ffe080 *)&o->base.pos, (const Vec_01ffe080 *)&dir, 1, (Hit_01ffe080_Track_Raycast *)&hit, 0)) {
        o->base.pos.x = hit.pos.x;
        o->base.pos.y = hit.pos.y;
        o->base.pos.z = hit.pos.z;
    }
    ang = FX_Atan2(ex, ez);
    c = (fx32)(FX_CosFx64c(ang) >> 20);
    s = (fx32)(FX_SinFx64c(ang) >> 20);
    MTX_RotY33_((fx32 *)&(*(Mtx33_0202dcf4 *)&o->base.rot), s, c);
    (*(Mtx33_0202dcf4 *)&o->leanRot) = (*(Mtx33_0202dcf4 *)&o->base.rot);
    (*(Mtx33_0202dcf4 *)&o->visualRot) = (*(Mtx33_0202dcf4 *)&o->leanRot);
    Vehicle_ResetMotion((Vehicle *)o);
}

void Racer_AddTripleShotVictim(s32 p0, s32 p1, s32 p2) {
    if (*(u32 *)((u8 *)p0 + 0x834) == 0) {
        if ((u32)(s32)p2 < (u32)2) {
            if ((s32)p1 != 0) {
                if ((s32)p1 != (s32)p0) {
                    s32 t0 = *(u32 *)((u8 *)((u8 *)p0 + 0xc5c) + ((s32)p2 << 3));
                    if (t0 == 0) {
                        *(u32 *)((u8 *)((u8 *)p0 + 0xc5c) + ((s32)p2 << 3)) = p1;
                        return;
                    }
                    s32 t1 = *(u32 *)((u8 *)((u8 *)p0 + 0xc60) + ((s32)p2 << 3));
                    if (t1 == 0) {
                        *(u32 *)((u8 *)((u8 *)p0 + 0xc60) + ((s32)p2 << 3)) = p1;
                        return;
                    }
                    if (t0 != t1) {
                        if (t0 != (s32)p1) {
                            if (t1 != (s32)p1) {
                                SaveData_UnlockChallenge((SaveData *)(*(u32 *)((u8 *)&gGameData) + 0x174), 0x21);
                            }
                        }
                    }
                }
            }
        }
    }
}

static inline void setn_0202de58(UnkSnd_0202de58 *s, s32 n)
{
    ((void (*)(void *, void *, u8))SaveData_SetMaxU8)(s, s->ff1, n);
}

static inline void inc_0202de58(UnkSnd_0202de58 *s)
{
    SaveData_IncrementU32((s32)s, s->fdc);
}

void Racer_RecordTricks(Racer *o)
{
    s32 i;
    UnkEnt_0202de58 *e;
    if (o->trickCount >= 3) {
        SaveData_UnlockChallenge((SaveData *)&(*(UnkGlob_0202de58 * *)&gGameData)->snd, 0x1c);
    }
    if (o->character == 0x13 && o->trickCount >= 2) {
        e = (UnkEnt_0202de58 *)&gTrackTable->infos.entries[gTrackTable->current];
        if (e->f18 == 3 && e->f1c == 1) {
            SaveData_UnlockChallenge((SaveData *)&(*(UnkGlob_0202de58 * *)&gGameData)->snd, 0x31);
        }
    }
    setn_0202de58(&(*(UnkGlob_0202de58 * *)&gGameData)->snd, o->trickCount);
    for (i = 0; i < o->trickCount; i++) {
        inc_0202de58(&(*(UnkGlob_0202de58 * *)&gGameData)->snd);
    }
}

void Racer_GetTypeHash(u8 *p0) {
    if ((*(u32 *)((u8 *)&sRacerTypeHashGuard) & 1) == 0) {
        s32 t0 = NameHash_FromString(sRacerTypeHash, (const s8 *)data_02106008);
        *(u32 *)sRacerTypeHash = t0;
        *(u32 *)((u8 *)&sRacerTypeHashGuard) = (*(u32 *)((u8 *)&sRacerTypeHashGuard) | 1);
    }
    *(u32 *)p0 = *(u32 *)sRacerTypeHash;
}

#pragma thumb reset

