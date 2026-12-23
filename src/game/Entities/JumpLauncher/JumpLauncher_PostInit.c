#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} Vec_020177c0;

typedef struct {
    Vec_020177c0 pos;
    s16 n[3];
    s16 u[3];
    u8 pad18[2];
    u16 f1a_0 : 5;
    u16 f1a_5 : 11;
    u8 pad1c[4];
} Tri_020177c0;

typedef struct {
    Tri_020177c0 *tris;
} TriTbl_020177c0;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_020177c0 *f2658;
} World_020177c0;

typedef struct {
    Vec_020177c0 pos;
    fx32 fc;
    Vec_020177c0 nrm;
    s32 f1c;
    s32 f20;
    u8 pad24[4];
} Hit_020177c0;

typedef struct {
    u8 pad0[4];
    Vec_020177c0 pos;   /* 0x04 */
    u8 pad10[0x58 - 0x10];
    s32 f58;
    s32 f5c;
    Vec_020177c0 dir;   /* 0x60 */
    Vec_020177c0 nrm;   /* 0x6c */
    Vec_020177c0 top;   /* 0x78 */
} Obj_020177c0;

extern World_020177c0 *gTrack;
extern fx32 kJumpLauncherTuning[2];

/* read through an integer address: a plain [i] access is scheduled after the preceding stack stores */
#define SCALE_020177c0(i) (*(fx32 *)((u32)kJumpLauncherTuning + (i) * 4))

#ifdef __cplusplus
extern "C" {
#endif
s32 Track_FindNearestPathNode(World_020177c0 *w, Vec_020177c0 *p);
s32 Track_GetPrevPathNode(World_020177c0 *w, s32 i);
s32 Track_GetNextPathNode(World_020177c0 *w, s32 i);
BOOL Track_Raycast(World_020177c0 *w, Vec_020177c0 *a, Vec_020177c0 *d, s32 n, Hit_020177c0 *out, fx32 len);
void VEC_Normalize(Vec_020177c0 *in, Vec_020177c0 *out);
#ifdef __cplusplus
}
#endif

static inline fx32 FxMul_020177c0(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void SetV_020177c0(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void FromS32_020177c0(s32 *v, s32 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void FromS16_020177c0(s32 *v, s16 *s)
{
    v[0] = s[0];
    v[1] = s[1];
    v[2] = s[2];
}

static inline void Scale_020177c0(Vec_020177c0 *out, Vec_020177c0 *a, fx32 k)
{
    SetV_020177c0((s32 *)out, FxMul_020177c0(a->x, k), FxMul_020177c0(a->y, k), FxMul_020177c0(a->z, k));
}

static inline void AddV_020177c0(Vec_020177c0 *out, Vec_020177c0 *a, Vec_020177c0 *b)
{
    SetV_020177c0((s32 *)out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void SubV_020177c0(Vec_020177c0 *out, Vec_020177c0 *a, Vec_020177c0 *b)
{
    SetV_020177c0((s32 *)out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void CopyV_020177c0(Vec_020177c0 *out, Vec_020177c0 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

#pragma thumb on
BOOL JumpLauncher_PostInit(Obj_020177c0 *o)
{
    Hit_020177c0 out;
    Vec_020177c0 n;
    Vec_020177c0 start;
    Vec_020177c0 sc;
    Vec_020177c0 neg;
    Vec_020177c0 top;
    Vec_020177c0 sc2;
    Vec_020177c0 cpy;
    Vec_020177c0 sub;
    Vec_020177c0 dir;
    Tri_020177c0 *t;
    Tri_020177c0 *t2;

    o->f58 = Track_FindNearestPathNode(gTrack, &o->pos);
    o->f5c = gTrack->f2658->tris[o->f58].f1a_0;
    if (o->f58 >= 0) {
        FromS16_020177c0((s32 *)&n, gTrack->f2658->tris[o->f58].n);
        CopyV_020177c0(&o->nrm, &n);
        SetV_020177c0((s32 *)&neg, -n.x, -n.y, -n.z);
        Scale_020177c0(&sc, &o->nrm, SCALE_020177c0(1));
        AddV_020177c0(&start, &o->pos, &sc);
        if (Track_Raycast(gTrack, &start, &neg, 1, &out, 0x1e000)) {
            CopyV_020177c0(&o->pos, &out.pos);
        }
        Scale_020177c0(&sc2, &o->nrm, SCALE_020177c0(0));
        AddV_020177c0(&top, &o->pos, &sc2);
        CopyV_020177c0(&o->top, &top);
        o->f58 = Track_GetPrevPathNode(gTrack, o->f58);
        o->f58 = Track_GetPrevPathNode(gTrack, o->f58);
        t = &gTrack->f2658->tris[o->f58];
        t2 = &gTrack->f2658->tris[Track_GetNextPathNode(gTrack, o->f58)];
        SubV_020177c0(&sub, &t2->pos, &t->pos);
        CopyV_020177c0(&dir, &sub);
        VEC_Normalize(&dir, &dir);
        FromS32_020177c0((s32 *)&cpy, (s32 *)&dir);
        CopyV_020177c0(&o->dir, &cpy);
    }
    return TRUE;
}
#pragma thumb reset
