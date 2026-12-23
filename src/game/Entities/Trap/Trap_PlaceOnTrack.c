// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_0203504c;

typedef struct {
    Vec_0203504c pos;
    s16 n[3];
    u8 pad12[0x20 - 0x12];
} Tri_0203504c;

typedef struct {
    Tri_0203504c *tris;
} TriTbl_0203504c;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_0203504c *f2658;
} World_0203504c;

typedef struct {
    Vec_0203504c pos;
    s32 fc;
    Vec_0203504c nrm;
    s32 f1c;
    s32 f20;
    u8 pad24[4];
} Hit_0203504c;

typedef struct { fx32 m[9]; } Mtx_0203504c;

typedef struct {
    u8 pad0[4];
    Vec_0203504c pos;
    union { Vec_0203504c rows[3]; Mtx_0203504c m; };
    u8 pad34[0x138 - 0x34];
    s32 f138;
    s32 f13c;
} Obj_0203504c;

extern "C" {
extern World_0203504c *gTrack;
extern s32 data_021071ac[];

s32 Track_FindNearestPathNode(World_0203504c *w, Vec_0203504c *pos);
s32 Track_GetNextPathNode(World_0203504c *w, s32 i);
BOOL Track_Raycast(World_0203504c *w, Vec_0203504c *start, Vec_0203504c *dir, s32 a, Hit_0203504c *hit, fx32 len);
void Entity_SetTrackSection(Obj_0203504c *self, s32 a);
void VEC_Normalize(const Vec_0203504c *in, Vec_0203504c *out);
void VEC_CrossProduct(const Vec_0203504c *a, const Vec_0203504c *b, Vec_0203504c *out);
}

static inline fx32 FxMul_0203504c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void FromS16_0203504c(s32 *out, const s16 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline void Add_0203504c(s32 *out, const Vec_0203504c *a, const Vec_0203504c *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Neg_0203504c(s32 *out, const Vec_0203504c *a)
{
    fx32 z = -a->z;
    fx32 y = -a->y;
    fx32 x = -a->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Scale_0203504c(s32 *out, const Vec_0203504c *v, fx32 s)
{
    fx32 z = FxMul_0203504c(v->z, s);
    fx32 y = FxMul_0203504c(v->y, s);
    fx32 x = FxMul_0203504c(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_0203504c(s32 *out, const Vec_0203504c *a, const Vec_0203504c *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline Vec_0203504c *Row_0203504c(Mtx_0203504c *m, int i)
{
    return (Vec_0203504c *)&m->m[i * 3];
}

#pragma thumb on

extern "C" void Trap_PlaceOnTrack(Obj_0203504c *self)
{
    World_0203504c **wp = &gTrack;
    World_0203504c **wp2;
    Vec_0203504c n;
    Vec_0203504c start;
    Hit_0203504c hit;
    Vec_0203504c v;
    Vec_0203504c c;
    Vec_0203504c tn;
    Vec_0203504c ts;
    Vec_0203504c dir;
    Vec_0203504c sc;
    Vec_0203504c nc;
    Vec_0203504c nv;
    Vec_0203504c u2;
    Vec_0203504c u1;
    Vec_0203504c t2;
    Vec_0203504c t1;
    Tri_0203504c *tris;
    Tri_0203504c *a;
    Tri_0203504c *b;
    s32 idx;
    s32 idx2;

    idx = Track_FindNearestPathNode(*wp, &self->pos);
    FromS16_0203504c((s32 *)&tn, (*wp)->f2658->tris[idx].n);
    n = tn;
    Add_0203504c((s32 *)&ts, &self->pos, &n);
    start = ts;
    Neg_0203504c((s32 *)&dir, &n);
    if (Track_Raycast(*wp, &start, &dir, 1, &hit, 0x14000)) {
        Entity_SetTrackSection(self, hit.f20);
        self->pos = hit.pos;
        if (self->f13c == 0x12) {
            Scale_0203504c((s32 *)&sc, &hit.nrm, data_021071ac[12]);
            self->pos.x += sc.x;
            self->pos.y += sc.y;
            self->pos.z += sc.z;
        }
    } else {
        n.x = 0;
        n.y = 0x1000;
        n.z = 0;
    }
    wp2 = &gTrack;
    idx = Track_FindNearestPathNode(*wp2, &self->pos);
    idx2 = Track_GetNextPathNode(*wp2, idx);
    tris = (*wp2)->f2658->tris;
    a = &tris[idx];
    b = &tris[idx2];
    Sub_0203504c((s32 *)&v, &b->pos, &a->pos);
    VEC_Normalize(&v, &v);
    VEC_CrossProduct(&v, &n, &c);
    VEC_CrossProduct(&c, &n, &v);
    if (self->f138 != 1) {
        Neg_0203504c((s32 *)&nc, &c);
        self->rows[0] = nc;
        self->rows[1] = n;
        Neg_0203504c((s32 *)&nv, &v);
        self->rows[2] = nv;
    } else {
        self->rows[0] = c;
        self->rows[1] = n;
        self->rows[2] = v;
    }
    u1 = *Row_0203504c(&self->m, 1);
    VEC_Normalize(&u1, &u1);
    t1 = u1;
    u2 = *Row_0203504c(&self->m, 2);
    VEC_Normalize(&u2, &u2);
    t2 = u2;
    VEC_CrossProduct(&t1, &t2, Row_0203504c(&self->m, 0));
    VEC_Normalize(Row_0203504c(&self->m, 0), Row_0203504c(&self->m, 0));
    VEC_CrossProduct(Row_0203504c(&self->m, 0), &t1, Row_0203504c(&self->m, 2));
    VEC_Normalize(Row_0203504c(&self->m, 2), Row_0203504c(&self->m, 2));
    self->rows[1] = t1;
}

#pragma thumb reset
