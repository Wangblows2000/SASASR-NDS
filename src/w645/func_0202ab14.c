// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

extern "C" fx32 func_020cd8e8(fx32 a, fx32 b);

struct Vec_0202ab14 {
    fx32 x, y, z;
};

static inline void VecSet_0202ab14(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Copy_0202ab14(Vec_0202ab14 *d, const Vec_0202ab14 *a)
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
    VecSet_0202ab14(out, func_020cd8e8(in[0], k), func_020cd8e8(in[1], k), func_020cd8e8(in[2], k));
}

struct Pt_0202ab14 {
    s16 x, y, z;
    s8 b6, b7;
};

struct Trail_0202ab14 {
    Pt_0202ab14 *pts;
    s32 n;
};

struct Spark_0202ab14 {
    u8 pad0[4];
    u8 on;
};

struct Sub_0202ab14 {
    u8 pad0[0x18];
    Vec_0202ab14 vel;
};

struct Obj_0202ab14 {
    u8 pad0[4];
    Vec_0202ab14 pos;           /* 0x004 */
    Sub_0202ab14 sub;           /* 0x010 */
    u8 pad34[0x814 - 0x34];
    s32 f814;                   /* 0x814 */
    u8 pad818[0x834 - 0x818];
    s32 f834;                   /* 0x834 */
    u8 pad838[4];
    s32 f83c;                   /* 0x83c */
    u8 pad840[0x898 - 0x840];
    s32 f898;                   /* 0x898 */
    u8 pad89c[0x9b8 - 0x89c];
    s32 f9b8;                   /* 0x9b8 */
    u8 pad9bc[0xa98 - 0x9bc];
    u32 fa98;                   /* 0xa98 */
    u32 fa9c;                   /* 0xa9c */
    u32 faa0;                   /* 0xaa0 */
    u32 faa4;                   /* 0xaa4 */
    u8 padaa8[0xab0 - 0xaa8];
    s32 fab0;                   /* 0xab0 */
    s32 fab4;                   /* 0xab4 */
    s32 fab8;                   /* 0xab8 */
    s32 fabc;                   /* 0xabc */
    s32 fac0;                   /* 0xac0 */
    u8 padac4[0xbdc - 0xac4];
    Spark_0202ab14 *fbdc;       /* 0xbdc */
    Spark_0202ab14 *fbe0;       /* 0xbe0 */
    Trail_0202ab14 trail[2];    /* 0xbe4 */
    u8 padbf4[0xc24 - 0xbf4];
    u8 bc24;                    /* 0xc24 */
    u8 bc25;                    /* 0xc25 */
    u8 padc26[0xc3c - 0xc26];
    u8 bc3c;                    /* 0xc3c */
};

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

struct G6c_0202ab14 {
    u8 pad0[0x4c];
    void *f4c;
};

extern "C" {
extern G94_0202ab14 *data_027e0094;
extern G64_0202ab14 *data_027e0064;
extern G6c_0202ab14 *data_027e006c;
extern void *data_027e018c;

void func_020132d4(void *p, s32 id);
void func_0200741c(void *p, u32 a, u32 b);
void func_020cdbe8(Vec_0202ab14 *a, Vec_0202ab14 *b);
BOOL func_02042fb8(void *p);
void func_0202b428(Obj_0202ab14 *o, u8 a1, BOOL a2);
void func_0202ab14(Obj_0202ab14 *o);
}

static inline Sub_0202ab14 *GetSub_0202ab14(Obj_0202ab14 *o)
{
    return (Sub_0202ab14 *)((u8 *)o + 0x10);
}

static inline void SetDir_0202ab14(Pt_0202ab14 *p, s32 x, s32 z)
{
    p->b6 = x;
    p->b7 = z;
}

static inline void SetTime_0202ab14(Rec_0202ab14 *r, u32 idx, u32 t)
{
    if (idx < 5) {
        r->t[idx] = t;
    }
}


#pragma optimization_level 3
#pragma thumb on

void func_0202ab14(Obj_0202ab14 *o)
{
    if (o->f834 == 0 && o->f83c == 8) {
        G94_0202ab14 *g = data_027e0094;
        s32 c = g->cur;
        if ((g->tab + c)->f18 == 5 && (g->tab + c)->f1c == 1 && o->f898 == 0) {
            G64_0202ab14 *h = data_027e0064;
            if (h->rec.f50 != 0) {
                func_020132d4(h->f174, 0x2c);
            }
        }
    }
    o->f898 = 0;
    if (o->f834 == 0) {
        SetTime_0202ab14(&data_027e0064->rec, o->fac0, o->fa98);
        data_027e0064->rec.n = o->fac0 + 1;
        if (data_027e0064->rec.lim == 0 || o->fac0 + 1 != data_027e0064->rec.lim) {
            func_0200741c(data_027e006c->f4c, o->fa98, o->faa0);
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
        k = func_020cd8e8(o->fa98 << 12, 0x20000) & 0xfff;
        if (k != 0) {
            Pt_0202ab14 *pp = &o->trail[0].pts[o->trail[0].n - 1];
            Vec_0202ab14 prev;
            Vec_0202ab14 s;
            Vec_0202ab14 r;
            Vec_0202ab14 d;
            VecSet_0202ab14((s32 *)&prev, pp->x << 12, pp->y << 12, pp->z << 12);
            VSub_0202ab14((s32 *)&d, (s32 *)&o->pos, (s32 *)&prev);
            Div_0202ab14((s32 *)&r, (s32 *)&d, k);
            Add_0202ab14((s32 *)&s, (s32 *)&prev, (s32 *)&r);
            Pt_0202ab14 *p = &o->trail[0].pts[o->trail[0].n];
            p->x = s.x >> 12;
            p->y = s.y >> 12;
            p->z = s.z >> 12;
        } else {
            Pt_0202ab14 *p = &o->trail[0].pts[o->trail[0].n];
            p->x = o->pos.x >> 12;
            p->y = o->pos.y >> 12;
            p->z = o->pos.z >> 12;
        }
        {
            Vec_0202ab14 v;
            Copy_0202ab14(&v, &GetSub_0202ab14(o)->vel);
            func_020cdbe8(&v, &v);
            {
                s32 z = v.z;
                Pt_0202ab14 *p = &o->trail[0].pts[o->trail[0].n];
                p->b6 = v.x >> 6;
                p->b7 = z >> 6;
            }
            o->trail[0].n++;
            {
                Pt_0202ab14 *tp = o->trail[0].pts;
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
    if (func_02042fb8(data_027e018c)) {
        o->fa9c = *(vu32 *)0x02fffc3c;
    }
    o->fa98 = 0;
    o->fab0 = 0;
    o->fab4 = 0;
    o->fac0 = o->fac0 + 1;
    if (data_027e0064->rec.lim != 0 && o->fac0 >= data_027e0064->rec.lim) {
        func_0202b428(o, 1, FALSE);
    }
    if (o->f834 == 0 && (u32)(o->f814 - 1) <= 1) {
        if (++o->f9b8 == 3) {
            func_020132d4(data_027e0064->f174, 0x1e);
        }
    } else {
        o->f9b8 = 0;
    }
}

#pragma thumb reset
