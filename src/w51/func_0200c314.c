#include <nitro/types.h>

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} UnkVec_0200c314;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} UnkModel_0200c314;

typedef struct {
    s32 f0;
    u8 pad4[8];
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    UnkModel_0200c314 *f20;
} UnkEnt_0200c314;

typedef struct {
    u8 pad0[7];
    u8 f7;
    u8 pad8[0x248 - 8];
    UnkEnt_0200c314 *list[16];
    s32 count;
} UnkObj_0200c314;

extern s16 data_020fe5b8[];

void func_0203d2ec(UnkModel_0200c314 *m);

static inline void VecLerp_0200c314(const UnkVec_0200c314 *a, const UnkVec_0200c314 *b, fx32 t, UnkVec_0200c314 *out)
{
    out->x = a->x + (fx32)(((u64)(s64)t * (u64)(s64)(b->x - a->x)) >> 12);
    out->y = a->y + (fx32)(((u64)(s64)t * (u64)(s64)(b->y - a->y)) >> 12);
    out->z = a->z + (fx32)(((u64)(s64)t * (u64)(s64)(b->z - a->z)) >> 12);
}

#pragma thumb on

void func_0200c314(UnkObj_0200c314 *o)
{
    s32 i;

    if (!o->f7) {
        return;
    }
    for (i = 0; i < o->count; i++) {
        UnkVec_0200c314 cur;
        UnkVec_0200c314 dst;
        UnkEnt_0200c314 *e = o->list[i];
        UnkModel_0200c314 *m;

        cur.x = e->fc;
        cur.y = e->f10;
        cur.z = 0;
        dst.x = e->f14;
        dst.y = 0xb7000;
        dst.z = 0;
        m = e->f20;
        VecLerp_0200c314(&cur, &dst, e->f0 >> 3, &cur);
        cur.x += (data_020fe5b8[(e->f0 >> 5) * 2] * e->f18) >> 12;
        cur.y -= data_020fe5b8[(e->f0 >> 4) * 2] * e->f1c;
        m->f10 = cur.x;
        m->f14 = cur.y;
        func_0203d2ec(m);
    }
}

#pragma thumb reset
