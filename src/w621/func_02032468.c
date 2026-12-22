// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02032468;
extern "C" u32 func_0203b000(Hash_02032468 *h, const char *s);

struct Hash_02032468 {
    u32 v;
    Hash_02032468() { v = (u32)-1; }
    Hash_02032468(const char *s) { v = func_0203b000(this, s); }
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

extern "C" void func_020cdbe8(const Vec_02032468 *src, Vec_02032468 *dst);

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
    func_020cdbe8(this, this);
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
    Hash_02032468 f10; /* data_02106eb8 */
    Hash_02032468 f14; /* data_02106ebc */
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
extern Hash_02032468 data_02106eb8;
extern Hash_02032468 data_02106ebc;
extern const int data_02106ed0[];
extern const int data_02106f48[];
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
extern const u8 data_02102ddc[];
extern void *data_021145c4;
extern void *data_021145cc;
extern Self_02032468 *data_02114ed8;
extern u8 data_02114f5d;
extern Rand_02032468 data_0211514c;
extern void *data_027e0060;
extern G64_02032468 *data_027e0064;
extern G94_02032468 *data_027e0094;
extern void *data_027e0188;
extern void *data_027e018c;

BOOL func_0200ef1c(void *o);
void func_020c0904(void);
int func_020d680c(char *dst, const char *fmt, ...);
void func_02005810(void *mgr, Hash_02032468 key, const char *path);
u32 func_0203b000(Hash_02032468 *h, const char *s);
int *func_02005b18(void *mgr, Hash_02032468 a, Hash_02032468 b);
void *func_02005bbc(void *mgr, Hash_02032468 a, Hash_02032468 b);
BOOL func_02005f1c(void *mgr, Hash_02032468 a, Hash_02032468 b);
u32 func_02005e6c(void *mgr, Hash_02032468 a, Hash_02032468 b);
void func_020d752c(void *p, u32 size);
void func_0203abd8(void *p, u32 a, u32 b);
void *func_020383d0(Hash_02032468 a, const char *b, void *c, Hash_02032468 d, u8 e, u8 f);
Mdl_02032468 *func_02039478(void *res);
void func_02039b7c(void *m, Mdl_02032468 *p, int mode);
int func_020051b0(void *mgr, void *p);
void *func_02038420(Hash_02032468 a, const char *name, void **c, BOOL hasC, Hash_02032468 d, u8 e, u8 f);
Mdl_02032468 *func_0200f174(void *g, Hash_02032468 h, Hash_02032468 n, Params_02032468 *p);
int func_02005c60(void *mgr, Hash_02032468 a, Hash_02032468 b);
void func_0203830c(void);
void func_02033168(Self_02032468 *p, int sel);
fx32 func_020cd8e8(fx32 a, fx32 b);
s64 func_020cd900(fx32 x);
void func_02056fd8(char *dst, const char *fmt, ...);
int func_0205df18(const char *name);
int func_02042fb8(void *p);
BOOL func_02013224(u8 *o, int i);
fx32 func_020cdcfc(const Vec_02032468 *a, const Vec_02032468 *b);
void func_020cdbe8(const Vec_02032468 *src, Vec_02032468 *dst);
BOOL func_02032468(Self_02032468 *self, const char *name);
}

#pragma thumb on

static inline Hash_02032468 None_02032468(u32 v) { Hash_02032468 h; *(u32 *)&h = v; return h; }
static inline void *Load_02032468(const char *name, void **texs, int numTex)
{
    return func_02038420(data_02106ebc, name, texs, numTex, None_02032468((u32)-1), 0, 0);
}

static inline int ToLower_02032468(int c)
{
    return (c < 0 || c >= 0x80) ? c : data_02102ddc[c];
}

static inline u32 Rand_02032468_get(Rand_02032468 *r, u32 max)
{
    r->x = r->mul * r->x + r->add;
    if (max == 0) {
        return r->x >> 32;
    }
    return ((r->x >> 32) * max) >> 32;
}

BOOL func_02032468(Self_02032468 *self, const char *name)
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

    func_0200ef1c(self);
    func_020c0904();
    func_020d680c(path, data_02106fa8, name);
    func_02005810(data_021145cc, data_02106ebc, path);
    for (i = 0; name[i] != 0 && name[i] != '_'; i++) {
        path[i] = ToLower_02032468(name[i]);
    }
    path[i] = 0;
    Hash_02032468 theme(path);
    func_02005810(data_021145cc, Hash_02032468(data_02106fbc), data_02106fc8);
    res = func_02005b18(data_021145cc, data_02106ebc, Hash_02032468(data_02106fe4));
    self->count = *res;
    self->f158 = -1;
    data_02114f5d = 1;
    tex = func_02005bbc(data_021145cc, data_02106ebc, Hash_02032468(data_02106ff0));
    tex2 = func_02005f1c(data_021145cc, data_02106eb8, theme) ? func_02005bbc(data_021145cc, data_02106eb8, theme) : 0;
    data_02114f5d = 0;
    func_020d752c(tex, func_02005e6c(data_021145cc, data_02106ebc, Hash_02032468(data_02106ff0)));
    func_0203abd8(tex, 0, 0);
    if (tex2 != 0) {
        func_0203abd8(tex2, 0, 0);
    }
    if (func_02005f1c(data_021145cc, data_02106ebc, Hash_02032468(data_02107000))) {
        void *m = func_020383d0(data_02106ebc, data_02107000, tex, Hash_02032468(), 0, 0);
        self->f194 = func_02039478(m);
        self->f194->fe = 0;
        self->f194->f2f = 0;
        self->f194->SetBufs(self->f4, self->f10, self->f34);
        if (data_027e0064->fbd2 == 0) {
            func_02039b7c(data_027e0188, self->f194, 1);
        }
        if (m != 0) {
            func_020051b0(data_021145c4, m);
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
        func_020d680c(buf, data_02107010, i + 1);
        m = func_02038420(data_02106ebc, buf, texs, numTex, None_02032468((u32)-1), 0, 0);
        self->f54[i] = func_02039478(m);
        self->f54[i]->f8 = i;
        self->f54[i]->fe = 0;
        self->f54[i]->SetFlags(0, 0);
        self->f54[i]->SetBufs(self->f4, self->f10, self->f34);
        if (data_027e0064->fbd2 == 0) {
            func_02039b7c(data_027e0188, self->f54[i], 2);
        }
        if (m != 0) {
            func_020051b0(data_021145c4, m);
        }
        func_020d680c(buf, data_02107018, i + 1);
        if (func_02005f1c(data_021145cc, data_02106ebc, Hash_02032468(buf))) {
            m = Load_02032468(buf, texs, numTex);
            self->fd4[i] = func_02039478(m);
            self->fd4[i]->fe = 0;
            self->fd4[i]->SetFlags(0, 0);
            self->fd4[i]->f44 = 0x800;
            self->fd4[i]->SetBufs(self->f4, self->f10, self->f34);
            if (data_027e0064->fbd2 == 0) {
                func_02039b7c(data_027e0188, self->fd4[i], 2);
            }
            if (m != 0) {
                func_020051b0(data_021145c4, m);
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
    if (np != 0 && data_027e0064->fbd2 == 0) {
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
            func_020d680c(nm, data_02107024, self->numObjs);
            p.name = nm;
            p.tex = tex;
            p.f18 = (self->numObjs & 1) ? 0 : 0x800;
            self->objs[self->numObjs] = func_0200f174(data_027e0060, Hash_02032468(data_0210701c), Hash_02032468(), &p);
            self->objs[self->numObjs]->u.sub->f8 = *res;
            self->objs[self->numObjs]->u.sub->SetFlags(0, 1);
            self->objs[self->numObjs]->SetScale(Vec_02032468(0x8000, 0x8000, 0x8000));
            res++;
        }
    }
    if (tex2 != 0) {
        func_02005c60(data_021145cc, data_02106eb8, theme);
    }
    func_02005c60(data_021145cc, data_02106ebc, Hash_02032468(data_02106ff0));
    func_0203830c();
    func_02033168(self, 0);
    func_020c0904();
    {
        u8 *p = (u8 *)func_02005bbc(data_021145cc, data_02106ebc, Hash_02032468(data_0210702c));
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
        self->f23c = func_020cd8e8(self->f230->x1 - self->f230->x0, 0x30000);
        self->f240 = func_020cd8e8(self->f230->z1 - self->f230->z0, 0x30000);
        self->f244 = func_020cd900(self->f23c);
        self->f24c = func_020cd900(self->f240);
        n = *(int *)p;
        p += 4;
        self->f238 = p;
        p += n * 16;
        n = *(int *)p;
        p += 4;
        self->f234 = p;
        p += n * 12;
        data_02114ed8 = self;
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
        func_02056fd8(xml, data_02107038, name);
        func_0205df18(xml);
        if (func_02042fb8(data_027e018c) == 0) {
            do {
                r = Rand_02032468_get(&data_0211514c, 3);
                t = r + data_02106ed0[data_027e0094->tab[data_027e0094->idx].f18];
            } while (!func_02013224(data_027e0064->f174, t) && r != 0);
        } else {
            t = data_02106ed0[data_027e0094->tab[data_027e0094->idx].f18];
        }
        self->f50 = data_02106f48[t];
    }
    {
        Path_02032468 *p = self->path;
        last = p->segs[0].count - 1;
        self->length = p->nodes[last].dist;
        self->length += func_020cdcfc(&p->nodes[0].pos, &p->nodes[last].pos);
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
