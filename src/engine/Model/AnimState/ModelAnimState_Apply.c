#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} Ent_020032bc;

typedef struct {
    Ent_020032bc *e;
    s32 pad;
} Slot_020032bc;

typedef struct {
    u8 pad0[0x14];
    Slot_020032bc *slots;
    s32 cur;
} Q_020032bc;

typedef struct {
    s32 f0;
    s32 f4;
} S_020032bc;

typedef struct {
    s32 f0;
    s32 f4;
    S_020032bc *f8;
    u8 fc;
} P_020032bc;

void ModelAnimState_SetPose(P_020032bc *, Ent_020032bc *, S_020032bc *, BOOL, s32, s32, s32);
void ModelAnimState_BlendPose(P_020032bc *, Ent_020032bc *, S_020032bc *, s32, s32, s32, s32, s32, u8, s32);

static inline void GetPair_020032bc(Ent_020032bc *ent, u32 *a, u32 *b)
{
    *a = ent->f10;
    *b = ent->f14;
}

static inline void SetPair_020032bc(Ent_020032bc *ent, const u32 *a, const u32 *b)
{
    ent->f10 = *a;
    ent->f14 = *b;
}

void ModelAnimState_Apply(P_020032bc *p, Q_020032bc *q, s32 c, s32 d, u8 e, s32 f, s32 g)
{
    Ent_020032bc *ent;
    s32 v;
    s32 y;
    s32 x;
    s32 na, nb;
    s32 tmp;
    s32 ob;
    s32 frac;
    s32 oa;
    S_020032bc *s;
    s32 y1;
    BOOL same;

    if (e == 0 && f == 0) {
        return;
    }
    x = p->f0;
    y = x >> 12;
    s = p->f8;
    if (g > 1) {
        y -= y % g;
    }
    y1 = y + 1;
    frac = (p->fc != 0 && g == 0) ? (x & 0xfff) : 0;
    ent = q->slots[q->cur].e;
    v = frac | (y << 12);
    /* old second word goes through a temporary: ob itself never has its address taken */
    GetPair_020032bc(ent, (u32 *)&oa, (u32 *)&tmp);
    ob = tmp;
    if (e == 0 || f != 0x1000) {
        oa = -1;
        na = oa;
        nb = oa;
        SetPair_020032bc(ent, (u32 *)&na, (u32 *)&nb);
    } else {
        na = s->f4;
        nb = v;
        SetPair_020032bc(ent, (u32 *)&na, (u32 *)&nb);
    }
    same = (p->f8->f4 == oa);
    if (p->f8->f4 == oa && v == ob) {
        return;
    }
    if (f == 0x1000 && c == 0) {
        ModelAnimState_SetPose(p, ent, s, same, frac, y, y1);
        return;
    }
    ModelAnimState_BlendPose(p, ent, s, c, frac, y, y1, d, e, f);
}
