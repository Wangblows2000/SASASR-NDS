#include <nitro/types.h>
#include "engine/Model/AnimState.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelAnim.h"
#include "engine/Model/ModelData.h"

static inline void GetPair_020032bc(ModelData *ent, u32 *a, u32 *b)
{
    *a = (s32)ent->lastAnimKey.hash;
    *b = ent->lastAnimFrame;
}

static inline void SetPair_020032bc(ModelData *ent, const u32 *a, const u32 *b)
{
    (*(s32 *)&ent->lastAnimKey.hash) = *a;
    ent->lastAnimFrame = *b;
}

void ModelAnimState_Apply(ModelAnimState *p, Model *q, s32 c, s32 d, u8 e, s32 f, s32 g)
{
    ModelData *ent;
    s32 v;
    s32 y;
    s32 x;
    s32 na, nb;
    s32 tmp;
    s32 ob;
    s32 frac;
    s32 oa;
    ModelAnim *s;
    s32 y1;
    BOOL same;

    if (e == 0 && f == 0) {
        return;
    }
    x = p->frame;
    y = x >> 12;
    s = p->anim;
    if (g > 1) {
        y -= y % g;
    }
    y1 = y + 1;
    frac = (p->interpolate != 0 && g == 0) ? (x & 0xfff) : 0;
    ent = q->lods[q->currentLod].data;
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
        na = (s32)s->key.hash;
        nb = v;
        SetPair_020032bc(ent, (u32 *)&na, (u32 *)&nb);
    }
    same = ((s32)p->anim->key.hash == oa);
    if ((s32)p->anim->key.hash == oa && v == ob) {
        return;
    }
    if (f == 0x1000 && c == 0) {
        ModelAnimState_SetPose(p, (Obj_02003e4c *)ent, s, same, frac, y, y1);
        return;
    }
    ((void (*)(ModelAnimState *, ModelData *, ModelAnim *, s32, s32, s32, s32, s32, u8, s32))ModelAnimState_BlendPose)(p, ent, s, c, frac, y, y1, d, e, f);
}
