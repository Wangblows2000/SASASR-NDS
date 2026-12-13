// func_0203c880 main 0x0203c880: diff 2 bytes, 3 insns, 116/116 bytes, cc dsi/1.1, from src/w131/func_0203c880.c 2026-12-13T14:09:01
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec_0203c880;

typedef struct {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10[0x24];
} UnkSub_0203c880;

typedef struct {
    u8 pad0[0x10];
    UnkSub_0203c880 *f10;
    Vec_0203c880 arr[32];
    s32 f194[3];
    s32 f1a0;
    s32 f1a4;
    s32 f1a8;
} UnkStruct_0203c880;

void func_020ccd04(s32 *, void *, Vec_0203c880 *);

static inline void Set_0203c880(Vec_0203c880 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_0203c880(UnkStruct_0203c880 *p) {
    UnkSub_0203c880 *s = p->f10;
    s32 x = s->f4;
    s32 y = s->f8;
    s32 z = s->fc;
    s32 i;
    s32 sz, sy, sx;
    Vec_0203c880 t;
    Vec_0203c880 v;
    if (p->f194[0] != 0 || p->f194[1] != 0 || p->f194[2] != 0) {
        func_020ccd04(p->f194, s->f10, &t);
        x += t.x;
        y += t.y;
        z += t.z;
    }
    sz = z >> 10;
    i = 0;
    sy = y >> 10;
    sx = x >> 10;
    for (; i < 32; i++) {
        ((s32 *)&v)[0] = sx;
        ((s32 *)&v)[1] = sy;
        ((s32 *)&v)[2] = sz;
        p->arr[i].x = v.x;
        p->arr[i].y = v.y;
        p->arr[i].z = v.z;
    }
    p->f1a4 = 0;
    p->f1a8 = 0;
}

#pragma thumb reset
