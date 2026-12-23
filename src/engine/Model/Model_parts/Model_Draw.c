#include <nitro/types.h>
#include "base.h"

typedef struct AnimTrack AnimTrack;
typedef struct D09c_020395e0 D09c_020395e0;
typedef struct D11c_020395e0 D11c_020395e0;
typedef struct Info_020395e0 Info_020395e0;
typedef struct Key_020395e0 Key_020395e0;
typedef struct ModelAnim ModelAnim;
typedef struct ModelAnimFile ModelAnimFile;
typedef struct ModelAnimJoint ModelAnimJoint;
typedef struct ModelAnimState ModelAnimState;
typedef struct Model_020395e0 Model_020395e0;
typedef struct NameHash NameHash;
typedef struct Obj_020395e0 Obj_020395e0;
typedef struct SceneLight SceneLight;
typedef struct VecFx32 VecFx32;

struct NameHash {
    /* 000 */ u32 hash;
};

typedef s32 fx32;

struct VecFx32 {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
};

struct ModelAnimState {
    /* 000 */ fx32 frame;
    /* 004 */ fx32 weight;
    /* 008 */ ModelAnim *anim;
    /* 00c */ u8 interpolate;  /* 1 = blend between two frames by the fraction of frame */
};

struct AnimTrack {
    /* 000 */ s32 count;
    /* 004 */ s32 offset;
};

struct ModelAnim {
    /* 000 */ void *unk_0;
    /* 004 */ NameHash key;  /* default package + name */
    /* 008 */ s32 refCount;
    /* 00c */ ModelAnimFile *data;  /* 0 while a streamed animation is not in memory */
    /* 010 */ NameHash package;
    /* 014 */ NameHash name;
    /* 018 */ u8 isStreamed;  /* 1 = created without loading, holds no resource reference */
    /* 019 */ u8 pad_19[0x3];
    /* 01c */ s32 fileSize;  /* 1 when loaded at once */
    /* 020 */ u8 *rotKeys;
    /* 024 */ s32 numRotKeys;  /* 1/256 turn */
    /* 028 */ fx32 *transKeys;
    /* 02c */ s32 numTransKeys;
    /* 030 */ fx32 *scaleKeys;
    /* 034 */ s32 numScaleKeys;
};

struct ModelAnimJoint {
    /* 000 */ AnimTrack rot[3];
    /* 018 */ AnimTrack trans[3];
    /* 030 */ AnimTrack scale[3];
};

struct ModelAnimFile {
    /* 000 */ u32 unk_00;
    /* 004 */ s32 numFrames;
    /* 008 */ s32 numJoints;
    /* 00c */ ModelAnimJoint joints[1];
};

struct SceneLight {
    /* 000 */ VecFx32 direction;  /* start (-7fff, 0, 0) */
    /* 00c */ u16 colour;  /* start 7c1f */
    /* 00e */ u16 ambient;  /* race default 3e34 */
};

struct Info_020395e0 {
    u8 pad0[4];
    u32 shift;
};

struct Model_020395e0 {
    u8 pad0[0xc];
    u8 fc;
    u8 padd[0x20 - 0xd];
    Info_020395e0 *f20;
};

struct Key_020395e0 {
    Model_020395e0 *m;
    s32 t;
};

struct Obj_020395e0 {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x14 - 0xf];
    Key_020395e0 *f14;
    s32 f18;
    s32 f1c;
    VecFx32 *f20;
    void *f24;
    VecFx32 *f28;
    u8 pad2c;
    u8 f2d;
    u8 f2e;
    u8 pad2f[0x44 - 0x2f];
    s32 f44;
    s32 f48;
    u16 f4c;
    u16 f4e;
    s32 f50;
    s32 f54;
    s32 f58;
    BOOL (*f5c)(void *);
    void *f60;
    void (*f64)(void *);
    void *f68;
    ModelAnimState *f6c[2];
    s32 f74;
    void *f78;
    void *f7c;
    void *f80;
    s32 f84;
};

struct D11c_020395e0 {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x2c - 8];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    u8 pad44[0x68 - 0x44];
    u32 f68;
};

struct D09c_020395e0 {
    u8 pad0[0x4c];
    u32 f4c;
};

extern SceneLight *gSceneLight;
extern D11c_020395e0 data_027e011c;
extern u8 data_027e0124[];
extern D09c_020395e0 gG3dState;

void ModelData_SetAmbient(Model_020395e0 *m, u16 v);
void MI_Copy36B(void *src, void *dst);
void ModelAnimState_Apply(ModelAnimState *a, Obj_020395e0 *o, void *p, void *q, s32 first, s32 w, s32 flag);
void TexAnimState_Apply(void *p, Obj_020395e0 *o);
void ModelData_SetPolygonId(Model_020395e0 *m, s32 v);
void G3dState_Flush(void);
void ModelData_Draw(Model_020395e0 *m);

static inline void SetV_020395e0(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Shr3_020395e0(s32 *d, const s32 *v)
{
    d[0] = v[0] >> 3;
    d[1] = v[1] >> 3;
    d[2] = v[2] >> 3;
}

#pragma thumb on

void Model_Draw(Obj_020395e0 *o, s32 unused, s32 t)
{
    VecFx32 p;
    s32 i;
    BOOL flag = o->fe != 0 ? TRUE : FALSE;

    if (o->f2e) {
        o->f18 = o->f1c - 1;
        for (i = 0; i < o->f1c - 1; i++) {
            if (t < o->f14[i + 1].t) {
                o->f18 = i;
                break;
            }
        }
    }
    if (flag && o->f2d) {
        if (o->fe == 2) {
            ModelData_SetAmbient(o->f14[o->f18].m, o->f4c);
        } else {
            ModelData_SetAmbient(o->f14[o->f18].m, gSceneLight->ambient);
        }
    }
    o->f48 = t;
    {
        u32 sh = o->f14[o->f18].m->f20->shift;
        VecFx32 *v = o->f28;
        SetV_020395e0((s32 *)&p, v->x << sh, v->y << sh, v->z << sh);
    }
    data_027e011c.f38 = p.x >> 3;
    data_027e011c.f3c = p.y >> 3;
    data_027e011c.f40 = p.z >> 3;
    MI_Copy36B(o->f24, data_027e0124);
    {
        s32 q[3];
        VecFx32 *w = o->f20;
        q[0] = w->x;
        q[1] = w->y;
        q[2] = w->z;
        Shr3_020395e0(&data_027e011c.f2c, q);
    }
    if (o->f5c != NULL && !o->f5c(o->f60)) {
        return;
    }
    if (o->f74 != 0) {
        BOOL f2;
        if (t > 0x15e000 && o->f44 != 0x1000) {
            f2 = TRUE;
        } else {
            f2 = FALSE;
        }
        if (o->f74 == 2 && o->f6c[0]->weight == 0x1000) {
            ModelAnimState_Apply(o->f6c[0], o, o->f7c, o->f80, 1, 0x1000, f2);
        } else if (o->f74 == 2 && o->f6c[1]->weight == 0x1000) {
            ModelAnimState_Apply(o->f6c[1], o, o->f7c, o->f80, 1, 0x1000, f2);
        } else {
            for (i = 0; i < o->f74; i++) {
                ModelAnimState *a = o->f6c[i];
                ModelAnimState_Apply(a, o, o->f7c, o->f80, i == 0 ? 1 : 0, a->weight, f2);
            }
        }
    }
    if (o->f74 != 0) {
        o->f14[o->f18].m->fc = 1;
    }
    if (o->f78 != NULL) {
        TexAnimState_Apply(o->f78, o);
    }
    if (o->f84 != -1) {
        ModelData_SetPolygonId(o->f14[o->f18].m, o->f84);
    }
    if (o->fe == 2) {
        data_027e011c.f4 = ((s16)o->f50 >> 3 & 0x3ff) | (((s16)o->f54 >> 3 & 0x3ff) << 10) | (((s16)o->f58 >> 3 & 0x3ff) << 20);
        gG3dState.f4c = o->f4e;
        data_027e011c.f68 |= 2;
    }
    G3dState_Flush();
    ModelData_Draw(o->f14[o->f18].m);
    if (o->f64 != NULL) {
        o->f64(o->f68);
    }
}

#pragma thumb reset
