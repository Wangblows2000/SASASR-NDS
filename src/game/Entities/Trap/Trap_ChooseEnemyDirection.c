#include <nitro/types.h>
#include "w13/rand.h"

typedef struct { s32 x, y, z; } Vec_02035e74;

typedef struct {
    u8 pad0[0x10];
    void *f10;
} Sub40_02035e74;

typedef struct {
    u8 pad0[4];
    Vec_02035e74 pos;
    u8 pad10[0x40 - 0x10];
    Sub40_02035e74 *f40;
    u8 pad44[0xcc - 0x44];
    Vec_02035e74 tgt;
    u8 padd8[0xfc - 0xd8];
    Vec_02035e74 dir;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    s32 f118;
    u8 pad11c[4];
    s32 f120;
    u8 pad124[0x140 - 0x124];
    s32 f140;
} Obj_02035e74;

extern UnkRand_w13 data_0211514c;

void VEC_Normalize(Vec_02035e74 *, Vec_02035e74 *);
void AnimPlayer_Play(void *, s32, s32, s32, s32, s32);
void AnimPlayer_SetDefault(void *, s32, s32, s32);
s32 FX_Atan2(s32, s32);

#define ABS_02035e74(a) ((a) < 0 ? -(a) : (a))
#define MAX_02035e74(a, b) ((a) >= (b) ? (a) : (b))

static inline void SetV_02035e74(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline s32 Dist_02035e74(Vec_02035e74 *a, Vec_02035e74 *b)
{
    s32 dx = ABS_02035e74(a->x - b->x);
    s32 dy = ABS_02035e74(a->y - b->y);
    s32 dz = ABS_02035e74(a->z - b->z);
    return MAX_02035e74(dx, MAX_02035e74(dy, dz));
}

#pragma thumb on

void Trap_ChooseEnemyDirection(Obj_02035e74 *o)
{
    s32 dx;
    s32 dy;
    s32 dz;
    s32 r;

    if (o->f120 != 2 && o->f120 != 1) {
        return;
    }
    dx = ABS_02035e74(o->pos.x - o->tgt.x);
    dy = ABS_02035e74(o->pos.y - o->tgt.y);
    dz = ABS_02035e74(o->pos.z - o->tgt.z);
    dx = MAX_02035e74(dx, MAX_02035e74(dy, dz));
    if (dx > 0x64000) {
        Vec_02035e74 v;
        SetV_02035e74((s32 *)&v, o->tgt.x - o->pos.x, o->tgt.y - o->pos.y, o->tgt.z - o->pos.z);
        o->dir.x = v.x;
        o->dir.y = v.y;
        o->dir.z = v.z;
        o->dir.y = 0;
        o->f10c = 200;
    } else {
        do {
            s32 a = Rand32_w13(&data_0211514c, 0x2000);
            s32 b = Rand32_w13(&data_0211514c, 0x2000);
            o->dir.x = a - 0x1000;
            o->dir.y = 0;
            o->dir.z = b - 0x1000;
        } while (o->dir.x == 0 && o->dir.z == 0);
        o->f10c = 100;
    }
    VEC_Normalize(&o->dir, &o->dir);
    o->f120 = 1;
    AnimPlayer_Play(o->f40->f10, o->f140, 0, 0x1000, 4, 0);
    AnimPlayer_SetDefault(o->f40->f10, o->f140, 0x1000, 0);
    r = FX_Atan2(o->dir.x, o->dir.z);
    o->f114 = r;
    if (r < o->f110) {
        o->f118 = -0x3d;
    } else {
        o->f118 = 0x3d;
    }
}

#pragma thumb reset
