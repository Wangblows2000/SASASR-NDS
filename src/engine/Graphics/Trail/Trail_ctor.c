#include <nitro/types.h>
#include <w1/handle.h>

typedef struct {
    s32 x, y, z;
} Vec_0203c6cc;

typedef struct {
    u32 f0;
    Vec_0203c6cc pos;           /* 0x04 */
    fx32 mtx[9];                /* 0x10 */
} Src_0203c6cc;

typedef struct {
    const void *vtbl;           /* 0x000 */
    u8 f4;                      /* 0x004 */
    u8 pad5[3];
    s32 f8;                     /* 0x008 */
    s16 fc;                     /* 0x00c */
    u8 fe;                      /* 0x00e */
    u8 ff;                      /* 0x00f */
    Src_0203c6cc *src;          /* 0x010 */
    Vec_0203c6cc pts[32];       /* 0x014 */
    Vec_0203c6cc offset;        /* 0x194 */
    s32 f1a0;                   /* 0x1a0 */
    s32 f1a4;                   /* 0x1a4 */
    s32 f1a8;                   /* 0x1a8 */
    u16 f1ac;                   /* 0x1ac */
    u8 pad1ae[2];
    void *tex;                  /* 0x1b0 */
} UnkStruct_0203c6cc;

extern u8 Trail_vtable[];
extern char data_02107f30[];
extern char data_02107f38[];
extern char data_02107f48[];
extern void *gAssetCache;
extern Vec_0203c6cc gVecZero;

u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
void *AssetCache_Find(void *mgr, UnkStruct_Handle4 key);
void *Texture_Load(UnkStruct_Handle4 a, const char *b, u32 c, u32 d, u32 e);
void Texture_Upload(void *p);
void MTX_MultVec33(const Vec_0203c6cc *v, const fx32 *m, Vec_0203c6cc *out);

#pragma thumb on

static inline void SetU(u32 *out, u32 v)
{
    *out = v;
}

static inline void SetV(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void CopyV(Vec_0203c6cc *d, const Vec_0203c6cc *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

UnkStruct_0203c6cc *Trail_ctor(UnkStruct_0203c6cc *p, Src_0203c6cc *src, s32 a2, u16 a3, const Vec_0203c6cc *pos)
{
    Vec_0203c6cc v;
    s32 py;
    s32 pz;
    s32 i;
    fx32 x;
    fx32 y;
    fx32 z;

    p->f4 = 1;
    p->f8 = -1;
    p->fc = -1;
    p->fe = 0;
    p->ff = 1;
    p->vtbl = Trail_vtable;
    p->src = src;
    p->f1a0 = a2;
    p->f1ac = a3;
    x = src->pos.x;
    y = src->pos.y;
    z = src->pos.z;
    if (p->offset.x != 0 || p->offset.y != 0 || p->offset.z != 0) {
        Vec_0203c6cc t;
        MTX_MultVec33(&p->offset, src->mtx, &t);
        x += t.x;
        y += t.y;
        z += t.z;
    }
    i = 0;
    pz = z >> 10;
    py = y >> 10;
    for (; i < 32; i++) {
        SetV((s32 *)&v, x >> 10, py, pz);
        CopyV(&p->pts[i], &v);
    }
    p->f1a4 = 0;
    p->f1a8 = 0;
    {
        UnkStruct_Handle4 h;
        h.v = NameHash_FromString(&h, data_02107f30);
        p->tex = AssetCache_Find(gAssetCache, h);
    }
    if (p->tex == NULL) {
        UnkStruct_Handle4 h;
        s32 none;
        SetU((u32 *)&none, -1);
        h.v = NameHash_FromString(&h, data_02107f38);
        p->tex = Texture_Load(h, data_02107f48, 6, 0, none);
        Texture_Upload(p->tex);
    }
    if (pos != NULL) {
        CopyV(&p->offset, pos);
    } else {
        CopyV(&p->offset, &gVecZero);
    }
    return p;
}

#pragma thumb reset
