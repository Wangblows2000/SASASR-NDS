// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02032468;
extern "C" u32 NameHash_FromString(Hash_02032468 *h, const char *s);

struct Hash_02032468 {
    u32 v;
    Hash_02032468() { v = (u32)-1; }
    Hash_02032468(const char *s) { v = NameHash_FromString(this, s); }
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

extern "C" void VEC_Normalize(const Vec_02032468 *src, Vec_02032468 *dst);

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

struct Node_02032468 {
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

struct Seg_02032468 {
    int start;
    int count;
};

struct Link_02032468 {
    int from;
    int to;
};

struct Path_02032468 {
    Node_02032468 *nodes;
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

struct Params_02032468 {
    Hash_02032468 pkg;
    const char *name;
    void *f8;
    void *tex;
    int numTex;
    u8 f14;
    int f18;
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

struct Self_02032468 {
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
    Path_02032468 *path;
    Mdl_02032468 *objs[48];
    int numObjs;
    fx32 length;
};

static inline int Prev_02032468(Self_02032468 *o, const int &i)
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

static inline int Next_02032468(Self_02032468 *o, int i)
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
    VEC_Normalize(this, this);
    return *this;
}

static inline Vec_02032468 Edge_02032468(Self_02032468 *o, int i, fx32 k)
{
    const SVec_02032468 &s = o->path->nodes[i].side;
    const Vec_02032468 &p = o->path->nodes[i].pos;
    return s * k + p;
}

static inline Vec_02032468 Dir_02032468(Self_02032468 *o, int i)
{
    return o->path->nodes[Next_02032468(o, i)].pos - o->path->nodes[i].pos;
}

struct Consts_02032468 {
    fx32 f0;
    fx32 f4;
    fx32 f8;
    fx32 fc;
    Hash_02032468 f10; /* sTrackCommonPackageKey */
    Hash_02032468 f14; /* sTrackPackageKey */
};

struct Rand_02032468 {
    u64 x;
    u64 mul;
    u64 add;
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

extern "C" {
extern Consts_02032468 data_02106ea8;
extern Hash_02032468 sTrackCommonPackageKey;
extern Hash_02032468 sTrackPackageKey;
extern const int kThemeFirstMusic[];
extern const int kMusicIds[];
extern const char data_02106fa8[];
extern const char data_02106fbc[];
extern const char data_02106fc8[];
extern const char data_02106fe4[];
extern const char data_02106ff0[];
extern const char data_02107000[];
extern const char data_02107010[];
extern const char data_02107018[];
extern const char data_0210701c[];
extern const char data_02107024[];
extern const char data_0210702c[];
extern const char data_02107038[];
extern const u8 __upper_mapC[];
extern void *gAssetCache;
extern void *gResourceManager;
extern Self_02032468 *gCollisionTrack;
extern u8 gHeapUseTemp;
extern Rand_02032468 data_0211514c;
extern void *data_027e0060;
extern G64_02032468 *gGameData;
extern G94_02032468 *gTrackTable;
extern void *gRenderList;
extern void *data_027e018c;

BOOL Entity_Init(void *o);
void NNS_GfdDumpFrmTexVramManager(void);
int OS_SPrintf(char *dst, const char *fmt, ...);
void ResourceManager_LoadPackage(void *mgr, Hash_02032468 key, const char *path);
u32 NameHash_FromString(Hash_02032468 *h, const char *s);
int *ResourceManager_GetResource(void *mgr, Hash_02032468 a, Hash_02032468 b);
void *ResourceManager_GetCompressedResource(void *mgr, Hash_02032468 a, Hash_02032468 b);
BOOL ResourceManager_HasResource(void *mgr, Hash_02032468 a, Hash_02032468 b);
u32 ResourceManager_GetDataSize(void *mgr, Hash_02032468 a, Hash_02032468 b);
void DC_FlushRange(void *p, u32 size);
void TexturePack_Upload(void *p, u32 a, u32 b);
void *ModelData_Load(Hash_02032468 a, const char *b, void *c, Hash_02032468 d, u8 e, u8 f);
Mdl_02032468 *Model_Create(void *res);
void RenderList_Add(void *m, Mdl_02032468 *p, int mode);
int AssetCache_Release(void *mgr, void *p);
void *ModelData_LoadEx(Hash_02032468 a, const char *name, void **c, BOOL hasC, Hash_02032468 d, u8 e, u8 f);
Mdl_02032468 *EntityManager_CreateEntity(void *g, Hash_02032468 h, Hash_02032468 n, Params_02032468 *p);
int ResourceManager_ReleaseResource(void *mgr, Hash_02032468 a, Hash_02032468 b);
void Heap_ResetTemp(void);
void Track_SetVisibleSection(Self_02032468 *p, int sel);
fx32 FX_Div(fx32 a, fx32 b);
s64 FX_InvFx64c(fx32 x);
void AudioUtil_SPrintf(char *dst, const char *fmt, ...);
int STAudio_LoadXml(const char *name);
int NetManager_GetLinkType(void *p);
BOOL SaveData_IsMusicOwned(u8 *o, int i);
fx32 VEC_Distance(const Vec_02032468 *a, const Vec_02032468 *b);
void VEC_Normalize(const Vec_02032468 *src, Vec_02032468 *dst);
BOOL Track_Init(Self_02032468 *self, const char *name);
}

#pragma thumb on

static inline Hash_02032468 None_02032468(u32 v) { Hash_02032468 h; *(u32 *)&h = v; return h; }
static inline void *Load_02032468(const char *name, void **texs, int numTex)
{
    return ModelData_LoadEx(sTrackPackageKey, name, texs, numTex, None_02032468((u32)-1), 0, 0);
}

static inline int ToLower_02032468(int c)
{
    return (c < 0 || c >= 0x80) ? c : __upper_mapC[c];
}

static inline u32 Rand_02032468_get(Rand_02032468 *r, u32 max)
{
    r->x = r->mul * r->x + r->add;
    if (max == 0) {
        return r->x >> 32;
    }
    return ((r->x >> 32) * max) >> 32;
}

BOOL Track_Init(Self_02032468 *self, const char *name)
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

    Entity_Init(self);
    NNS_GfdDumpFrmTexVramManager();
    OS_SPrintf(path, data_02106fa8, name);
    ResourceManager_LoadPackage(gResourceManager, sTrackPackageKey, path);
    for (i = 0; name[i] != 0 && name[i] != '_'; i++) {
        path[i] = ToLower_02032468(name[i]);
    }
    path[i] = 0;
    Hash_02032468 theme(path);
    ResourceManager_LoadPackage(gResourceManager, Hash_02032468(data_02106fbc), data_02106fc8);
    res = ResourceManager_GetResource(gResourceManager, sTrackPackageKey, Hash_02032468(data_02106fe4));
    self->count = *res;
    self->f158 = -1;
    gHeapUseTemp = 1;
    tex = ResourceManager_GetCompressedResource(gResourceManager, sTrackPackageKey, Hash_02032468(data_02106ff0));
    tex2 = ResourceManager_HasResource(gResourceManager, sTrackCommonPackageKey, theme) ? ResourceManager_GetCompressedResource(gResourceManager, sTrackCommonPackageKey, theme) : 0;
    gHeapUseTemp = 0;
    DC_FlushRange(tex, ResourceManager_GetDataSize(gResourceManager, sTrackPackageKey, Hash_02032468(data_02106ff0)));
    TexturePack_Upload(tex, 0, 0);
    if (tex2 != 0) {
        TexturePack_Upload(tex2, 0, 0);
    }
    if (ResourceManager_HasResource(gResourceManager, sTrackPackageKey, Hash_02032468(data_02107000))) {
        void *m = ModelData_Load(sTrackPackageKey, data_02107000, tex, Hash_02032468(), 0, 0);
        self->f194 = Model_Create(m);
        self->f194->fe = 0;
        self->f194->f2f = 0;
        self->f194->SetBufs(self->f4, self->f10, self->f34);
        if (gGameData->fbd2 == 0) {
            RenderList_Add(gRenderList, self->f194, 1);
        }
        if (m != 0) {
            AssetCache_Release(gAssetCache, m);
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
        m = ModelData_LoadEx(sTrackPackageKey, buf, texs, numTex, None_02032468((u32)-1), 0, 0);
        self->f54[i] = Model_Create(m);
        self->f54[i]->f8 = i;
        self->f54[i]->fe = 0;
        self->f54[i]->SetFlags(0, 0);
        self->f54[i]->SetBufs(self->f4, self->f10, self->f34);
        if (gGameData->fbd2 == 0) {
            RenderList_Add(gRenderList, self->f54[i], 2);
        }
        if (m != 0) {
            AssetCache_Release(gAssetCache, m);
        }
        OS_SPrintf(buf, data_02107018, i + 1);
        if (ResourceManager_HasResource(gResourceManager, sTrackPackageKey, Hash_02032468(buf))) {
            m = Load_02032468(buf, texs, numTex);
            self->fd4[i] = Model_Create(m);
            self->fd4[i]->fe = 0;
            self->fd4[i]->SetFlags(0, 0);
            self->fd4[i]->f44 = 0x800;
            self->fd4[i]->SetBufs(self->f4, self->f10, self->f34);
            if (gGameData->fbd2 == 0) {
                RenderList_Add(gRenderList, self->fd4[i], 2);
            }
            if (m != 0) {
                AssetCache_Release(gAssetCache, m);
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
    if (np != 0 && gGameData->fbd2 == 0) {
        for (self->numObjs = 0; self->numObjs < np; self->numObjs++) {
            Params_02032468 p;
            char nm[0x40];
            p.f8 = 0;
            p.tex = 0;
            p.numTex = 1;
            p.f14 = 0;
            p.f18 = 0;
            p.pkg = data_02106ea8.f14;
            p.numTex = 1;
            OS_SPrintf(nm, data_02107024, self->numObjs);
            p.name = nm;
            p.tex = tex;
            p.f18 = (self->numObjs & 1) ? 0 : 0x800;
            self->objs[self->numObjs] = EntityManager_CreateEntity(data_027e0060, Hash_02032468(data_0210701c), Hash_02032468(), &p);
            self->objs[self->numObjs]->u.sub->f8 = *res;
            self->objs[self->numObjs]->u.sub->SetFlags(0, 1);
            self->objs[self->numObjs]->SetScale(Vec_02032468(0x8000, 0x8000, 0x8000));
            res++;
        }
    }
    if (tex2 != 0) {
        ResourceManager_ReleaseResource(gResourceManager, sTrackCommonPackageKey, theme);
    }
    ResourceManager_ReleaseResource(gResourceManager, sTrackPackageKey, Hash_02032468(data_02106ff0));
    Heap_ResetTemp();
    Track_SetVisibleSection(self, 0);
    NNS_GfdDumpFrmTexVramManager();
    {
        u8 *p = (u8 *)ResourceManager_GetCompressedResource(gResourceManager, sTrackPackageKey, Hash_02032468(data_0210702c));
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
        self->f23c = FX_Div(self->f230->x1 - self->f230->x0, 0x30000);
        self->f240 = FX_Div(self->f230->z1 - self->f230->z0, 0x30000);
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
        gCollisionTrack = self;
        self->path = (Path_02032468 *)p;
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
        STAudio_LoadXml(xml);
        if (NetManager_GetLinkType(data_027e018c) == 0) {
            do {
                r = Rand_02032468_get(&data_0211514c, 3);
                t = r + kThemeFirstMusic[gTrackTable->tab[gTrackTable->idx].f18];
            } while (!SaveData_IsMusicOwned(gGameData->f174, t) && r != 0);
        } else {
            t = kThemeFirstMusic[gTrackTable->tab[gTrackTable->idx].f18];
        }
        self->f50 = kMusicIds[t];
    }
    {
        Path_02032468 *p = self->path;
        last = p->segs[0].count - 1;
        self->length = p->nodes[last].dist;
        self->length += VEC_Distance(&p->nodes[0].pos, &p->nodes[last].pos);
    }
    cur = Prev_02032468(self, self->path->segs->start);
    for (li = 0; li < 6; li += 2) {
        cur = Prev_02032468(self, cur);
        self->f198[li] = Edge_02032468(self, cur, data_02106ea8.f4) + Vec_02032468(0, 0x14000, 0);
        self->f198[li + 1] = Edge_02032468(self, cur, data_02106ea8.f0) + Vec_02032468(0, 0x14000, 0);
        self->f1e0[li] = Dir_02032468(self, cur);
        self->f1e0[li + 1] = self->f1e0[li].Norm();
        Vec_02032468 d = Scale_02032468(self->f1e0[li], data_02106ea8.fc);
        self->f198[li + 1] -= d;
        self->f228[li] = 0;
        self->f228[li + 1] = 0;
    }
    return TRUE;
}

#pragma thumb reset
