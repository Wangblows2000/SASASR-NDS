#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_0202d9c8;

typedef struct Part_0202d9c8 Part_0202d9c8;

typedef struct {
    u8 pad0[0x38];
    void (*set)(Part_0202d9c8 *p, s32 v);
} PartVt_0202d9c8;

struct Part_0202d9c8 {
    PartVt_0202d9c8 *vt;
};

typedef struct {
    u8 pad0[0x720];
    s32 thr[3];                 /* 0x720 */
    u8 pad72c[0x770 - 0x72c];
    Part_0202d9c8 *part0;       /* 0x770 */
    Part_0202d9c8 *parts[2];    /* 0x774 */
    s32 lv[3];                  /* 0x77c */
    u8 pad788[0x794 - 0x788];
    u16 col[2];                 /* 0x794 */
    s32 hold;                   /* 0x798 */
    u8 pad79c[4];
    Part_0202d9c8 *part1;       /* 0x7a0 */
    u8 pad7a4[0x814 - 0x7a4];
    s32 mode;                   /* 0x814 */
    u8 pad818[0x83c - 0x818];
    s32 state;                  /* 0x83c */
    u8 pad840[0x84c - 0x840];
    s32 timer;                  /* 0x84c */
    u8 pad850[0x85c - 0x850];
    s32 val;                    /* 0x85c */
} Obj_0202d9c8;

typedef struct {
    u8 pad0[0x3c];
    s32 f3c;
} Tune_0202d9c8;

extern Tune_0202d9c8 data_02105ed0;

s32 FX_Mul(s32 a, s32 b);
void Racer_UpdateHealthProps(Obj_0202d9c8 *o);

#pragma thumb on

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
    Racer_UpdateHealthProps(o);
}

#pragma thumb reset
