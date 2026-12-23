// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Track_02003e4c {
    s32 count;
    s32 offset;
};

struct Chan_02003e4c {
    Track_02003e4c rot[3];
    Track_02003e4c trans[3];
    Track_02003e4c scale[3];
};

struct Hdr_02003e4c {
    u8 pad0[8];
    s32 nch;
    Chan_02003e4c ch[1];
};

struct Anim_02003e4c {
    u8 pad0[0xc];
    Hdr_02003e4c *hdr;
    u8 pad10[0x10];
    u8 *rot;
    u32 pad24;
    s32 *trans;
    u32 pad2c;
    s32 *scale;
};

struct Mtx_02003e4c {
    s32 m[9];
};

/* plain triple: stays in registers; separate s32 locals give another spill slot order */
struct Triple_02003e4c {
    s32 x, y, z;
};

/* vector class with a constructor: stays in memory */
struct Vec_02003e4c {
    s32 x, y, z;
    Vec_02003e4c() {}
};

struct Body_02003e4c {
    u8 pad0[4];
    s32 shift;
    s32 nch;
    u8 padc[0x4bc - 0xc];
    s32 out[1]; /* 18 words per node: matrix at 1, translation at 10, scale at 13 */
};

struct Obj_02003e4c {
    u8 pad0[0x20];
    Body_02003e4c *b;
    u8 pad24[0x24];
    u8 idx[1];
};

extern "C" {

void Mtx33_FromEuler(Mtx_02003e4c *m, u16 x, u16 y, u16 z);

static inline int Min_02003e4c(int a, int b)
{
    return b <= a ? b : a;
}

static inline const Chan_02003e4c *GetCh_02003e4c(const Anim_02003e4c *a, s32 idx)
{
    return &a->hdr->ch[idx];
}

/* key of one track at frame f, clamped to the last key */
static inline s32 KeyT_02003e4c(const Anim_02003e4c *a, const Track_02003e4c *k, s32 f)
{
    const s32 *p;
    s32 x;
    s32 o;
    s32 n;

    n = k->count;
    o = k->offset;
    x = f;
    p = a->trans;
    if (x >= n) {
        x = n - 1;
    }
    return p[o + x];
}

static inline int KeyS_02003e4c(const Anim_02003e4c *a, const Track_02003e4c *k, s32 f)
{
    s32 n;
    const s32 *p;
    s32 x;
    s32 o;

    n = k->count;
    o = k->offset;
    x = f;
    p = a->scale;
    if (x >= n) {
        x = n - 1;
    }
    return p[o + x];
}

static inline u8 KeyR_02003e4c(const Anim_02003e4c *a, const Track_02003e4c *k, s32 f)
{
    s32 x;
    s32 o;
    const u8 *p;
    s32 n;

    n = k->count;
    o = k->offset;
    x = f;
    p = a->rot;
    if (x >= n) {
        x = n - 1;
    }
    return p[o + x];
}

static inline void GetTrans_02003e4c(const Anim_02003e4c *a, s32 idx, s32 f, Triple_02003e4c *v)
{
    const Chan_02003e4c *c = GetCh_02003e4c(a, idx);
    /* u32, not s32: the extra copy sets the register order of the whole block */
    u32 x = KeyT_02003e4c(a, &c->trans[0], f);
    u32 y = KeyT_02003e4c(a, &c->trans[1], f);
    u32 z = KeyT_02003e4c(a, &c->trans[2], f);

    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void GetScale_02003e4c(const Anim_02003e4c *a, s32 idx, s32 f, s32 *x, s32 *y, s32 *z)
{
    const Chan_02003e4c *c = GetCh_02003e4c(a, idx);

    *x = KeyS_02003e4c(a, &c->scale[0], f);
    *y = KeyS_02003e4c(a, &c->scale[1], f);
    *z = KeyS_02003e4c(a, &c->scale[2], f);
}

static inline void GetRot_02003e4c(const Anim_02003e4c *a, s32 idx, s32 f, u16 *x, u16 *y, u16 *z)
{
    const Chan_02003e4c *c = GetCh_02003e4c(a, idx);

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
void ModelAnimState_SetPose(void *self, Obj_02003e4c *obj, Anim_02003e4c *anim, BOOL skipStatic, fx32 w, s32 f0, s32 f1)
{
    s32 i;
    int n = Min_02003e4c(obj->b->nch, anim->hdr->nch);

    for (i = 0; i < n; i++) {
        Vec_02003e4c scale;
        Mtx_02003e4c mtx;
        BOOL hasT, hasR, hasS;
        s32 idx = obj->idx[i];
        /* shared by both branches below; block-local copies give another register order */
        u16 ax, ay, az;
        u16 bx, by, bz;

        if (skipStatic) {
            const Chan_02003e4c *c = &anim->hdr->ch[idx];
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
                Mtx33_FromEuler(&mtx, ax, ay, az);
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
                Mtx33_FromEuler(&mtx, ax, ay, az);
                *(Mtx_02003e4c *)&obj->b->out[i * 18 + 1] = mtx;
            }
        }
    }
}

}
