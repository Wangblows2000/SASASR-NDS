// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Model/AnimState.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelAnim.h"
#include "engine/Model/ModelData.h"
#include "engine/Model/TexAnim.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct MatTbl_020046e4 MatTbl_020046e4;
typedef struct Mdl_020046e4 Mdl_020046e4;
typedef struct Mtx_02003e4c Mtx_02003e4c;
typedef struct State_020046e4 State_020046e4;
typedef struct Triple_02003e4c Triple_02003e4c;

struct Mtx_02003e4c {
    s32 m[9];
};

/* plain triple: stays in registers; separate s32 locals give another spill slot order */
struct Triple_02003e4c {
    s32 x, y, z;
};

struct MatTbl_020046e4 {
    u8 pad0[0x38];
    TrackTriangle tex[1];
};

struct Mdl_020046e4 {
    u8 pad0[0xc];
    u8 done;
    u8 padd[0x18 - 0xd];
    u32 id;
    s32 frame;
    MatTbl_020046e4 *mat;
};

struct State_020046e4 {
    u32 id;
    s32 frame;
};

/* vector class with a constructor: stays in memory */
struct Vec_02003e4c {
    s32 x, y, z;
    Vec_02003e4c() {}
};

extern "C" {

static inline int Min_02003e4c(int a, int b)
{
    return b <= a ? b : a;
}

static inline const ModelAnimJoint *GetCh_02003e4c(const ModelAnim *a, s32 idx)
{
    return &a->data->joints[idx];
}

/* key of one track at frame f, clamped to the last key */
static inline s32 KeyT_02003e4c(const ModelAnim *a, const AnimTrack *k, s32 f)
{
    const s32 *p;
    s32 x;
    s32 o;
    s32 n;

    n = k->count;
    o = k->offset;
    x = f;
    p = a->transKeys;
    if (x >= n) {
        x = n - 1;
    }
    return p[o + x];
}

static inline int KeyS_02003e4c(const ModelAnim *a, const AnimTrack *k, s32 f)
{
    s32 n;
    const s32 *p;
    s32 x;
    s32 o;

    n = k->count;
    o = k->offset;
    x = f;
    p = a->scaleKeys;
    if (x >= n) {
        x = n - 1;
    }
    return p[o + x];
}

static inline u8 KeyR_02003e4c(const ModelAnim *a, const AnimTrack *k, s32 f)
{
    s32 x;
    s32 o;
    const u8 *p;
    s32 n;

    n = k->count;
    o = k->offset;
    x = f;
    p = a->rotKeys;
    if (x >= n) {
        x = n - 1;
    }
    return p[o + x];
}

static inline void GetTrans_02003e4c(const ModelAnim *a, s32 idx, s32 f, Triple_02003e4c *v)
{
    const ModelAnimJoint *c = GetCh_02003e4c(a, idx);
    /* u32, not s32: the extra copy sets the register order of the whole block */
    u32 x = KeyT_02003e4c(a, &c->trans[0], f);
    u32 y = KeyT_02003e4c(a, &c->trans[1], f);
    u32 z = KeyT_02003e4c(a, &c->trans[2], f);

    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void GetScale_02003e4c(const ModelAnim *a, s32 idx, s32 f, s32 *x, s32 *y, s32 *z)
{
    const ModelAnimJoint *c = GetCh_02003e4c(a, idx);

    *x = KeyS_02003e4c(a, &c->scale[0], f);
    *y = KeyS_02003e4c(a, &c->scale[1], f);
    *z = KeyS_02003e4c(a, &c->scale[2], f);
}

static inline void GetRot_02003e4c(const ModelAnim *a, s32 idx, s32 f, u16 *x, u16 *y, u16 *z)
{
    const ModelAnimJoint *c = GetCh_02003e4c(a, idx);

    *x = KeyR_02003e4c(a, &c->rot[0], f);
    *y = KeyR_02003e4c(a, &c->rot[1], f);
    *z = KeyR_02003e4c(a, &c->rot[2], f);
    *x = *x | (*x << 8);
    *y = *y | (*y << 8);
    *z = *z | (*z << 8);
}

static inline s32 Lerp_02003e4c(s32 a, s32 b, fx32 w)
{
    return a + (s32)(((s64)w * (b - a)) >> 12);
}

static inline u16 LerpA_02003e4c(u16 a, u16 b, fx32 w)
{
    return a + (u16)(((s16)(b - a) * w) >> 12);
}

/* writes the local pose of every animated node, blended between frames f0 and f1 by w;
 * with skipStatic set, channels that have a single key are left alone */
void ModelAnimState_SetPose(void *self, Obj_02003e4c *obj, ModelAnim *anim, BOOL skipStatic, fx32 w, s32 f0, s32 f1)
{
    s32 i;
    int n = Min_02003e4c(obj->b->nch, anim->data->numJoints);

    for (i = 0; i < n; i++) {
        Vec_02003e4c scale;
        Mtx_02003e4c mtx;
        BOOL hasT, hasR, hasS;
        s32 idx = obj->idx[i];
        /* shared by both branches below; block-local copies give another register order */
        u16 ax, ay, az;
        u16 bx, by, bz;

        if (skipStatic) {
            const ModelAnimJoint *c = &anim->data->joints[idx];
            hasT = (c->trans[0].count | c->trans[1].count | c->trans[2].count) != 1;
            hasR = (c->rot[0].count | c->rot[1].count | c->rot[2].count) != 1;
            hasS = (c->scale[0].count | c->scale[1].count | c->scale[2].count) != 1;
        } else {
            hasT = TRUE;
            hasR = TRUE;
            hasS = TRUE;
        }
        if (w != 0) {
            if (hasT) {
                Triple_02003e4c a, b;
                GetTrans_02003e4c(anim, idx, f0, &a);
                GetTrans_02003e4c(anim, idx, f1, &b);
                a.x = Lerp_02003e4c(a.x, b.x, w);
                a.y = Lerp_02003e4c(a.y, b.y, w);
                a.z = Lerp_02003e4c(a.z, b.z, w);
                s32 sh = obj->b->shift;
                a.x >>= sh;
                a.y >>= sh;
                a.z >>= sh;
                Vec_02003e4c *o = (Vec_02003e4c *)&obj->b->out[i * 18 + 10];
                Vec_02003e4c t;
                *(s32 *)&t.x = a.x;
                *(s32 *)&t.y = a.y;
                *(s32 *)&t.z = a.z;
                *o = t;
            }
            if (hasS) {
                s32 sz, sy, sx;
                GetScale_02003e4c(anim, idx, f0, &scale.x, &scale.y, &scale.z);
                GetScale_02003e4c(anim, idx, f1, &sx, &sy, &sz);
                s32 cx = Lerp_02003e4c(scale.x, sx, w);
                s32 cy = Lerp_02003e4c(scale.y, sy, w);
                s32 cz = Lerp_02003e4c(scale.z, sz, w);
                Vec_02003e4c *o = (Vec_02003e4c *)&obj->b->out[i * 18 + 13];
                scale.x = cx;
                scale.y = cy;
                scale.z = cz;
                o->x = cx;
                o->y = cy;
                o->z = cz;
            }
            if (hasR) {
                GetRot_02003e4c(anim, idx, f0, &ax, &ay, &az);
                GetRot_02003e4c(anim, idx, f1, &bx, &by, &bz);
                ax = LerpA_02003e4c(ax, bx, w);
                ay = LerpA_02003e4c(ay, by, w);
                az = LerpA_02003e4c(az, bz, w);
                Mtx33_FromEuler((s32 *)&mtx, ax, ay, az);
                *(Mtx_02003e4c *)&obj->b->out[i * 18 + 1] = mtx;
            }
        } else {
            if (hasT) {
                Triple_02003e4c a;
                GetTrans_02003e4c(anim, idx, f0, &a);
                s32 sh = obj->b->shift;
                a.x >>= sh;
                a.y >>= sh;
                a.z >>= sh;
                Vec_02003e4c *o = (Vec_02003e4c *)&obj->b->out[i * 18 + 10];
                Vec_02003e4c t;
                *(s32 *)&t.x = a.x;
                *(s32 *)&t.y = a.y;
                *(s32 *)&t.z = a.z;
                *o = t;
            }
            if (hasS) {
                GetScale_02003e4c(anim, idx, f0, &scale.x, &scale.y, &scale.z);
                *(Vec_02003e4c *)&obj->b->out[i * 18 + 13] = scale;
            }
            if (hasR) {
                GetRot_02003e4c(anim, idx, f0, &ax, &ay, &az);
                Mtx33_FromEuler((s32 *)&mtx, ax, ay, az);
                *(Mtx_02003e4c *)&obj->b->out[i * 18 + 1] = mtx;
            }
        }
    }
}

}

/* Changes register priority in the whole function; without it 159 bytes differ. */
#pragma opt_dead_assignments off

static inline Mdl_020046e4 *Cur_020046e4(Model *own)
{
    return (Mdl_020046e4 *)own->lods[own->currentLod].data;
}

static inline void GetState_020046e4(Mdl_020046e4 *mdl, State_020046e4 *st)
{
    st->id = mdl->id;
    st->frame = mdl->frame;
}

/* same helper shape as in ModelAnimState_Apply */
static inline void SetPair_020046e4(Mdl_020046e4 *mdl, const u32 *id, const u32 *frame)
{
    mdl->id = *id;
    mdl->frame = *frame;
}

static inline void SetDone_020046e4(Mdl_020046e4 *mdl, const u8 *v)
{
    mdl->done = *v;
}

/* header pointer advanced by i entries, so e[0] of the result is entry i.
 * The size must be signed: an unsigned i * size is not shared with &hdr->e[i]. */
static inline TexAnimFile *At_020046e4(TexAnim *anm, s32 i)
{
    return (TexAnimFile *)((u8 *)anm->data + i * (s32)sizeof(TexAnimEntry));
}

static inline int Get_020046e4(s32 **tbl, AnimTrack *t, s32 frame)
{
    s32 n;
    s32 *p;
    s32 f;
    s32 off;

    n = t->count;
    off = t->offset;
    f = frame;
    p = *tbl;
    if (f >= n) {
        f = n - 1;
    }
    return p[off + f];
}

static inline void SinCos_020046e4(u16 a, u32 *s, u32 *c)
{
    *s = FX_SinCosTable_[(a >> 4) * 2];
    *c = FX_SinCosTable_[(a >> 4) * 2 + 1];
}

static inline fx32 Mul_020046e4(s32 a, s32 b)
{
    return (fx32)(((s64)a * b) >> 12);
}

/* texture SRT animation: writes the texture matrix of every animated material */
void TexAnimState_Apply(TexAnimState *obj, Model *own)
{
    s32 frame;
    s32 i;
    s32 m;
    s32 newId;
    s32 newFrame;
    Mdl_020046e4 *mdl;
    State_020046e4 want;
    State_020046e4 st;

    frame = obj->frame >> 12;
    mdl = Cur_020046e4(own);
    want.id = obj->anim->key.hash;
    want.frame = frame;
    GetState_020046e4(mdl, &st);
    if (want.id == st.id && want.frame == st.frame) {
        return;
    }
    for (i = 0; i < obj->anim->data->numEntries; i++) {
        m = ModelData_FindMaterial((ModelData *)Cur_020046e4(own), At_020046e4(obj->anim, i)->entries[0].material);
        if (m >= 0) {
            s32 rot;
            u32 w;
            s32 sy;
            s32 sx;
            s32 ty;
            s32 tx;
            u32 h;
            TexAnim *anm = obj->anim;
            TexAnimEntry *e = &anm->data->entries[i];

            tx = Get_020046e4(&anm->transKeys, &e->transX, frame);
            ty = Get_020046e4(&anm->transKeys, &e->transY, frame);
            sx = Get_020046e4(&anm->scaleKeys, &e->scaleX, frame);
            sy = Get_020046e4(&anm->scaleKeys, &e->scaleY, frame);
            rot = Get_020046e4(&anm->rotKeys, &e->rot, frame);
            w = Cur_020046e4(own)->mat->tex[m].v0;
            h = Cur_020046e4(own)->mat->tex[m].e1;

            if (rot == 0 && sx == 0x1000 && sy == 0x1000) {
                sTexMtx[0] = 0x1000;
                sTexMtx[1] = 0;
                sTexMtx[4] = 0;
                sTexMtx[5] = 0x1000;
                sTexMtx[12] = -(tx << 4) * w;
                sTexMtx[13] = (ty << 4) * h;
            } else {
                fx32 s;
                fx32 c;
                u16 idx = (u16)(((s64)rot * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
                fx32 sxs;
                fx32 sxc;
                fx32 sys;
                fx32 syc;

                SinCos_020046e4(idx, (u32 *)&s, (u32 *)&c);
                sxs = Mul_020046e4(sx, s);
                sxc = Mul_020046e4(sx, c);
                sys = Mul_020046e4(sy, s);
                syc = Mul_020046e4(sy, c);
                sTexMtx[0] = sxc;
                sTexMtx[1] = sys * -h / w;
                sTexMtx[4] = sxs * w / h;
                sTexMtx[5] = syc;
                sTexMtx[12] = ((sx - (sxs + sxc)) * w << 3) - w * (fx32)(((s64)sx * tx) >> 8);
                sTexMtx[13] = h * (fx32)(((s64)sy * ty) >> 8) + (h * (sys - syc - sy + 0x2000) << 3);
            }
            do {
                ModelData_SetTextureMatrix((ModelData *)Cur_020046e4(own), m, (W9Blob40 *)sTexMtx);
                m = ModelData_FindNextMaterial((ModelData *)Cur_020046e4(own), m, At_020046e4(obj->anim, i)->entries[0].material);
            } while (m >= 0);
        }
    }
    {
        u8 done = 1;
        SetDone_020046e4(Cur_020046e4(own), &done);
    }
    newId = obj->anim->key.hash;
    newFrame = frame;
    SetPair_020046e4(Cur_020046e4(own), (u32 *)&newId, (u32 *)&newFrame);
}

#pragma opt_dead_assignments reset

