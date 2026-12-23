// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_01ffd528;
typedef struct { Vec_01ffd528 r[3]; } Mtx_01ffd528;

typedef struct {
    Vec_01ffd528 pos;
    u8 padc[0x12 - 0xc];
    s16 n[3];
    s16 width;
    u16 seg : 5;
    u16 type : 4;
    u16 rest : 7;
    u8 pad1c[4];
} Node_01ffd528;

typedef struct { s32 from; s32 to; } Link_01ffd528;

typedef struct {
    Node_01ffd528 *nodes;
    u8 pad4[0xc];
    Link_01ffd528 *links;
    s32 nlinks;
} Path_01ffd528;

typedef struct {
    u8 pad0[0x2658];
    Path_01ffd528 *path;
} Track_01ffd528;

typedef struct {
    u8 pad0[4];
    Vec_01ffd528 pos;
    Mtx_01ffd528 mtx;
    u8 pad34[0x120 - 0x34];
    u8 f120;
    u8 pad121[0x6a0 - 0x121];
    void *f6a0;
    u8 pad6a4[0x834 - 0x6a4];
    s32 f834;
    u8 pad838[0x85a - 0x838];
    u8 f85a;
    u8 pad85b[0x8d4 - 0x85b];
    Vec_01ffd528 f8d4;
    s32 f8e0;
    u8 pad8e4[0xa60 - 0x8e4];
    Vec_01ffd528 fa60;
    u8 pada6c[0xa98 - 0xa6c];
    u32 fa98;
    u32 fa9c;
    u8 padaa0[0xaa8 - 0xaa0];
    u32 faa8;
    u32 faac;
    u8 padab0[0xac4 - 0xab0];
    s32 fac4;
    s32 fac8;
    u8 facc;
    u8 pad_acd[2];
    u8 facf;
    u8 padad0[0xb50 - 0xad0];
    s32 fb50;
    fx32 fb54;
    u8 padb58[4];
    fx32 fb5c;
} Racer_01ffd528;

struct Mgr_01ffd528 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void Lap(Racer_01ffd528 *o);
};

typedef struct {
    u8 pad0[0x60];
    Mgr_01ffd528 *f60;
} Game_01ffd528;

typedef struct {
    u8 pad0[0x118];
    s32 f118;
} Rec_01ffd528;

typedef struct {
    u8 pad0[0xacc];
    Rec_01ffd528 rec;
} G64_01ffd528;

typedef struct {
    u8 pad0[0x24];
    u8 f24;
    u8 pad25[3];
} Ent_01ffd528;

typedef struct {
    s32 cur;
    u8 pad4[8];
    Ent_01ffd528 *tab;
} G94_01ffd528;

extern "C" {
extern Track_01ffd528 *gTrack;
extern G64_01ffd528 *gGameData;
extern Game_01ffd528 *gRace;
extern G94_01ffd528 *gTrackTable;
extern void *data_027e018c;
fx32 FX_Mul(fx32 a, fx32 b);
s32 Track_FindNearestPathNode(Track_01ffd528 *g, const Vec_01ffd528 *v);
s32 AiController_AdvancePathNode(void *p, s32 id, s32 n);
s32 Track_GetNextPathNode(Track_01ffd528 *g, s32 i);
s32 Track_GetPrevPathNode(Track_01ffd528 *g, s32 i);
void VEC_Normalize(const Vec_01ffd528 *a, Vec_01ffd528 *b);
fx32 VEC_DotProduct(const Vec_01ffd528 *a, const Vec_01ffd528 *b);
void Racer_FinishRace(Racer_01ffd528 *o, u8 a, BOOL b);
fx32 Segment_GetParamXZ(const Vec_01ffd528 *a, const Vec_01ffd528 *b, const Vec_01ffd528 *c);
fx32 Line_GetDistance(const Vec_01ffd528 *a, Vec_01ffd528 *b, Vec_01ffd528 *c);
BOOL Race_IsBeforeStart(Game_01ffd528 *p);
BOOL NetManager_GetLinkType(void *p);
void *NetManager_GetSession(void *p);
u32 NetSession_GetStartTime(void *p);
void Racer_CompleteLap(Racer_01ffd528 *o);
void Racer_UpdateTrackProgress(Racer_01ffd528 *o);
}

#pragma thumb on

static inline void Set_01ffd528(s32 *o, fx32 x, fx32 y, fx32 z)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline void Sub_01ffd528(s32 *o, const Vec_01ffd528 *a, const Vec_01ffd528 *b)
{
    Set_01ffd528(o, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void Copy_01ffd528(Vec_01ffd528 *o, const Vec_01ffd528 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline fx32 Abs_01ffd528(fx32 a)
{
    return a < 0 ? -a : a;
}

static inline fx32 Width_01ffd528(Track_01ffd528 *g, s32 i)
{
    return FX_Mul(g->path->nodes[i].width << 12, 0xa00);
}

static inline void SubTo_01ffd528(Vec_01ffd528 *o, const Vec_01ffd528 *a, const Vec_01ffd528 *b)
{
    Vec_01ffd528 t;
    Sub_01ffd528((s32 *)&t, a, b);
    Copy_01ffd528(o, &t);
}

static inline void NormTo_01ffd528(Vec_01ffd528 *o, const Vec_01ffd528 *a)
{
    Vec_01ffd528 t;
    Copy_01ffd528(&t, a);
    VEC_Normalize(&t, &t);
    Copy_01ffd528(o, &t);
}

static inline void CopyS_01ffd528(s32 *o, const s32 *a)
{
    o[0] = a[0];
    o[1] = a[1];
    o[2] = a[2];
}

static inline void NormS_01ffd528(s32 *o, const Vec_01ffd528 *a)
{
    Vec_01ffd528 t;
    CopyS_01ffd528((s32 *)&t, (const s32 *)a);
    VEC_Normalize(&t, &t);
    CopyS_01ffd528(o, (s32 *)&t);
}

static inline void NormCopy_01ffd528(Vec_01ffd528 *o, const Vec_01ffd528 *a)
{
    Vec_01ffd528 t;
    NormS_01ffd528((s32 *)&t, a);
    Copy_01ffd528(o, &t);
}

static inline void DirTo_01ffd528(Vec_01ffd528 *o, const Vec_01ffd528 *a, const Vec_01ffd528 *b)
{
    Vec_01ffd528 t;
    Sub_01ffd528((s32 *)&t, a, b);
    NormTo_01ffd528(o, &t);
}

/* takes a byte offset: it is a named local in the caller, which decides its stack slot.
 * g must stay non-const, or the path pointer is hoisted across calls */
static inline const Link_01ffd528 *LinkAt_01ffd528(Track_01ffd528 *g, u32 ofs)
{
    return (const Link_01ffd528 *)((u8 *)g->path->links + ofs);
}

static inline const Vec_01ffd528 *Fwd_01ffd528(const Racer_01ffd528 *o)
{
    const Mtx_01ffd528 *m = &o->mtx;
    return &m->r[2];
}

/* per-frame course progress: nearest path node, passed/fell back over it, lap flag and lap timer */
void Racer_UpdateTrackProgress(Racer_01ffd528 *o)
{
    Vec_01ffd528 a;
    Vec_01ffd528 b;
    s32 idx;
    s32 flag;
    s32 next;
    Rec_01ffd528 *rec;
    Mgr_01ffd528 *mgr;
    fx32 lim;
    Track_01ffd528 *g;

    g = gTrack;
    rec = &gGameData->rec;
    mgr = gRace->f60;
    flag = 0;
    lim = 0x3e7e67;
    if (o->fb50 != -1) {
        lim = Width_01ffd528(g, o->fb50);
    }
    if (o->fb50 == -1 || (Abs_01ffd528(o->fb5c) > lim && o->f120 != 0)) {
        o->fb50 = Track_FindNearestPathNode(g, &o->pos);
        lim = Width_01ffd528(g, o->fb50);
    }
    idx = o->fb50;
    if (o->f834 == 1) {
        next = AiController_AdvancePathNode(o->f6a0, idx, 1);
    } else if (g->path->nodes[idx].type & 8) {
        Vec_01ffd528 d;
        fx32 best;
        s32 i;
        Vec_01ffd528 base;
        u32 ofs;
        next = Track_GetNextPathNode(g, idx);
        Copy_01ffd528(&base, &g->path->nodes[idx].pos);
        DirTo_01ffd528(&d, &g->path->nodes[next].pos, &base);
        best = VEC_DotProduct(&d, Fwd_01ffd528(o));
        for (i = 0; i < g->path->nlinks; i++) {
            ofs = i * sizeof(Link_01ffd528);
            if (idx == LinkAt_01ffd528(g, ofs)->from) {
                Vec_01ffd528 e;
                fx32 k;
                DirTo_01ffd528(&e, &g->path->nodes[LinkAt_01ffd528(g, ofs)->to].pos, &base);
                k = VEC_DotProduct(&e, Fwd_01ffd528(o));
                if (best < k) {
                    next = LinkAt_01ffd528(g, ofs)->to;
                    best = k;
                }
            }
        }
    } else {
        next = Track_GetNextPathNode(g, idx);
    }
    SubTo_01ffd528(&a, &o->pos, &g->path->nodes[idx].pos);
    SubTo_01ffd528(&b, &g->path->nodes[next].pos, &g->path->nodes[idx].pos);
    if (VEC_DotProduct(&a, &b) > 0) {
        if (o->fb50 == 0) {
            flag = 1;
        }
        if (rec->f118 != 0 && o->fb50 == rec->f118 && o->fac4 == 1 && o->facc == 0) {
            Racer_FinishRace(o, 1, FALSE);
        }
        o->fb50 = next;
    } else {
        s32 prev = Track_GetPrevPathNode(g, idx);
        SubTo_01ffd528(&a, &o->pos, &g->path->nodes[prev].pos);
        /* (int): keeps idx * 32 from being shared with the s32 uses above */
        SubTo_01ffd528(&b, &g->path->nodes[(int)idx].pos, &g->path->nodes[prev].pos);
        if (VEC_DotProduct(&a, &b) < 0) {
            o->fb50 = prev;
            if (prev == 0) {
                flag = -1;
            }
        }
    }
    {
        Vec_01ffd528 p0;
        Vec_01ffd528 p1;
        Vec_01ffd528 rel;
        Vec_01ffd528 nrm;
        Vec_01ffd528 v;
        s32 cur = o->fb50;
        s32 prv = Track_GetPrevPathNode(g, cur);
        Copy_01ffd528(&p0, &g->path->nodes[prv].pos);
        Copy_01ffd528(&p1, &g->path->nodes[cur].pos);
        o->fb54 = Segment_GetParamXZ(&o->pos, &p0, &p1);
        SubTo_01ffd528(&o->f8d4, &p1, &p0);
        if (!(o->f8d4.x == 0 && o->f8d4.y == 0 && o->f8d4.z == 0)) {
            VEC_Normalize(&o->f8d4, &o->f8d4);
        }
        o->f8e0 = prv;
        o->fb5c = Line_GetDistance(&o->pos, &p0, &p1);
        Sub_01ffd528((s32 *)&rel, &g->path->nodes[o->fb50].pos, &o->pos);
        {
            const s16 *n = g->path->nodes[o->fb50].n;
            nrm.x = n[0];
            nrm.y = n[1];
            nrm.z = n[2];
        }
        if (VEC_DotProduct(&rel, &nrm) > 0) {
            o->fb5c = -o->fb5c;
        }
        if (o->f85a != 0) {
            /* named pointer: keeps the offset out of the three loads */
            const Vec_01ffd528 *vel = &o->fa60;
            NormCopy_01ffd528(&v, vel);
        } else {
            Copy_01ffd528(&v, Fwd_01ffd528(o));
        }
        if (VEC_DotProduct(&o->f8d4, &v) < -0x425) {
            o->fac8++;
        } else {
            o->fac8 = 0;
        }
    }
    if (!Race_IsBeforeStart(gRace) && o->facc == 0) {
        if (NetManager_GetLinkType(data_027e018c)) {
            if (o->fa9c == 0) {
                o->fa9c = NetSession_GetStartTime(NetManager_GetSession(data_027e018c));
            }
            u32 t = *(vu32 *)0x02fffc3c;
            o->faa8 = o->faac + t - NetSession_GetStartTime(NetManager_GetSession(data_027e018c));
            o->fa98 = *(vu32 *)0x02fffc3c - o->fa9c;
        } else {
            o->fa98++;
            o->faa8++;
        }
    }
    if (o->f120 != 0) {
        o->facf = 0;
    }
    if (flag == 1 && o->facc == 0) {
        if (o->f120 == 0 && Abs_01ffd528(o->fb5c) > lim) {
            o->facf = 1;
        } else if (o->fac4 == 1) {
            if (gTrackTable->tab[gTrackTable->cur].f24 == 0) {
                Racer_CompleteLap(o);
                mgr->Lap(o);
            }
        }
    }
    if (flag != 0 && o->facf == 0) {
        o->fac4 = flag;
    }
}

#pragma thumb reset
