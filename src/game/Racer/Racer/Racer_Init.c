// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// data: 0x02106398-0x02106464
/* The strings in that range are literals here: extern arrays give different tail merging and scheduling. */
#include <nitro/types.h>

struct H_02024b34;
extern "C" u32 NameHash_FromString(H_02024b34 *h, const char *s);

struct H_02024b34 {
    u32 v;
    H_02024b34() { v = (u32)-1; }
    H_02024b34(const char *s) { v = NameHash_FromString(this, s); }
    void Set(const char *s) { v = NameHash_FromString(this, s); }
};

typedef struct {
    fx32 x, y, z;
} Vec_02024b34;
typedef struct {
    fx32 m[9];
} Mtx_02024b34;
struct VecC_02024b34 {
    fx32 x, y, z;
    VecC_02024b34() {}
    /* the cast keeps temporaries in memory */
    VecC_02024b34(fx32 ax, fx32 ay, fx32 az) {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    VecC_02024b34 &operator=(const VecC_02024b34 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Sub14_02024b34 {
    struct {
        u8 pad0[0xd];
        u8 fd;
        u8 pad[0x20 - 0xe];
        u8 *f20;
    } *f0;
    u8 pad4[4];
    struct {
        u8 pad0[0x20];
        u8 *f20;
        u8 pad24[0x48 - 0x24];
        u8 b48;
    } *f8;
    fx32 fc;
    struct {
        u8 pad0[0x48];
        u8 b48;
    } *f10;
    fx32 f14;
};

struct Sub40_02024b34 {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x10 - 0xf];
    s32 f10;
    Sub14_02024b34 *f14;
    u8 pad18[0x1c - 0x18];
    s32 f1c;
    void *f20;
    void *f24;
    u8 b2c_pad[0x2c - 0x28];
    u8 b2c;
    u8 b2d;
    u8 pad2e[0x44 - 0x2e];
    s32 f44;
    u8 pad48[0x7c - 0x48];
    void *f7c;
    void *f80;
};

struct Unit_02024b34 {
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
    virtual void v38(int);
    u8 pad4[0x34 - 4];
    VecC_02024b34 scale;
    Sub40_02024b34 *f40;
    void SetScale(const VecC_02024b34 &v) {
        scale.x = v.x;
        scale.y = v.y;
        scale.z = v.z;
    }
};

struct S24_02024b34 {
    u8 pad0[0x18];
    VecC_02024b34 dir;
};

struct Sub4c_02024b34 {
    u8 pad0[0x1c];
    VecC_02024b34 scale;
    void SetScale(const VecC_02024b34 &v) {
        scale.x = v.x;
        scale.y = v.y;
        scale.z = v.z;
    }
};

struct Params_02024b34 {
    H_02024b34 h;
    const char *name;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 f14;
    u32 f18;
};

struct Params2_02024b34 {
    s32 idx;
    H_02024b34 h;
    const char *name;
    u32 fc;
    u32 f10;
    u32 f14;
};

struct Arg_02024b34 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
};

struct Ent_02024b34 {
    u32 f0;
    u8 b4;
    u8 pad5;
    u16 h6;
    u8 data8[1];
};

struct Tbl_02024b34 {
    const char *f0;
    fx32 f4;
    fx32 f8;
    s32 fc;
    const char *f10;
    const char *f14;
};

typedef struct {
    u32 x, y;
} Rand_02024b34;

#define W(o) (*(s32 *)((u8 *)this_ + (o)))
#define B(o) (*(u8 *)((u8 *)this_ + (o)))
#define H(o) (*(u16 *)((u8 *)this_ + (o)))
#define V(o) (*(VecC_02024b34 *)((u8 *)this_ + (o)))
#define HSH(o) (*(H_02024b34 *)((u8 *)this_ + (o)))
#define U(o) (*(Unit_02024b34 **)((u8 *)this_ + (o)))

struct Hit_02024b34 {
    VecC_02024b34 pos;
    s32 fc[7];
};

extern "C" {
extern char data_02106310[];
extern char data_0210631c[];
extern char data_02106324[];
extern char data_0210632c[];
extern char data_02106334[];
extern char data_0210633c[];
extern char data_0210634c[];
extern char data_02106358[];
extern char data_02106360[];
extern char data_02106368[];
extern char data_02106384[];
extern char data_0210638c[];
extern char data_02106464[];
extern Tbl_02024b34 kCharacters[];
extern VecC_02024b34 gVecZero;
extern VecC_02024b34 sBoostFlameOffsets[];
extern const char *kVoiceGroups[];
extern struct {
    u8 pad[0x14];
    fx32 f14;
    fx32 f18;
} data_02105ed0;
extern Mtx_02024b34 kMtx33Identity;
extern void *data_027e0060;
extern u8 *gGameData;
extern u8 *gRace;
extern u8 *gTrack;
extern struct {
    s32 f0;
    u8 pad[8];
    u8 *fc;
} *gTrackTable;
extern void *gRenderList;
extern void *data_027e018c;
extern void *gResourceManager;
extern void *gAssetCache;
extern void *gMinimap;
extern void *gRaceResults;
extern void *gDebugMenu;
extern u8 gDebugForcedPickup[];
extern void *gLeaderboardTimes;
extern void *(*NNS_GfdDefaultFuncAllocTexVram)(u32, u32, u32);
extern void *(*NNS_GfdDefaultFuncAllocPlttVram)(u32, u32, u32);
extern struct {
    u8 pad[4];
    void *f4;
    void *f8;
} sRacerShared;
void Racer_AnimateModelPart(void);
Unit_02024b34 *EntityManager_CreateEntity(void *g, H_02024b34 h, H_02024b34 n, void *p);
void *_Znwm(u32 size);
void *_Znam(u32 size);
void *PlayerController_ctor(void *p, void *o);
void *AiController_ctor(void *p, void *o);
void *NetController_ctor(void *p, void *o);
void *RacerAnimator_ctor(void *p, void *o);
void *Trail_ctor(void *p, void *o, s32 a, s32 b, s32 c);
void *MinimapItem_ctor(void *p);
BOOL NetManager_GetLinkType(void *g);
void ResourceManager_LoadPackage(void *g, H_02024b34 h, const char *s);
BOOL ResourceManager_HasResource(void *g, H_02024b34 h, H_02024b34 n);
Ent_02024b34 *ResourceManager_GetResource(void *g, H_02024b34 h, H_02024b34 n);
void ResourceManager_ReleaseResource(void *g, H_02024b34 h, H_02024b34 n);
void ResourceManager_UnloadPackage(void *g, H_02024b34 h);
void AssetCache_Release(void *g, void *m);
void Racer_LoadStats(void *o);
void OS_SPrintf(char *buf, const char *fmt, ...);
void Entity_Init(void *o, const Arg_02024b34 *a);
void Entity_LoadModel(void *o, H_02024b34 h, const char *s, s32 n);
void Entity_CreateShadow(void *o);
s32 ModelData_FindNode(void *m, H_02024b34 h);
BOOL TrackTimes_GetBestLapLicense(void *g, u8 v);
u8 TrackTimes_GetBestLapCharacter(void *g, u8 v);
s32 TrackTimes_GetBestLap(void *g, u8 v);
void SaveData_IncrementU16(void *a, void *b);
void *Model_Create(void *m);
void *ModelData_Load(H_02024b34 h, const char *s, void *a, H_02024b34 b, u8 c, u8 d);
void MI_CpuCopy(const void *src, void *dst, u32 n);
s32 LeaderboardTimes_GetBestLap(void *g, s32 v);
void *ModelAnim_LoadIfPresent(H_02024b34 h, H_02024b34 n, H_02024b34 a, s32 b);
void Model_CreateAnimPlayer(void *m);
void AnimPlayer_SetDefault(void *a, void *b, fx32 c, s32 d);
void RenderList_Add(void *g, void *m, s32 v);
void MinimapItem_Init(void *p, s32 a, void *b, const char *s);
void MinimapItem_SetCell(void *p, s32 a);
void Minimap_AddItem(void *g, void *p);
void *RaceResults_GetPrevious(void *g);
BOOL RaceResults_IsGrandPrix(void *g);
u32 ResultList_GetCount(void *p);
s32 ResultList_GetCharacter(void *p, u32 i);
s32 ResultList_GetRank(void *p, u32 i);
BOOL Track_Raycast(void *g, const Vec_02024b34 *pos, const VecC_02024b34 &d, s32 a, Hit_02024b34 *out, s32 b);
u16 FX_Atan2(fx32 a, fx32 b);
s64 FX_CosFx64c(u16 a);
s64 FX_SinFx64c(u16 a);
void MTX_RotY33_(void *m, fx32 s, fx32 c);
void Vehicle_ResetMotion(void *o);
s32 Track_FindNearestPathNode(void *g, Vec_02024b34 *pos);
void DebugMenu_AddInt(void *g, void *a, const char *b, const char *c, s32 d, s32 e);
void Model_GetBoundingBox(void *m, Vec_02024b34 *a, Vec_02024b34 *b);
fx32 FX_Mul(fx32 a, fx32 b);
fx32 FX_Div(fx32 a, fx32 b);
void RacerCounters_Init(void *p, void *o);
void MTX_Identity33_(void *m);
void AudioUtil_SNPrintf(char *buf, u32 n, const char *fmt, ...);
BOOL FileSystem_Exists(char *buf);
}

static inline void SetCb(Sub40_02024b34 *s, void *cb, void *arg) {
    s->f7c = cb;
    s->f80 = arg;
}

/* 64-bit LCG state */
struct Rnd {
    u64 x, m, a;
    void Init(u64 s) {
        x = s;
        m = 0x5d588b656c078965ULL;
        a = 0x269ec3ULL;
    }
};
static inline int Min(int a, int b) {
    return a > b ? b : a;
}
static inline void InitHist(void *this_) {
    s32 i;
    s32 cell = Track_FindNearestPathNode(gTrack, (Vec_02024b34 *)((u8 *)this_ + 4));
    W(0xb48) = 0;
    for (i = 0; i < 5; i++) {

        *(s32 *)((u8 *)this_ + i * 0x14 + 0xae4) = cell;
        *(s32 *)((u8 *)this_ + i * 0x14 + 0xaec) = W(0x4);
        *(s32 *)((u8 *)this_ + i * 0x14 + 0xaf0) = W(0x8);
        *(s32 *)((u8 *)this_ + i * 0x14 + 0xaf4) = W(0xc);
        *(s32 *)((u8 *)this_ + i * 0x14 + 0xae8) = (W(0xac4) != 1) ? W(0xac0) - 1 : W(0xac0);
    }
}
struct S14 {
    s32 cell;
    s32 f4;
    VecC_02024b34 pos;
};
struct SA {
    u8 p[0xae4];
    S14 h[5];
};
/* 4-byte handle passed by value through a constructed temporary */
struct Tx_02024b34 {
    u32 v;
    Tx_02024b34(u32 a) { v = a; }
};
static inline void SetTex_02024b34(u8 *p, Tx_02024b34 t) {
    *(Tx_02024b34 *)(p + 0x438) = t;
}
#pragma thumb on
extern "C" void Racer_Init(void *this_, const Arg_02024b34 &a) {
    s32 i;

    ((Rnd *)((u8 *)this_ + 0xa80))->Init(0x14a0e234f92b44c1ULL);
    {
        W(0x83c) = a.f4;
        W(0x834) = a.f0;
        W(0x838) = kCharacters[a.f4].fc;
        W(0x69c) = a.f8;
        W(0xba0) = a.fc;
        B(0xba4) = 0;
        B(0xba5) = 0;
        W(0x140) = a.f8 & 3;
        W(0x144) = a.f8 & 3;
        W(0x6a4) = 0;
        switch (a.f0) {
        case 0: {
            void *q = _Znwm(0x44);
            if (q)
                q = PlayerController_ctor(q, this_);
            W(0x6a0) = (s32)q;
            q = _Znwm(0xb4);
            if (q)
                q = AiController_ctor(q, this_);
            W(0x6a4) = (s32)q;
            if (NetManager_GetLinkType(data_027e018c))
                *((u8 *)W(0x6a4) + 0x98) = 1;
            break;
        }
        case 1: {
            void *q = _Znwm(0xb4);
            if (q)
                q = AiController_ctor(q, this_);
            W(0x6a0) = (s32)q;
            break;
        }
        case 2: {
            void *q = _Znwm(0x8c4);
            if (q)
                q = NetController_ctor(q, this_);
            W(0x6a0) = (s32)q;
            break;
        }
        default:
            W(0x6a0) = 0;
            break;
        }
    }
    W(0xa60) = 0;
    W(0xa64) = 0;
    W(0xa68) = 0;
    W(0xa6c) = 0;
    W(0xa70) = 0;
    W(0xa74) = 0;
    W(0x8c4) = 0;
    W(0x8e4) = 0;
    W(0x8e8) = 0;
    W(0x8ec) = 0;
    W(0x8f0) = 0;
    W(0x8c8) = 0;
    W(0xa7c) = 0;
    W(0x900) = 0;
    W(0x9b0) = 0;
    W(0x9b4) = 0;
    W(0xb4c) = 0;
    W(0x84c) = 0;
    B(0x8a8) = 0;
    W(0x7fc) = 0;
    W(0x800) = 0;
    W(0x8ac) = 0;
    W(0x854) = 0;
    B(0x984) = 0;
    B(0x85a) = 0;
    B(0x8c0) = 0;
    W(0x8d4) = 0;
    W(0x8d8) = 0;
    W(0x8dc) = 0;
    W(0x8e0) = 0;
    W(0x8bc) = 0;
    W(0x86c) = 0x1000;
    B(0x904) = 0;
    W(0x908) = 0;
    W(0x90c) = 0;
    W(0x85c) = 0;
    W(0x860) = 0;
    W(0x664) = 0;
    B(0x658) = 0;
    W(0x65c) = 0;
    B(0x660) = 0;
    B(0x661) = 0;
    W(0x9b8) = 0;
    B(0x9bc) = 0;
    B(0x9bd) = 0;
    B(0x9be) = 0;
    B(0x9bf) = 1;
    W(0x9c0) = 0;
    W(0x9c4) = 0;
    W(0x9c8) = 0;
    W(0x9cc) = 0;
    W(0x840) = 0;
    B(0x844) = 0;
    B(0x845) = 0;
    B(0x846) = 0;
    W(0x850) = 0;
    B(0x866) = 0;
    B(0xa78) = 0;
    B(0x858) = 0;
    B(0x859) = 0;
    B(0x870) = 0;
    W(0x874) = 0;
    W(0x890) = 0;
    W(0x88c) = 0;
    W(0x888) = 0;
    B(0x896) = 0;
    B(0x895) = B(0x896);
    B(0x894) = B(0x895);
    W(0x878) = 0;
    B(0x87c) = 0;
    B(0xb60) = 0;
    B(0x87d) = 0;
    B(0x87e) = 0;
    W(0x880) = 0;
    W(0x884) = 0;
    W(0x898) = 0;
    W(0x8a4) = 0;
    W(0x958) = 0;
    B(0x974) = 0;
    W(0x89c) = 0;
    W(0x8a0) = 0;
    B(0xc50) = 0;
    B(0xb61) = 0;
    B(0xb62) = 1;
    B(0x810) = 1;
    W(0xad0) = 0;
    W(0x910) = 0;
    W(0x914) = 0;
    W(0x918) = 0;
    W(0x80c) = 0;
    W(0x808) = 0;
    W(0x804) = 0;
    W(0xa54) = 0;
    W(0xa58) = 0;
    W(0xa5c) = 0;
    W(0x91c) = 0;
    W(0x924) = 0;
    W(0x928) = 0;
    W(0x930) = 0;
    W(0x934) = -1;
    W(0x938) = 0;
    W(0x93c) = 0;
    W(0x940) = 0;
    W(0x944) = 0;
    W(0x950) = 0;
    W(0x954) = 0;
    W(0x95c) = 0;
    W(0x94c) = 0;
    W(0x960) = 0;
    W(0x964) = 0;
    W(0x968) = 0;
    W(0x96c) = 0;
    B(0x970) = 0;
    H(0x972) = 0;
    W(0x798) = 0;

    Params_02024b34 p;
    p.f10 = 1;
    p.f8 = 0;
    p.fc = 0;
    p.f14 = 0;
    p.f18 = 0;
    p.h.Set(data_02106310);
    p.name = data_0210631c;
    U(0x770) = EntityManager_CreateEntity(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
    U(0x770)->f40->f44 = 0x1ec;
    U(0x770)->v38(0);

    p.h.Set(data_02106310);
    p.name = data_0210632c;
    U(0x7a0) = EntityManager_CreateEntity(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
    U(0x7a0)->f40->f44 = 0xcd;
    U(0x7a0)->SetScale(VecC_02024b34(0x2000, 0x2000, 0x2000));
    U(0x7a0)->f40->f14->f0->fd = 1;
    U(0x7a0)->f40->fe = 2;
    U(0x7a0)->v38(0);
    H(0x7a4) = 0x3c1f;
    ResourceManager_LoadPackage(gResourceManager, H_02024b34(data_02106334), data_0210633c);

    p.h.Set(data_02106334);
    p.name = data_0210634c;
    p.f14 = 1;
    U(0x79c) = EntityManager_CreateEntity(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
    U(0x79c)->f40->f44 = 0xcd;
    U(0x79c)->v38(0);
    U(0x79c)->SetScale(VecC_02024b34(0xa000, 0xa000, 0xa000));
    U(0x79c)->f40->f14->f0->fd = 1;

    p.h.Set(data_02106358);
    p.name = data_02106360;
    p.f14 = 0;
    U(0x774) = EntityManager_CreateEntity(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
    U(0x774)->f40->f44 = 0x1ec;
    V(0x77c) = gVecZero;
    V(0x788) = sBoostFlameOffsets[W(0x83c)];
    H(0x794) = 0x3ff;
    H(0x796) = 0x1f;
    if (W(0x788) > 0) {
        U(0x778) = EntityManager_CreateEntity(data_027e0060, H_02024b34(data_02106324), H_02024b34(), &p);
        U(0x778)->f40->f44 = 0xcd;
        U(0x778)->v38(0);
    } else {
        W(0x778) = 0;
    }
    if (U(0x774))
        U(0x774)->f40->fe = 2;
    if (U(0x778))
        U(0x778)->f40->fe = 2;
    W(0x7a8) = 0;
    W(0x7ac) = 0;
    W(0x7b0) = 0;
    B(0x975) = 0;
    W(0x868) = 0x1000;
    B(0xc58) = 0;
    {
        u8 k;
        for (k = 0; k < 2; k++) {
            *(s32 *)((u8 *)this_ + k * 8 + 0xc5c) = 0;
            *(s32 *)((u8 *)this_ + k * 8 + 0xc60) = 0;
        }
    }
    W(0x8f4) = 0;
    W(0x814) = 0;
    W(0x818) = 0;
    B(0xb70) = 0;
    W(0xb74) = 0;
    W(0x81c) = 0;
    W(0x820) = 0;
    Racer_LoadStats(this_);
    char name[0x40];
    {
        OS_SPrintf(name, data_02106368, kCharacters[a.f4].f0);
        ResourceManager_LoadPackage(gResourceManager, H_02024b34(kCharacters[a.f4].f0), name);
    }
    Entity_Init(this_, &a);
    Entity_LoadModel(this_, H_02024b34(kCharacters[a.f4].f0), data_02106384, 1);
    ((Unit_02024b34 *)this_)->f40->f44 = 0x1ec;
    ((Unit_02024b34 *)this_)->f40->b2c = 1;
    ((Unit_02024b34 *)this_)->f40->fe = 2;
    ((Unit_02024b34 *)this_)->f40->b2d = 0;
    if (W(0x838) == 3 || W(0x838) == 1) {
        ((Unit_02024b34 *)this_)->f40->f20 = (u8 *)this_ + 0xa00;
        ((Unit_02024b34 *)this_)->f40->f24 = (u8 *)this_ + 0xa0c;
    }
    if (gGameData[0xbcd] == 0 &&
        ResourceManager_HasResource(gResourceManager, H_02024b34(kCharacters[W(0x83c)].f0), H_02024b34(data_0210638c)))
        B(0xc51) = 1;
    else
        B(0xc51) = 0;
    W(0xc4c) = 0;
    if (gGameData[0xbcd] == 0 && W(0x69c) == 0) {
        sRacerShared.f8 = NNS_GfdDefaultFuncAllocTexVram(0x6c00, 0, 0);
        sRacerShared.f4 = NNS_GfdDefaultFuncAllocPlttVram(0x800, 0, 0);
    }
    B(0xc52) = 0;
    W(0xc54) = 0xc8000;
    {
        Sub40_02024b34 *s40 = ((Unit_02024b34 *)this_)->f40;
        if (s40->f1c > 2) {
            s40->f14->fc = W(0xc54) + 0x5a000;
            ((Unit_02024b34 *)this_)->f40->f14->f14 = W(0xc54) + 0x122000;
            s32 r = ModelData_FindNode(((Unit_02024b34 *)this_)->f40->f14->f0, H_02024b34("Chassis"));
            if (r < 0) {
                H_02024b34 h2;
                if (W(0x838) == 2) {
                    h2.Set("Car");
                } else if (W(0x838) == 1) {
                    if (W(0x83c) == 0xc) {
                        h2.Set("Ship");
                    } else if (W(0x83c) == 0x12) {
                        h2.Set("Rocket");
                    } else if (W(0x83c) == 0xb) {
                        h2.Set("MainBody");
                    } else {
                        h2.Set("Plane");
                    }
                } else if (W(0x838) == 3) {
                    h2.Set("Bike");
                }
                r = ModelData_FindNode(((Unit_02024b34 *)this_)->f40->f14->f0, h2);
            }
            if (r >= 0) {
                u8 rb = (u8)r;
                Sub14_02024b34 *s14;
                ((Unit_02024b34 *)this_)->f40->f14->f8->b48 = rb;
                s14 = ((Unit_02024b34 *)this_)->f40->f14;
                SetTex_02024b34(s14->f8->f20, Tx_02024b34(*(u32 *)(s14->f0->f20 + r * 4 + 0x438)));
                ((Unit_02024b34 *)this_)->f40->f14->f10->b48 = rb;
                s14 = ((Unit_02024b34 *)this_)->f40->f14;
                SetTex_02024b34(s14->f8->f20, Tx_02024b34(*(u32 *)(s14->f0->f20 + r * 4 + 0x438)));
            }
        }
    }
    W(0xbf0) = 0;
    W(0xbe8) = 0;
    B(0xc3c) = 0;
    if (a.f10 != 0) {
        u8 x;
        void *q;
        char buf[0x20];
        Ent_02024b34 *ent;
        BOOL found;
        s32 v;
        W(0xc40) = 0;
        W(0xc44) = 0x1000;
        W(0xc48) = 0;
        found = FALSE;
        v = *(s32 *)(gGameData + 0xbd8);
        ent = 0;
        if (!TrackTimes_GetBestLapLicense(gGameData + 0x58, (u8)v)) {
            ResourceManager_LoadPackage(gResourceManager, H_02024b34("GHOSTS"), "Ghosts/Ghosts.pkg");
            OS_SPrintf(buf, "TRACK%d", v);
            if (ResourceManager_HasResource(gResourceManager, H_02024b34("GHOSTS"), H_02024b34(buf))) {
                ent = ResourceManager_GetResource(gResourceManager, H_02024b34("GHOSTS"), H_02024b34(buf));
                x = ent->b4;
            } else {
                x = (u8)W(0x83c);
            }
            found = TRUE;
        } else {
            x = TrackTimes_GetBestLapCharacter(gGameData + 0x58, (u8)v);
        }
        W(0xc38) = x;
        q = Model_Create(((Unit_02024b34 *)this_)->f40->f14->f0);
        W(0xbe0) = (s32)q;
        ((void **)q)[8] = (u8 *)this_ + 0xbf4;
        ((void **)q)[9] = (u8 *)this_ + 0xc00;
        ((void **)q)[10] = (u8 *)this_ + 0x34;
        {
            s32 sel = W(0xc38);
            if (sel == W(0x83c)) {
                W(0xbdc) = (s32)Model_Create(((Unit_02024b34 *)this_)->f40->f14->f0);
            } else {
                void *m;
                OS_SPrintf(name, data_02106368, kCharacters[sel].f0);
                ResourceManager_LoadPackage(gResourceManager, H_02024b34(kCharacters[W(0xc38)].f0), name);
                m = ModelData_Load(H_02024b34(kCharacters[W(0xc38)].f0), data_02106384, 0, H_02024b34(), 0, 0);
                W(0xbdc) = (s32)Model_Create(m);
                if (m)
                    AssetCache_Release(gAssetCache, m);
            }
        }
        q = (void *)W(0xbdc);
        ((void **)q)[8] = (u8 *)this_ + 0xbf4;
        ((void **)q)[9] = (u8 *)this_ + 0xc00;
        ((void **)q)[10] = (u8 *)this_ + 0x34;
        W(0xbec) = (s32)_Znam(0xfa0);
        W(0xbe4) = (s32)_Znam(0xfa0);
        if (found) {
            if (ent) {
                u32 n = Min(ent->h6, 0x800);
                W(0xbf0) = n >> 3;
                MI_CpuCopy(ent->data8, (void *)W(0xbec), n);
                W(0xaa4) = ent->f0;
                W(0xaa0) = LeaderboardTimes_GetBestLap(gLeaderboardTimes, v);
                { ResourceManager_ReleaseResource(gResourceManager, H_02024b34("GHOSTS"), H_02024b34(buf)); }
            } else {
                W(0xbf0) = 0;
                W(0xaa4) = -1;
            }
            ResourceManager_UnloadPackage(gResourceManager, H_02024b34("GHOSTS"));
        } else {
            u32 n = Min(*(u16 *)(gGameData + 0xc08), 0x800);
            W(0xbf0) = n >> 3;
            MI_CpuCopy(gGameData + 0xc0a, (void *)W(0xbec), n);
            W(0xaa4) = TrackTimes_GetBestLap(gGameData + 0x58, (u8)v);
        }
        for (i = 0; i < 2; i++) {
            u8 *e = (u8 *)this_ + i * 4;
            s32 idx;
            *(*(u8 **)(e + 0xbdc) + 0xe) = 2;
            *(*(u8 **)(e + 0xbdc) + 0x2d) = 0;
            idx = i == 0 ? W(0xc38) : W(0x83c);
            *(void **)(e + 0xc30) =
                ModelAnim_LoadIfPresent(H_02024b34(kCharacters[idx].f0), H_02024b34("STARTANIMS_SPEED1"), H_02024b34(), 1);
            if (*(void **)(e + 0xc30)) {
                Model_CreateAnimPlayer(*(void **)(e + 0xbdc));
                AnimPlayer_SetDefault(*(void **)(*(u8 **)(e + 0xbdc) + 0x10), *(void **)(e + 0xc30), 0x1000, 0);
            }
            RenderList_Add(gRenderList, *(void **)(e + 0xbdc), 1);
            *(*(u8 **)(e + 0xbdc) + 4) = 0;
            q = _Znwm(0x14);
            if (q)
                q = MinimapItem_ctor(q);
            *(void **)(e + 0xc28) = q;
            MinimapItem_Init(*(void **)(e + 0xc28), 6, *(void **)(e + 0xbdc), kCharacters[idx].f0);
            MinimapItem_SetCell(*(void **)(e + 0xc28), 0);
            if (gMinimap)
                Minimap_AddItem(gMinimap, *(void **)(e + 0xc28));
        }
        B(0xc24) = 1;
        B(0xc25) = W(0xbf0) > 0 ? 1 : 0;
    } else {
        W(0xaa4) = -1;
        W(0xbe4) = 0;
        W(0xbec) = 0;
        for (i = 0; i < 2; i++) {
            W(0xbdc + i * 4) = 0;
            W(0xc30 + i * 4) = 0;
            W(0xc28 + i * 4) = 0;
        }
        B(0xc24) = 0;
        B(0xc25) = 0;
        W(0xc38) = W(0x83c);
    }
    {
        void *q = _Znwm(0x11c);
        if (q)
            q = RacerAnimator_ctor(q, this_);
        W(0x764) = (s32)q;
    }
    W(0x760) = 0;
    if (((Unit_02024b34 *)this_)->f40->f10 != 0) {
        if (W(0x83c) == 8) {
            HSH(0x75c).Set("Car");
        } else if (ModelData_FindNode(((Unit_02024b34 *)this_)->f40->f14->f0, H_02024b34("Chassis")) < 0) {
            if (W(0x838) == 2) {
                HSH(0x75c).Set("Car");
            } else if (W(0x838) == 1) {
                if (W(0x83c) == 0xc) {
                    HSH(0x75c).Set("Ship");
                } else if (W(0x83c) == 0x12) {
                    HSH(0x75c).Set("Rocket");
                } else if (W(0x83c) == 0xb) {
                    HSH(0x75c).Set("MainBody");
                } else {
                    HSH(0x75c).Set("Plane");
                }
            } else if (W(0x838) == 3) {
                HSH(0x75c).Set("Bike");
            }
        } else {
            HSH(0x75c).Set("Chassis");
        }
        if (W(0x838) == 2) {
            HSH(0x750).Set("Wheel_FL");
            HSH(0x74c).Set("Wheel_FR");
            HSH(0x754).Set("BackWheels");
            W(0x758) = -1;
        } else if (W(0x838) == 3) {
            HSH(0x750).Set("FWHEEL");
            W(0x74c) = -1;
            HSH(0x754).Set("RWHEEL");
            W(0x758) = -1;
        } else if (W(0x838) == 1) {
            W(0x750) = -1;
            W(0x74c) = -1;
            W(0x754) = -1;
            HSH(0x758).Set(data_0210631c +
                           8); /* "Prop" (data_02106324); naming that symbol again changes register allocation */
        } else {
            goto done;
        }
        SetCb(((Unit_02024b34 *)this_)->f40, (void *)Racer_AnimateModelPart, this_);
    }
done:
    RenderList_Add(gRenderList, ((Unit_02024b34 *)this_)->f40, 0);
    {
        VecC_02024b34 dir;
        if (((u8 *)(gTrackTable->fc + gTrackTable->f0 * 0x28))[0x24] != 0 && gRace[0x890] != 0) {
            V(0x4) = ((VecC_02024b34 *)(gRace + 0x7d0))[a.f8];
            dir = ((S24_02024b34 *)(gRace + 0x800))[a.f8].dir;
        } else {
            void *t = RaceResults_GetPrevious(gRaceResults);
            s32 k = 0;
            if (*(void **)t != 0 && RaceResults_IsGrandPrix(gRaceResults)) {
                u32 n = ResultList_GetCount(t);
                u32 j;
                for (j = 0; j < n; j++) {
                    if (W(0x83c) == ResultList_GetCharacter(t, j)) {
                        u8 *g;
                        k = ResultList_GetRank(t, j);
                        g = gTrack;
                        while (g[0x228 + k] != 0) {
                            k++;
                            if (k == 6)
                                k = 0;
                        }
                        break;
                    }
                }
            } else {
                k = *(s32 *)(gRace + 0x774) - 1 - a.f8;
            }
            gTrack[0x228 + k] = 1;
            { V(0x4) = ((VecC_02024b34 *)(gTrack + 0x198))[k]; }
            dir = ((VecC_02024b34 *)(gTrack + 0x1e0))[k];
        }
        {
            Hit_02024b34 out;
            if (Track_Raycast(gTrack, (Vec_02024b34 *)((u8 *)this_ + 4), VecC_02024b34(0, -0xa000, 0), 1, &out,
                              0)) {
                V(0x4) = out.pos;
            }
        }
        {
            u16 ang = FX_Atan2(dir.x, dir.z);
            fx32 cs = (fx32)(FX_CosFx64c(ang) >> 20);
            fx32 sn = (fx32)(FX_SinFx64c(ang) >> 20);
            MTX_RotY33_((u8 *)this_ + 0x10, sn, cs);
        }
    }
    Vehicle_ResetMotion(this_);
    InitHist(this_);
    *(Mtx_02024b34 *)((u8 *)this_ + 0xa0c) = *(Mtx_02024b34 *)((u8 *)this_ + 0x10);
    *(Mtx_02024b34 *)((u8 *)this_ + 0x9dc) = *(Mtx_02024b34 *)((u8 *)this_ + 0xa0c);
    *(Mtx_02024b34 *)((u8 *)this_ + 0xa30) = kMtx33Identity;
    B(0x97c) = 0;
    if (W(0x834) == 0)
        DebugMenu_AddInt(gDebugMenu, gDebugForcedPickup, "Pickup", "CONTROL", 1, 0);
    {
        Tbl_02024b34 *t = &kCharacters[a.f4];
        Vec_02024b34 lo, hi;
        fx32 dz, dx;
        fx32 s;
        Model_GetBoundingBox(((Unit_02024b34 *)this_)->f40, &lo, &hi);
        dz = hi.z - lo.z;
        dx = hi.x - lo.x;
        t->f4 = FX_Mul(dx, data_02105ed0.f18);
        t->f8 = FX_Div(dz, dx);
        Entity_CreateShadow(this_);
        s = FX_Mul(dx, data_02105ed0.f14);
        { (*(Sub4c_02024b34 **)((u8 *)this_ + 0x4c))->SetScale(VecC_02024b34(s, s, s)); }
    }
    if (W(0x834) == 0 || W(0x834) == 2) {
        Params2_02024b34 p2;
        p2.fc = 0;
        p2.f10 = 0;
        p2.f14 = 1;
        p2.idx = a.f4;
        p2.h.Set(kCharacters[a.f4].f0);
        p2.name = "BASE_ASFX";
        U(0x76c) = EntityManager_CreateEntity(data_027e0060, H_02024b34("ASFXProp"), H_02024b34(), &p2);
        U(0x76c)->f40->f44 = 0x1ec;
        U(0x76c)->v38(0);
    } else {
        W(0x76c) = 0;
    }
    if (W(0x83c) == 0 || (u32)(W(0x83c) - 6) <= 1) {
        void *q = _Znwm(0x1b4);
        if (q)
            q = Trail_ctor(q, this_, 0x1f, 0x7fff, 0);
        W(0x768) = (s32)q;
        RenderList_Add(gRenderList, q, 1);
        *((u8 *)W(0x768) + 4) = 0;
    } else {
        W(0x768) = 0;
    }
    W(0xa98) = 0;
    W(0xaa0) = -1;
    W(0xaa8) = 0;
    W(0xab0) = 0;
    W(0xab4) = 0;
    W(0xab8) = -1;
    W(0xabc) = -1;
    W(0xaac) = 0;
    W(0xa9c) = 0;
    if (*(s32 *)(gGameData + 0xb08) == 1) {
        W(0xaa0) = LeaderboardTimes_GetBestLap(gLeaderboardTimes, *(s32 *)(gGameData + 0xbd8));
    }
    W(0xac0) = 0;
    W(0xac4) = 0;
    B(0xacc) = 0;
    B(0xacd) = 0;
    B(0xace) = 0;
    W(0xac8) = 0;
    B(0xacf) = 0;
    W(0xb50) = Track_FindNearestPathNode(gTrack, (Vec_02024b34 *)((u8 *)this_ + 4));
    W(0xb54) = 0;
    W(0xb58) = 0;
    W(0xb5c) = 0;
    RacerCounters_Init((u8 *)this_ + 0x7b4, this_);
    if (W(0x834) == 0)
        MinimapItem_Init((u8 *)this_ + 0x7e8, 1, this_, kCharacters[a.f4].f0);
    else
        MinimapItem_Init((u8 *)this_ + 0x7e8, 2, this_, kCharacters[a.f4].f0);
    Minimap_AddItem(gMinimap, (u8 *)this_ + 0x7e8);
    W(0xba8) = 0;
    W(0xbac) = 0;
    W(0xbb0) = 0;
    MTX_Identity33_((u8 *)this_ + 0xbb4);
    W(0xb64) = 0;
    W(0xb68) = 0;
    W(0xb6c) = 0;
    W(0xb78) = 0;
    B(0xb7c) = 0;
    B(0xb7d) = 0;
    B(0xb7e) = 0;
    W(0xb80) = 0x3e8000;
    W(0xb84) = 0x1388000;
    W(0xb90) = 0;
    W(0xb94) = 0;
    W(0x824) = 0;
    W(0x828) = 0;
    W(0x82c) = 0;
    W(0x830) = 0;
    {
        BOOL dl = FALSE;
        if (*(u16 *)0x2fffc40 == 2)
            dl = TRUE;
        if (!dl) {
            const char *nm = kCharacters[W(0x83c)].f14;
            s32 j;
            for (j = 0; j < 7; j++) {

                s32 k;
                ((u8 *)this_ + j)[0xb98] = 0;
                for (k = 0; k < 10; k++) {
                    char path[0x40];
                    AudioUtil_SNPrintf(path, 0x3f, data_02106464, nm, nm, kVoiceGroups[j], k);
                    if (!FileSystem_Exists(path))
                        break;
                }
                ((u8 *)this_ + j)[0xb98] = k;
            }
        }
    }
    W(0xbd8) = 0;
    if (W(0x834) == 0) {
        if (NetManager_GetLinkType(data_027e018c)) {
            u8 *p = gGameData + 0x174;
            SaveData_IncrementU16(p, p + 0xbc);
        } else {
            u8 *p = gGameData + 0x174;
            SaveData_IncrementU16(p, p + 0xb8);
        }
    }
    W(0x9d0) = 0;
    W(0x9d4) = 0;
    W(0x9d8) = 0;
    B(0xc6c) = 1;
    B(0xc6d) = 1;
    B(0xc6e) = 1;
    B(0xc6f) = 1;
    B(0xc70) = 1;
    B(0xc71) = 1;
    B(0xc72) = 1;
}
#pragma thumb reset
