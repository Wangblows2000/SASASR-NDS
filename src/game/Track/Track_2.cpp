// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Track/Track.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/STAudio.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/G3dState.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Trail.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Memory/Heap.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelData.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "engine/Texture/TexturePack.h"
#include "game/AI/AiController.h"
#include "game/Entities/Entity.h"
#include "game/Entities/EntityManager.h"
#include "game/Entities/Trap.h"
#include "game/Items/Pickup.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Save/GameData.h"
#include "game/Track/TrackTable.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSystem/g3d/gecom.h"
#include "libs/NitroSystem/gfd/gfd_FrameTexVramMan.h"
#include "libs/Runtime/cplus/exception_support.h"

typedef struct Bounds_02032468 Bounds_02032468;
typedef struct Cell_02032468 Cell_02032468;
typedef struct Ent94_02032468 Ent94_02032468;
typedef struct G64_02032468 G64_02032468;
typedef struct G94_02032468 G94_02032468;
typedef struct G_027e011c_02033668 G_027e011c_02033668;
typedef struct Link_02032468 Link_02032468;
typedef struct Mgr_02033168 Mgr_02033168;
typedef struct Seg_02032468 Seg_02032468;
typedef struct UnkD_02033264 UnkD_02033264;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;

struct G_027e011c_02033668 {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
};

struct Seg_02032468 {
    int start;
    int count;
};

struct Link_02032468 {
    int from;
    int to;
};

struct Cell_02032468 {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
    u16 *f8;
    u16 *fc;
    u16 *f10;
};

struct Bounds_02032468 {
    fx32 x0, x1, z0, z1;
};

struct Ent94_02032468 {
    u8 pad0[0x18];
    int f18;
    u8 pad1c[0xc];
};

struct G94_02032468 {
    int idx;
    u8 pad4[8];
    Ent94_02032468 *tab;
};

struct G64_02032468 {
    u8 pad0[0x174];
    u8 f174[0xbd2 - 0x174];
    u8 fbd2;
};

struct Mgr_02033168 {
    u8 pad0[0x2018];
    u8 f2018[1];
};

struct UnkD_02033264 { u8 pad[8]; s32 f8; };

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 Track_ctor(u8 *p0) {
    ((s32 (*)(...))Entity_ctor)();
    *(u32 *)p0 = (u32)Track_vtable;
    *(u32 *)((u8 *)p0 + 0x160) = 0;
    *(u32 *)((u8 *)p0 + 0x164) = 0x10;
    s32 t0 = (s32)__cxa_vec_new(*(u32 *)((u8 *)p0 + 0x164), 0x10, 0, 0, 0);
    *(u32 *)((u8 *)p0 + 0x168) = t0;
    *(u32 *)((u8 *)p0 + 0x18c) = 0xf;
    *(u32 *)((u8 *)p0 + 0x190) = 0;
    return (s32)p0;
}

#pragma thumb reset

struct Hash_02032468_Track_Init;

struct Hash_02032468_Track_Init {
    u32 v;
    Hash_02032468_Track_Init() { v = (u32)-1; }
    Hash_02032468_Track_Init(const char *s) { v = NameHash_FromString(this, (const s8 *)s); }
};

struct Vec_02032468 {
    fx32 x, y, z;
    Vec_02032468() {}
    /* the cast keeps temporaries in memory */
    Vec_02032468(fx32 ax, fx32 ay, fx32 az)
    {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    Vec_02032468 &operator=(const Vec_02032468 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Vec_02032468 &Norm();
    Vec_02032468 &operator-=(const Vec_02032468 &o)
    {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
    Vec_02032468 operator+(const Vec_02032468 &o) const
    {
        return Vec_02032468(x + o.x, y + o.y, z + o.z);
    }
    Vec_02032468 operator-(const Vec_02032468 &o) const
    {
        return Vec_02032468(x - o.x, y - o.y, z - o.z);
    }
};

static inline fx32 FxMul_02032468(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct SVec_02032468 {
    s16 x, y, z;
    Vec_02032468 operator*(fx32 s) const
    {
        return Vec_02032468(FxMul_02032468(x, s), FxMul_02032468(y, s), FxMul_02032468(z, s));
    }
};

static inline Vec_02032468 Scale_02032468(const Vec_02032468 &v, fx32 s)
{
    return Vec_02032468(FxMul_02032468(v.x, s), FxMul_02032468(v.y, s), FxMul_02032468(v.z, s));
}

struct Node_02032468_Track_Init {
    Vec_02032468 pos;
    u8 padc[6];
    SVec_02032468 side;
    u16 f18;
    u16 seg : 5;
    u16 b : 4;
    u16 c : 4;
    u16 d : 3;
    fx32 dist;
};

struct Path_02032468_Track_Init {
    Node_02032468_Track_Init *nodes;
    int numNodes;
    Seg_02032468 *segs;
    int numSegs;
    Link_02032468 *links;
    int numLinks;
};

struct Sub_02032468 {
    u8 pad0[8];
    int f8;
    u8 padc[0x40 - 0xc];
    u8 f40;
    u8 f41;
    void SetFlags(u8 a, u8 b)
    {
        f40 = a;
        f41 = b;
    }
};

struct Mdl_02032468 {
    u8 pad0[8];
    int f8;
    u8 padc[2];
    u8 fe;
    u8 padf[0x20 - 0xf];
    void *f20;
    void *f24;
    void *f28;
    u8 pad2c[3];
    u8 f2f;
    u8 pad30[0x34 - 0x30];
    Vec_02032468 scale;
    union {
        Sub_02032468 *sub;
        struct {
            u8 f40;
            u8 f41;
        } b;
    } u;
    int f44;

    void SetBufs(void *a, void *b, void *c)
    {
        f20 = a;
        f24 = b;
        f28 = c;
    }
    void SetScale(const Vec_02032468 &v)
    {
        scale.x = v.x;
        scale.y = v.y;
        scale.z = v.z;
    }
    void SetFlags(u8 a, u8 b)
    {
        u.b.f40 = a;
        u.b.f41 = b;
    }
};

struct Params_02032468_Track_Init {
    Hash_02032468_Track_Init pkg;
    const char *name;
    void *f8;
    void *tex;
    int numTex;
    u8 f14;
    int f18;
};

struct Self_02032468_Track_Init {
    void *vtbl;
    u8 f4[0xc];
    u8 f10[0x24];
    u8 f34[0x50 - 0x34];
    int f50;
    Mdl_02032468 *f54[32];
    Mdl_02032468 *fd4[32];
    int count;
    int f158;
    int *f15c;
    u8 pad160[0x194 - 0x160];
    Mdl_02032468 *f194;
    Vec_02032468 f198[6];
    Vec_02032468 f1e0[6];
    u8 f228[2];
    u8 pad22a[6];
    Bounds_02032468 *f230;
    void *f234;
    void *f238;
    fx32 f23c;
    fx32 f240;
    s64 f244;
    s64 f24c;
    Cell_02032468 *f254[48][48];
    u8 pad2654[4];
    Path_02032468_Track_Init *path;
    Mdl_02032468 *objs[48];
    int numObjs;
    fx32 length;
};

static inline int Prev_02032468(Self_02032468_Track_Init *o, const int &i)
{
    int seg;
    int k;
    int prev;
    seg = o->path->nodes[i].seg;
    prev = i - 1;
    if (prev < o->path->segs[seg].start) {
        for (k = 0; k < o->path->numLinks; k++) {
            if (i == o->path->links[k].to) {
                return o->path->links[k].from;
            }
        }
        return o->path->segs[seg].start + o->path->segs[seg].count - 1;
    }
    return prev;
}

static inline int Next_02032468(Self_02032468_Track_Init *o, int i)
{
    int seg;
    int next;
    int k;
    seg = o->path->nodes[i].seg;
    next = i + 1;
    if (next >= o->path->segs[seg].start + o->path->segs[seg].count) {
        for (k = 0; k < o->path->numLinks; k++) {
            if (i == o->path->links[k].from) {
                return o->path->links[k].to;
            }
        }
        return o->path->segs[seg].start;
    }
    return next;
}

inline Vec_02032468 &Vec_02032468::Norm()
{
    ((void (*)(const Vec_02032468 *, Vec_02032468 *))VEC_Normalize)(this, this);
    return *this;
}

static inline Vec_02032468 Edge_02032468(Self_02032468_Track_Init *o, int i, fx32 k)
{
    const SVec_02032468 &s = o->path->nodes[i].side;
    const Vec_02032468 &p = o->path->nodes[i].pos;
    return s * k + p;
}

static inline Vec_02032468 Dir_02032468(Self_02032468_Track_Init *o, int i)
{
    return o->path->nodes[Next_02032468(o, i)].pos - o->path->nodes[i].pos;
}

struct Consts_02032468_Track_Init {
    fx32 f0;
    fx32 f4;
    fx32 f8;
    fx32 fc;
    Hash_02032468_Track_Init f10; /* sTrackCommonPackageKey */
    Hash_02032468_Track_Init f14; /* sTrackPackageKey */
};

#pragma thumb on

static inline Hash_02032468_Track_Init None_02032468(u32 v) { Hash_02032468_Track_Init h; *(u32 *)&h = v; return h; }
static inline void *Load_02032468(const char *name, void **texs, int numTex)
{
    return ((void * (*)(Hash_02032468_Track_Init, const char *, void **, BOOL, Hash_02032468_Track_Init, u8, u8))ModelData_LoadEx)((*(Hash_02032468_Track_Init *)&sTrackPackageKey), name, texs, numTex, None_02032468((u32)-1), 0, 0);
}

static inline int ToLower_02032468(int c)
{
    return (c < 0 || c >= 0x80) ? c : ((const u8 *)__upper_mapC)[c];
}

static inline u32 Rand_02032468_get(Random *r, u32 max)
{
    r->x = r->mul * r->x + r->add;
    if (max == 0) {
        return r->x >> 32;
    }
    return ((r->x >> 32) * max) >> 32;
}

BOOL Track_Init(Self_02032468_Track_Init *self, const char *name)
{
    char path[0x40];
    char buf[0x40];
    int last;
    int *res;
    void *tex;
    int np;
    int numTex;
    int cur;
    int r;
    int k;
    int pad;
    int j;
    int t;
    int n;
    int i;
    void *tex2;
    int li;

    Entity_Init((Entity *)self);
    NNS_GfdDumpFrmTexVramManager();
    OS_SPrintf(path, data_02106fa8, name);
    ((void (*)(void *, Hash_02032468_Track_Init, const char *))ResourceManager_LoadPackage)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)&sTrackPackageKey), path);
    for (i = 0; name[i] != 0 && name[i] != '_'; i++) {
        path[i] = ToLower_02032468(name[i]);
    }
    path[i] = 0;
    Hash_02032468_Track_Init theme(path);
    ((void (*)(void *, Hash_02032468_Track_Init, const char *))ResourceManager_LoadPackage)((*(void * *)&gResourceManager), Hash_02032468_Track_Init(data_02106fbc), data_02106fc8);
    res = ((int * (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_GetResource)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)&sTrackPackageKey), Hash_02032468_Track_Init(data_02106fe4));
    self->count = *res;
    self->f158 = -1;
    gHeapUseTemp = 1;
    tex = ((void * (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_GetCompressedResource)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)&sTrackPackageKey), Hash_02032468_Track_Init(data_02106ff0));
    tex2 = ((BOOL (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_HasResource)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)sTrackCommonPackageKey), theme) ? ((void * (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_GetCompressedResource)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)sTrackCommonPackageKey), theme) : 0;
    gHeapUseTemp = 0;
    DC_FlushRange(tex, ((u32 (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_GetDataSize)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)&sTrackPackageKey), Hash_02032468_Track_Init(data_02106ff0)));
    ((void (*)(void *, u32, u32))TexturePack_Upload)(tex, 0, 0);
    if (tex2 != 0) {
        ((void (*)(void *, u32, u32))TexturePack_Upload)(tex2, 0, 0);
    }
    if (((BOOL (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_HasResource)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)&sTrackPackageKey), Hash_02032468_Track_Init(data_02107000))) {
        void *m = ((void * (*)(Hash_02032468_Track_Init, const char *, void *, Hash_02032468_Track_Init, u8, u8))ModelData_Load)((*(Hash_02032468_Track_Init *)&sTrackPackageKey), data_02107000, tex, Hash_02032468_Track_Init(), 0, 0);
        self->f194 = (Mdl_02032468 *)Model_Create(m);
        self->f194->fe = 0;
        self->f194->f2f = 0;
        self->f194->SetBufs(self->f4, self->f10, self->f34);
        if ((*(G64_02032468 * *)&gGameData)->fbd2 == 0) {
            RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)self->f194, 1);
        }
        if (m != 0) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)(*(void * *)&gAssetCache), (UnkStruct_020051b0_Obj *)m);
        }
    } else {
        self->f194 = 0;
    }
    void *texs[2];
    texs[0] = tex;
    texs[1] = tex2;
    numTex = tex2 != 0 ? 2 : 1;
    for (i = 0; i < self->count; i++) {
        void *m;
        OS_SPrintf(buf, data_02107010, i + 1);
        m = ((void * (*)(Hash_02032468_Track_Init, const char *, void **, BOOL, Hash_02032468_Track_Init, u8, u8))ModelData_LoadEx)((*(Hash_02032468_Track_Init *)&sTrackPackageKey), buf, texs, numTex, None_02032468((u32)-1), 0, 0);
        self->f54[i] = (Mdl_02032468 *)Model_Create(m);
        self->f54[i]->f8 = i;
        self->f54[i]->fe = 0;
        self->f54[i]->SetFlags(0, 0);
        self->f54[i]->SetBufs(self->f4, self->f10, self->f34);
        if ((*(G64_02032468 * *)&gGameData)->fbd2 == 0) {
            RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)self->f54[i], 2);
        }
        if (m != 0) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)(*(void * *)&gAssetCache), (UnkStruct_020051b0_Obj *)m);
        }
        OS_SPrintf(buf, data_02107018, i + 1);
        if (((BOOL (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_HasResource)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)&sTrackPackageKey), Hash_02032468_Track_Init(buf))) {
            m = Load_02032468(buf, texs, numTex);
            self->fd4[i] = (Mdl_02032468 *)Model_Create(m);
            self->fd4[i]->fe = 0;
            self->fd4[i]->SetFlags(0, 0);
            self->fd4[i]->f44 = 0x800;
            self->fd4[i]->SetBufs(self->f4, self->f10, self->f34);
            if ((*(G64_02032468 * *)&gGameData)->fbd2 == 0) {
                RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)self->fd4[i], 2);
            }
            if (m != 0) {
                AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)(*(void * *)&gAssetCache), (UnkStruct_020051b0_Obj *)m);
            }
        } else {
            self->fd4[i] = 0;
        }
    }
    res++;
    self->f15c = res;
    res += self->count;
    np = *res;
    res++;
    if (np != 0 && (*(G64_02032468 * *)&gGameData)->fbd2 == 0) {
        for (self->numObjs = 0; self->numObjs < np; self->numObjs++) {
            Params_02032468_Track_Init p;
            char nm[0x40];
            p.f8 = 0;
            p.tex = 0;
            p.numTex = 1;
            p.f14 = 0;
            p.f18 = 0;
            p.pkg = (*(Consts_02032468_Track_Init *)data_02106ea8).f14;
            p.numTex = 1;
            OS_SPrintf(nm, data_02107024, self->numObjs);
            p.name = nm;
            p.tex = tex;
            p.f18 = (self->numObjs & 1) ? 0 : 0x800;
            self->objs[self->numObjs] = ((Mdl_02032468 * (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init, Params_02032468_Track_Init *))EntityManager_CreateEntity)((*(void * *)&data_027e0060), Hash_02032468_Track_Init(data_0210701c), Hash_02032468_Track_Init(), &p);
            self->objs[self->numObjs]->u.sub->f8 = *res;
            self->objs[self->numObjs]->u.sub->SetFlags(0, 1);
            self->objs[self->numObjs]->SetScale(Vec_02032468(0x8000, 0x8000, 0x8000));
            res++;
        }
    }
    if (tex2 != 0) {
        ((int (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_ReleaseResource)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)sTrackCommonPackageKey), theme);
    }
    ((int (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_ReleaseResource)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)&sTrackPackageKey), Hash_02032468_Track_Init(data_02106ff0));
    Heap_ResetTemp();
    ((void (*)(Self_02032468_Track_Init *, int))Track_SetVisibleSection)(self, 0);
    NNS_GfdDumpFrmTexVramManager();
    {
        u8 *p = (u8 *)((void * (*)(void *, Hash_02032468_Track_Init, Hash_02032468_Track_Init))ResourceManager_GetCompressedResource)((*(void * *)&gResourceManager), (*(Hash_02032468_Track_Init *)&sTrackPackageKey), Hash_02032468_Track_Init(data_0210702c));
        self->f230 = (Bounds_02032468 *)p;
        p += 0x10;
        for (j = 0; j < 48; j++) {
            for (k = 0; k < 48; k++) {
                Cell_02032468 *c = (Cell_02032468 *)p;
                self->f254[k][j] = c;
                if (c->h0 != 0) {
                    c->f8 = (u16 *)(c + 1);
                    c->fc = (u16 *)(c + 1) + c->h2;
                    c->f10 = (u16 *)(c + 1) + (c->h2 + c->h4);
                }
                pad = 0;
                if (c->h0 & 1) {
                    pad = 2;
                }
                p = p + sizeof(Cell_02032468) + c->h0 * 2 + pad;
            }
        }
        self->f23c = ((fx32 (*)(fx32, fx32))FX_Div)(self->f230->x1 - self->f230->x0, 0x30000);
        self->f240 = ((fx32 (*)(fx32, fx32))FX_Div)(self->f230->z1 - self->f230->z0, 0x30000);
        self->f244 = FX_InvFx64c(self->f23c);
        self->f24c = FX_InvFx64c(self->f240);
        n = *(int *)p;
        p += 4;
        self->f238 = p;
        p += n * 16;
        n = *(int *)p;
        p += 4;
        self->f234 = p;
        p += n * 12;
        (*(Self_02032468_Track_Init * *)&gCollisionTrack) = self;
        self->path = (Path_02032468_Track_Init *)p;
        *(u32 *)&self->path->nodes += (u32)self->path;
        *(u32 *)&self->path->segs += (u32)self->path;
        *(u32 *)&self->path->links += (u32)self->path;
        for (i = 0; i < self->path->numNodes; i++) {
            self->path->nodes[i].c = 0xf;
        }
    }
    {
        char xml[0x40];
        AudioUtil_SPrintf(xml, data_02107038, name);
        ((int (*)(const char *))STAudio_LoadXml)(xml);
        if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 0) {
            do {
                r = Rand_02032468_get(&data_0211514c, 3);
                t = r + kThemeFirstMusic[(*(G94_02032468 * *)&gTrackTable)->tab[(*(G94_02032468 * *)&gTrackTable)->idx].f18];
            } while (!((BOOL (*)(u8 *, int))SaveData_IsMusicOwned)((*(G64_02032468 * *)&gGameData)->f174, t) && r != 0);
        } else {
            t = kThemeFirstMusic[(*(G94_02032468 * *)&gTrackTable)->tab[(*(G94_02032468 * *)&gTrackTable)->idx].f18];
        }
        self->f50 = kMusicIds[t];
    }
    {
        Path_02032468_Track_Init *p = self->path;
        last = p->segs[0].count - 1;
        self->length = p->nodes[last].dist;
        self->length += ((fx32 (*)(const Vec_02032468 *, const Vec_02032468 *))VEC_Distance)(&p->nodes[0].pos, &p->nodes[last].pos);
    }
    cur = Prev_02032468(self, self->path->segs->start);
    for (li = 0; li < 6; li += 2) {
        cur = Prev_02032468(self, cur);
        self->f198[li] = Edge_02032468(self, cur, (*(Consts_02032468_Track_Init *)data_02106ea8).f4) + Vec_02032468(0, 0x14000, 0);
        self->f198[li + 1] = Edge_02032468(self, cur, (*(Consts_02032468_Track_Init *)data_02106ea8).f0) + Vec_02032468(0, 0x14000, 0);
        self->f1e0[li] = Dir_02032468(self, cur);
        self->f1e0[li + 1] = self->f1e0[li].Norm();
        Vec_02032468 d = Scale_02032468(self->f1e0[li], (*(Consts_02032468_Track_Init *)data_02106ea8).fc);
        self->f198[li + 1] -= d;
        self->f228[li] = 0;
        self->f228[li + 1] = 0;
    }
    return TRUE;
}

#pragma thumb reset

struct Obj_02032f64 {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x40];
    NameHash key;
};

extern "C" {

}

#pragma thumb on

static inline NameHash MakeHash_02032f64(const char *s)
{
    NameHash h;
    h.hash = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline NameHash GetKey_02032f64(Obj_02032f64 *o)
{
    NameHash h;
    h.hash = o->key.hash;
    return h;
}

static inline void Delete_02032f64(Obj_02032f64 *o)
{
    if (o != 0) {
        o->f1();
    }
}

Track *Track_dtor(Track *self)
{
    s32 i;

    self->base.vtable = (const struct Entity_vtbl *)Track_vtable;
    gCollisionTrack = 0;
    *(*(s32 * *)&gTrackTable) = -1;
    ResourceManager_ReleaseResource(gResourceManager, sTrackPackageKey, MakeHash_02032f64(data_0210702c));
    ResourceManager_ReleaseResource(gResourceManager, sTrackPackageKey, MakeHash_02032f64(data_02106fe4));
    for (i = 0; i < self->propCount; i++) {
        ((void (*)(void *, NameHash))EntityManager_DestroyEntity)(data_027e0060, GetKey_02032f64((Obj_02032f64 *)self->props[i]));
    }
    for (i = 0; i < self->sectionCount; i++) {
        Delete_02032f64((Obj_02032f64 *)self->sections[i]);
        Delete_02032f64(*(Obj_02032f64 **)((u8 *)self->overlays + i * 4));
    }
    Delete_02032f64((Obj_02032f64 *)self->distantObjects);
    ResourceManager_UnloadPackage(gResourceManager, sTrackPackageKey);
    _ZdaPv(self->fogAreas);
    self->fogAreas = 0;
    Entity_dtorBase((u8 *)self);
    return self;
}

#pragma thumb reset

struct Obj_02033064 {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x40];
    NameHash key;
};

extern "C" {

}

#pragma thumb on

static inline NameHash MakeHash_02033064(const char *s)
{
    NameHash h;
    h.hash = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline NameHash GetKey_02033064(Obj_02033064 *o)
{
    NameHash h;
    h.hash = o->key.hash;
    return h;
}

static inline void Delete_02033064(Obj_02033064 *o)
{
    if (o != 0) {
        o->f1();
    }
}

Track *Track_deletingDtor(Track *self)
{
    s32 i;

    self->base.vtable = (const struct Entity_vtbl *)Track_vtable;
    gCollisionTrack = 0;
    *(*(s32 * *)&gTrackTable) = -1;
    ResourceManager_ReleaseResource(gResourceManager, sTrackPackageKey, MakeHash_02033064(data_0210702c));
    ResourceManager_ReleaseResource(gResourceManager, sTrackPackageKey, MakeHash_02033064(data_02106fe4));
    for (i = 0; i < self->propCount; i++) {
        ((void (*)(void *, NameHash))EntityManager_DestroyEntity)(data_027e0060, GetKey_02033064((Obj_02033064 *)self->props[i]));
    }
    for (i = 0; i < self->sectionCount; i++) {
        Delete_02033064((Obj_02033064 *)self->sections[i]);
        Delete_02033064(*(Obj_02033064 **)((u8 *)self->overlays + i * 4));
    }
    Delete_02033064((Obj_02033064 *)self->distantObjects);
    ResourceManager_UnloadPackage(gResourceManager, sTrackPackageKey);
    _ZdaPv(self->fogAreas);
    self->fogAreas = 0;
    Entity_dtorBase((u8 *)self);
    _ZdlPv(self);
    return self;
}

void Track_SetVisibleSection(UnkStruct_02033168 *p, s32 sel)
{
    s32 i;
    if (p->f158 == sel)
        return;
    p->f158 = sel;
    for (i = 0; i < p->f154; i++) {
        if (i == sel) {
            RenderList_SetLayer((RenderList *)(*(Mgr_02033168 * *)&gRenderList), (Drawable *)p->f54[i], 0);
            if (p->fd4[i] != NULL)
                RenderList_SetLayer((RenderList *)(*(Mgr_02033168 * *)&gRenderList), p->fd4[i], 0);
            (*(Mgr_02033168 * *)&gRenderList)->f2018[i] = 1;
            if (p->fd4[i] != NULL)
                p->fd4[i]->visible = 0;
        } else if ((p->f15c[sel] >> i) & 1) {
            RenderList_SetLayer((RenderList *)(*(Mgr_02033168 * *)&gRenderList), (Drawable *)p->f54[i], 2);
            if (p->fd4[i] != NULL)
                RenderList_SetLayer((RenderList *)(*(Mgr_02033168 * *)&gRenderList), p->fd4[i], 2);
            (*(Mgr_02033168 * *)&gRenderList)->f2018[i] = 1;
            if (p->fd4[i] != NULL)
                p->fd4[i]->visible = 0;
        } else {
            RenderList_SetLayer((RenderList *)(*(Mgr_02033168 * *)&gRenderList), (Drawable *)p->f54[i], 2);
            if (p->fd4[i] != NULL)
                RenderList_SetLayer((RenderList *)(*(Mgr_02033168 * *)&gRenderList), p->fd4[i], 2);
            (*(Mgr_02033168 * *)&gRenderList)->f2018[i] = 0;
            if (p->fd4[i] != NULL)
                p->fd4[i]->visible = 1;
        }
    }
}

static inline fx32 FxMul_02033264(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void ScaleColor_02033264(TrackNameMapEntry *v, u16 c, fx32 s)
{
    ((fx32 *)v)[0] = FxMul_02033264((c & 0x1f) << 12, s);
    ((fx32 *)v)[1] = FxMul_02033264(((c & 0x3e0) >> 5) << 12, s);
    ((fx32 *)v)[2] = FxMul_02033264(((c & 0x7c00) >> 10) << 12, s);
}

static inline u16 Blend_02033264(u16 own, u16 src, fx32 t)
{
    TrackNameMapEntry c, b, a;
    ScaleColor_02033264(&a, src, 0x1000 - t);
    ScaleColor_02033264(&b, own, t);
    ((fx32 *)&c)[2] = b.difficulty + a.difficulty;
    ((fx32 *)&c)[1] = b.theme + a.theme;
    ((fx32 *)&c)[0] = (s32)b.nameHash + (s32)a.nameHash;
    return (u16)(((s32)c.nameHash >> 12) | ((c.theme >> 12) << 5) | ((c.difficulty >> 12) << 10));
}

void Track_Update(Track *o)
{
    s32 t;
    fx32 own, src;
    FogArea *s;
    if (*(volatile s32 *)&o->fogBlend == 0 || o->fogAreaCount == 0) {
        return;
    }
    o->fogBlend -= 0x66;
    if (o->fogBlend <= (*(UnkD_02033264 *)data_02106ea8).f8) {
        o->fogBlend = 0;
        s = &o->fogAreas[o->fogAreaIndex];
        o->currentFog.clearColour = s->clearColour;
        o->currentFog.fogEnabled = s->fogEnabled;
        o->currentFog.fogColour = s->fogColour;
        o->currentFog.fogOffset = s->fogOffset;
        o->currentFog.fogSlope = s->fogSlope;
        Display_SetFog(gDisplay, (void *)o->currentFog.fogEnabled, o->currentFog.fogColour, o->currentFog.fogOffset, o->currentFog.fogSlope);
        Display_SetClearColor((s32)gDisplay, o->currentFog.clearColour);
        return;
    }
    o->currentFog.clearColour = Blend_02033264(o->previousFog.clearColour, o->fogAreas[o->fogAreaIndex].clearColour, o->fogBlend);
    o->currentFog.fogColour = Blend_02033264(o->previousFog.fogColour, o->fogAreas[o->fogAreaIndex].fogColour, o->fogBlend);
    if (o->previousFog.fogEnabled) {
        own = o->previousFog.fogOffset << 12;
    } else {
        own = gDisplay->farClip * 5;
    }
    s = &o->fogAreas[o->fogAreaIndex];
    if (s->fogEnabled) {
        src = s->fogOffset << 12;
    } else {
        src = gDisplay->farClip * 5;
    }
    src = FX_Mul(src, 0x1000 - o->fogBlend);
    own = FX_Mul(own, o->fogBlend);
    o->currentFog.fogOffset = (own + src) >> 12;
    src = FX_Mul(o->fogAreas[o->fogAreaIndex].fogSlope << 12, 0x1000 - o->fogBlend);
    own = FX_Mul(o->previousFog.fogSlope << 12, o->fogBlend);
    o->currentFog.fogSlope = (own + src) >> 12;
    o->currentFog.fogEnabled = (o->previousFog.fogEnabled || o->fogAreas[o->fogAreaIndex].fogEnabled) ? 1 : 0;
    Display_SetFog(gDisplay, (void *)o->currentFog.fogEnabled, o->currentFog.fogColour, o->currentFog.fogOffset, o->currentFog.fogSlope);
    Display_SetClearColor((s32)gDisplay, o->currentFog.clearColour);
}
#pragma thumb reset

static inline void SetScale_02033668(VecFx32 *v)
{
    s32 *a = (s32 *)v;
    s32 y = a[1], z = a[2], x = a[0];
    (*(G_027e011c_02033668 *)&data_027e011c).f38 = x >> 3;
    (*(G_027e011c_02033668 *)&data_027e011c).f3c = y >> 3;
    (*(G_027e011c_02033668 *)&data_027e011c).f40 = z >> 3;
}

static inline void SetTrans_02033668(VecFx32 *v)
{
    s32 *a = (s32 *)v;
    s32 y = a[1], z = a[2], x = a[0];
    (*(G_027e011c_02033668 *)&data_027e011c).f2c = x >> 3;
    (*(G_027e011c_02033668 *)&data_027e011c).f30 = y >> 3;
    (*(G_027e011c_02033668 *)&data_027e011c).f34 = z >> 3;
}

static inline void Shr9_02033668(s32 *out, const VecFx32 *v)
{
    s32 z = v->z >> 9;
    s32 y = v->y >> 9;
    s32 x = v->x >> 9;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_02033668(s32 *out, const VecFx32 *a, const VecFx32 *b)
{
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Color_02033668(u32 c)
{
    *(vu32 *)0x04000480 = c;
}

static inline void Vtx_02033668(s16 x, s16 y, s16 z)
{
    *(vu32 *)0x0400048c = (u32)(u16)x | ((u32)(u16)y << 16);
    *(vu32 *)0x0400048c = (u32)(u16)z;
}

#pragma thumb on

void Track_Draw(Obj_02033668 *o)
{
    VecFx32 p0;
    VecFx32 p1;
    VecFx32 p2;
    VecFx32 scale;
    VecFx32 s1;
    VecFx32 s2;
    u32 c0;
    s32 x0;
    s32 x1;
    s32 z1;
    s32 z0;
    s32 x;
    u16 *ids;
    s32 i;
    u32 c1;
    u32 c2;
    Tri_02033668 *tri;
    s32 cx;
    s32 cz;

    if ((*(u8 * *)&gGameData)[0xbd2] == 0) {
        return;
    }
    scale.x = 0x1000000;
    scale.y = 0x1000000;
    scale.z = 0x1000000;
    SetScale_02033668(&scale);
    MI_Copy36B(((u8 *)&kMtx33Identity), data_027e0124);
    SetTrans_02033668(&gVecZero);
    G3dState_Flush();
    NNS_G3dGeFlushBuffer();
    *(vu32 *)0x040004a4 = 0x011f00c0;
    *(vu32 *)0x040004a8 = 0x900000;
    *(vu32 *)0x040004c4 = 0;
    cx = FX_Mul32x64c(gRenderList->view.eye.x - o->f230->x, *(s64 *)o->f244) >> 12;
    cz = FX_Mul32x64c(gRenderList->view.eye.z - o->f230->z, *(s64 *)o->f24c) >> 12;
    x0 = cx - 4;
    z0 = cz - 4;
    x1 = cx + 4;
    z1 = cz + 4;
    if (x0 < 0) {
        x0 = 0;
    }
    if (x0 >= 48) {
        x0 = 47;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    if (z0 >= 48) {
        z0 = 47;
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (x1 >= 48) {
        x1 = 47;
    }
    if (z1 < 0) {
        z1 = 0;
    }
    if (z1 >= 48) {
        z1 = 47;
    }
    *(vu32 *)0x04000500 = 0;
    for (; z0 <= z1; z0++) {
        for (x = x0; x <= x1; x++) {
            List_02033668 *list;
            ids = o->grid[x][z0]->idx;
            list = o->grid[x][z0];
            for (i = 0; i < list->n; i++) {
                tri = &o->tris[ids[i]];
                switch (1 << ((tri->attr & 0xff00) >> 8)) {
                case 1:
                    c0 = 0x7ed6;
                    c1 = 0x7def;
                    c2 = 0x7d08;
                    break;
                case 2:
                    c0 = 0x1f;
                    c1 = 0x16;
                    c2 = 0xf;
                    break;
                case 4:
                    c0 = 0x7c1f;
                    c1 = 0x5816;
                    c2 = 0x3c0f;
                    break;
                default:
                    c0 = 0x3e0;
                    c1 = 0x2c0;
                    c2 = 0x1e0;
                    break;
                }
                Shr9_02033668((s32 *)&p0, &gCollisionTrack->vertices[tri->v[0]]);
                Add_02033668((s32 *)&s1, &gCollisionTrack->vertices[tri->v[0]], &gCollisionTrack->vertices[tri->v[1]]);
                Shr9_02033668((s32 *)&p1, &s1);
                Add_02033668((s32 *)&s2, &gCollisionTrack->vertices[tri->v[0]], &gCollisionTrack->vertices[tri->v[2]]);
                Shr9_02033668((s32 *)&p2, &s2);
                Color_02033668(c0);
                Vtx_02033668(p0.x, p0.y, p0.z);
                Color_02033668(c1);
                Vtx_02033668(p1.x, p1.y, p1.z);
                Color_02033668(c2);
                Vtx_02033668(p2.x, p2.y, p2.z);
            }
        }
    }
    *(vu32 *)0x04000504 = 0;
}

#pragma thumb reset

#define ABS_020339e8(a) ((a) < 0 ? -(a) : (a))
#define MAX_020339e8(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on
static inline s32 dist_020339e8(const Vec_020339e8 *a, const Vec_020339e8 *b)
{
    s32 dx = ABS_020339e8(a->x - b->x);
    s32 dy = ABS_020339e8(a->y - b->y);
    s32 dz = ABS_020339e8(a->z - b->z);
    return MAX_020339e8(dx, MAX_020339e8(dy, dz));
}

s32 Track_FindNearestPathNode(Track *o, Vec_020339e8 *v)
{
    TrackPath *p;
    s32 minv;
    s32 best;
    s32 i;
    s32 d;
    minv = 0x7fffffff;
    best = -1;
    i = 0;
    p = o->path;
    for (; i < p->nodeCount; i++) {
        d = dist_020339e8(v, &(*(Vec_020339e8 *)&p->nodes[i].pos));
        if (d < minv) {
            minv = d;
            best = i;
        }
    }
    return best;
}

void Track_FinishPath(UnkObj_02033a64 *o) {
    s32 i;
    s32 dval;
    s32 cval;
    BOOL on;
    {
        s32 i;
        for (i = 0; i < o->path->m; i++) {
            o->path->ents[o->path->list[i].idx].flags |= (u16)8;
        }
    }
    dval = 0;
    cval = 0xf;
    on = FALSE;
    {
    s32 i;
    for (i = 0; i < o->path->n; i++) {
        PathNode *e = &o->path->ents[i];
        s32 t;
        if (e->flags & 4) {
            if (!on) {
                on = TRUE;
            } else {
                on = FALSE;
            }
        }
        if (on) {
            e->flags |= (u16)4;
        }
        e = &o->path->ents[i];
        t = e->zone;
        if (t == 6) {
            dval = 0;
        } else if (t != 0) {
            dval = t;
        }
        e->zone = dval;
        e = &o->path->ents[i];
        if (e->segment == 0) {
            if (e->fogArea != 0xf) {
                cval = e->fogArea;
            }
            e->fogArea = cval;
        }
    }
    }
    {
    s32 i;
    for (i = 0; i < o->path->n; i++) {
        PathNode *e = &o->path->ents[i];
        if (e->segment == 0 && e->fogArea == 0xf) {
            e->fogArea = cval;
        }
    }
    }
    if (o->f160 != 0) {
        FogArea *s = o->f168;
        o->h16c = s->clearColour;
        o->b16e = s->fogEnabled;
        o->h170 = s->fogColour;
        o->f174 = s->fogOffset;
        o->f178 = s->fogSlope;
        Display_SetFog(gDisplay, (void *)o->b16e, o->h170, o->f174, o->f178);
        Display_SetClearColor((s32)gDisplay, o->h16c);
    }
    {
        TrackTable *g = gTrackTable;
        TrackInfoMapEntry *e = &g->infos.entries[g->current];
        if (e->info.theme == 2 && e->info.difficulty == 0) {
            s32 i;
            for (i = 0x77; i < 0x7d; i++) {
                o->path->ents[i].width = 2000;
            }
        }
    }
}

void Track_PlayIntroMusic(void) {
    s32 t0 = NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c));
    if (t0 != 3) {
        s32 t1 = STAudio_GetManager();
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x60))(t1, 0x22);
    }
}

s32 Track_GetNextPathNode(Track *o, s32 i)
{
    TrackPath *p = o->path;
    s32 seg = p->nodes[i].segment;
    s32 next = i + 1;
    s32 start = p->segments[seg].start;
    s32 k;
    s32 n;
    if (next >= start + p->segments[seg].count) {
        n = p->linkCount;
        for (k = 0; k < n; k++) {
            if (i == p->links[k].from) {
                return p->links[k].to;
            }
        }
        return start;
    }
    return next;
}

#pragma optimization_level 3
s32 Track_GetPrevPathNode(Track *o, int i)
{
    s32 k;
    s32 n;
    s32 start;
    s32 prev;
    s32 seg;
    TrackPath *p;

    p = o->path;
    seg = p->nodes[i].segment;
    prev = i - 1;
    start = p->segments[seg].start;
    if (prev < start) {
        n = p->linkCount;
        for (k = 0; k < n; k++) {
            if (i == p->links[k].to) {
                return p->links[k].from;
            }
        }
        return start + o->path->segments[seg].count - 1;
    }
    return prev;
}
#pragma thumb reset
#pragma optimization_level reset

#define ABS_02033d10(x) ((x) < 0 ? -(x) : (x))
#define MAX_02033d10(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on

static inline s32 Dist_02033d10(const Vec_02033d10 *a, const Vec_02033d10 *b) {
    s32 dx = ABS_02033d10(a->x - b->x);
    s32 dy = ABS_02033d10(a->y - b->y);
    s32 dz = ABS_02033d10(a->z - b->z);
    return MAX_02033d10(dx, MAX_02033d10(dy, dz));
}

static inline TrackPath *GetPath_02033d10(Track *p) {
    return p->path;
}

/* Appends an entry and stores its index in the nearest segment-0 path node. */
void Track_AddFogArea(Track *p, Vec_02033d10 *pos, u16 a, u8 b, u16 c, s32 d, s32 e) {
    FogArea *ent;
    int i; /* int, not s32: changes register allocation */
    s32 minv;
    s32 dist;
    s32 best;
    TrackPath *path;
    s32 n;

    p->fogAreaCount++;
    ent = &p->fogAreas[p->fogAreaCount - 1];
    ent->clearColour = a;
    ent->fogEnabled = b;
    ent->fogColour = c;
    ent->fogOffset = d;
    ent->fogSlope = e;
    n = p->fogAreaCount - 1;
    minv = 0x7fffffff;
    best = -1;
    i = 0;
    path = GetPath_02033d10(p);
    for (; i < path->nodeCount; i++) {
        if (path->nodes[i].segment == 0) {
            dist = Dist_02033d10(pos, &(*(Vec_02033d10 *)&path->nodes[i].pos));
            if (dist < minv) {
                minv = dist;
                best = i;
            }
        }
    }
    path->nodes[best].fogArea = (u16)n;
}

void Track_SelectFogArea(s32 p0, s32 p1) {
    s32 t0 = ((u32)(*(u16 *)((u8 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x2658) + ((s32)p1 << 5)) + 0x1a) << 0x13) >> 0x1c);
    if (t0 != *(u32 *)((u8 *)p0 + 0x18c)) {
        if (t0 != 0xf) {
            *(u32 *)((u8 *)p0 + 0x18c) = t0;
            *(u16 *)((u8 *)p0 + 0x17c) = *(u16 *)((u8 *)p0 + 0x16c);
            *(u8 *)((u8 *)p0 + 0x17e) = *(u8 *)((u8 *)p0 + 0x16e);
            *(u16 *)((u8 *)p0 + 0x180) = *(u16 *)((u8 *)p0 + 0x170);
            *(u32 *)((u8 *)p0 + 0x184) = *(u32 *)((u8 *)p0 + 0x174);
            *(u32 *)((u8 *)p0 + 0x188) = *(u32 *)((u8 *)p0 + 0x178);
            *(u32 *)((u8 *)p0 + 0x190) = 0x1000;
        }
    }
}

void Track_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sTrackTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sTrackTypeHash, (const s8 *)data_02106efc);
        *(u32 *)sTrackTypeHash = t0;
        *(u32 *)sTrackTypeHashGuard = (*(u32 *)sTrackTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sTrackTypeHash;
}

#pragma thumb reset

