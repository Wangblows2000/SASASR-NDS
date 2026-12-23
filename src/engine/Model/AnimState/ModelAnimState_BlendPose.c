// cc: dsi/1.2
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    s32 count;
    s32 offset;
} UnkTrack_02003404;

typedef struct {
    UnkTrack_02003404 tr[9];
} UnkChan_02003404;

typedef struct {
    u8 pad0[8];
    s32 nch;
    UnkChan_02003404 ch[1];
} UnkHdr_02003404;

typedef struct {
    u8 pad0[0xc];
    UnkHdr_02003404 *hdr;
    u8 pad10[0x10];
    u8 *rot;
    u32 pad24;
    s32 *trans;
    u32 pad2c;
    s32 *scale;
} UnkAnim_02003404;

typedef struct {
    s32 m[9];
} UnkMtx_02003404;

struct UnkVec_02003404 {
    s32 x, y, z;
    UnkVec_02003404() {}
    UnkVec_02003404(s32 ax, s32 ay, s32 az)
    {
        ((s32 *)this)[0] = ax;
        ((s32 *)this)[1] = ay;
        ((s32 *)this)[2] = az;
    }
    void operator=(const UnkVec_02003404 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    void operator+=(const UnkVec_02003404 &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
    }
};

struct UnkH_02003404 {
    u32 v;
    UnkH_02003404() {}
    UnkH_02003404(u32 x) : v(x) {}
    operator u32() const { return v; }
};

typedef struct {
    u8 pad0[4];
    s32 shift;
    s32 nch;
    u8 padc[0x438 - 0xc];
    UnkH_02003404 arg[0x21];
    s32 out[1];
} UnkB_02003404;

typedef struct {
    u8 pad0[0x20];
    UnkB_02003404 *b;
    u8 pad24[0x24];
    u8 idx[1];
} UnkObj_02003404;

typedef void (*UnkCb_02003404)(void *, UnkH_02003404, s32 *, s32 *, u16 *, u16 *, u16 *);

extern "C" void Mtx33_FromEuler(s32 *m, u16 x, u16 y, u16 z);

static inline int Get_s32(s32 **tab, UnkTrack_02003404 *t, s32 f)
{
    s32 n;
    s32 *p;
    s32 x;
    s32 o;

    n = t->count;
    o = t->offset;
    x = f;
    p = *tab;
    if (x >= n) {
        x = n - 1;
    }
    return p[o + x];
}

static inline u8 Get_u8(u8 **tab, UnkTrack_02003404 *t, s32 f)
{
    s32 n;
    u8 *p;
    s32 x;
    s32 o;

    n = t->count;
    o = t->offset;
    x = f;
    p = *tab;
    if (x >= n) {
        x = n - 1;
    }
    return p[o + x];
}

static inline UnkChan_02003404 *GetCh(UnkAnim_02003404 *a, u32 idx)
{
    return &a->hdr->ch[idx];
}

static inline void GetTrans(UnkAnim_02003404 *a, u32 idx, s32 f, s32 *x, s32 *y, s32 *z)
{
    UnkChan_02003404 *c = GetCh(a, idx);
    *x = Get_s32(&a->trans, &c->tr[3], f);
    *y = Get_s32(&a->trans, &c->tr[4], f);
    *z = Get_s32(&a->trans, &c->tr[5], f);
}

static inline void GetScale(UnkAnim_02003404 *a, u32 idx, s32 f, s32 *x, s32 *y, s32 *z)
{
    UnkChan_02003404 *c = GetCh(a, idx);
    *x = Get_s32(&a->scale, &c->tr[6], f);
    *y = Get_s32(&a->scale, &c->tr[7], f);
    *z = Get_s32(&a->scale, &c->tr[8], f);
}

static inline void GetRot(UnkAnim_02003404 *a, u32 idx, s32 f, u16 *rx, u16 *ry, u16 *rz)
{
    UnkChan_02003404 *c = GetCh(a, idx);
    *rx = Get_u8(&a->rot, &c->tr[0], f);
    *ry = Get_u8(&a->rot, &c->tr[1], f);
    *rz = Get_u8(&a->rot, &c->tr[2], f);
    *rx = *rx | (*rx << 8);
    *ry = *ry | (*ry << 8);
    *rz = *rz | (*rz << 8);
}

static inline UnkH_02003404 GetName(UnkObj_02003404 *o, s32 i)
{
    return o->b->arg[i];
}

static inline void AddM(UnkMtx_02003404 *a, const UnkMtx_02003404 *b)
{
    for (s32 k = 8; k >= 0; k--) {
        a->m[k] += b->m[k];
    }
}

static inline int Min(int a, int b)
{
    return b <= a ? b : a;
}

static inline void LerpVec(s32 *a, s32 x, s32 y, s32 z, fx32 w)
{
    a[0] = a[0] + (s32)(((s64)w * (x - a[0])) >> 12);
    a[1] = a[1] + (s32)(((s64)w * (y - a[1])) >> 12);
    a[2] = a[2] + (s32)(((s64)w * (z - a[2])) >> 12);
}

static inline u16 LerpAng(u16 a, u16 b, fx32 w)
{
    return a + (u16)(((s16)(b - a) * w) >> 12);
}

/* bone animation: samples (and blends by w) track frames f0/f1 of every joint, then sets or adds the scaled pose */
extern "C" void ModelAnimState_BlendPose(void *self, UnkObj_02003404 *obj, UnkAnim_02003404 *anim, UnkCb_02003404 cb, fx32 w, s32 f0, s32 f1, void *cbarg, BOOL set, fx32 scl)
{
    int i;
    int k;

    int n = Min(obj->b->nch, anim->hdr->nch);
    for (i = 0; i < n; i++) {
        s32 trans[3];
        s32 scale[3];
        UnkMtx_02003404 mtx;
        u16 rx;
        u16 ry;
        u16 rz;
        s16 idx = obj->idx[i];
        if (w != 0) {
            s32 bz, by, bx;
            s32 ez, ey, ex;
            u16 c0, c1, c2;
            GetTrans(anim, idx, f0, &trans[0], &trans[1], &trans[2]);
            GetTrans(anim, idx, f1, &bx, &by, &bz);
            LerpVec(trans, bx, by, bz, w);
            GetScale(anim, idx, f0, &scale[0], &scale[1], &scale[2]);
            GetScale(anim, idx, f1, &ex, &ey, &ez);
            LerpVec(scale, ex, ey, ez, w);
            GetRot(anim, idx, f0, &rx, &ry, &rz);
            GetRot(anim, idx, f1, &c0, &c1, &c2);
            rx = LerpAng(rx, c0, w);
            ry = LerpAng(ry, c1, w);
            rz = LerpAng(rz, c2, w);
        } else {
            GetTrans(anim, idx, f0, &trans[0], &trans[1], &trans[2]);
            GetScale(anim, idx, f0, &scale[0], &scale[1], &scale[2]);
            GetRot(anim, idx, f0, &rx, &ry, &rz);
        }
        if (cb != NULL) {
            cb(cbarg, GetName(obj, i), trans, scale, &rx, &ry, &rz);
        }
        Mtx33_FromEuler(mtx.m, rx, ry, rz);
        if (scl != 0x1000) {
            for (k = 8; k >= 0; k--) {
                mtx.m[k] = (mtx.m[k] * scl) >> 12;
            }
            trans[0] = (s32)(((s64)trans[0] * scl + 0x800) >> 12);
            trans[1] = (s32)(((s64)trans[1] * scl + 0x800) >> 12);
            trans[2] = (s32)(((s64)trans[2] * scl + 0x800) >> 12);
            scale[0] = (s32)(((s64)scale[0] * scl + 0x800) >> 12);
            scale[1] = (s32)(((s64)scale[1] * scl + 0x800) >> 12);
            scale[2] = (s32)(((s64)scale[2] * scl + 0x800) >> 12);
        }
        if (set) {
            s32 sh = obj->b->shift;
            *(UnkVec_02003404 *)&obj->b->out[i * 18 + 10] = UnkVec_02003404(trans[0] >> sh, trans[1] >> sh, trans[2] >> sh);
            {
                UnkVec_02003404 *o = (UnkVec_02003404 *)&obj->b->out[i * 18 + 13];
                o->x = scale[0];
                o->y = scale[1];
                o->z = scale[2];
            }
            *(UnkMtx_02003404 *)&obj->b->out[i * 18 + 1] = mtx;
        } else {
            s32 sh = obj->b->shift;
            *(UnkVec_02003404 *)&obj->b->out[i * 18 + 10] += UnkVec_02003404(trans[0] >> sh, trans[1] >> sh, trans[2] >> sh);
            *(UnkVec_02003404 *)&obj->b->out[i * 18 + 13] += *(UnkVec_02003404 *)scale;
            AddM((UnkMtx_02003404 *)&obj->b->out[i * 18 + 1], &mtx);
        }
    }
}
