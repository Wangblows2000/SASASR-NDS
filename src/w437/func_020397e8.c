#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_020397e8;

typedef struct {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
} UnkStruct_027e011c_020397e8;

typedef struct {
    u8 pad0[0x20];
    u8 *f20;
} UnkModel_020397e8;

typedef struct {
    UnkModel_020397e8 *m;
    u32 f4;
} UnkEntry_020397e8;

typedef struct {
    u8 pad0[0x14];
    UnkEntry_020397e8 *f14;
    s32 f18;
    u8 pad1c[4];
    Vec_020397e8 *f20;
    void *f24;
    Vec_020397e8 *f28;
} UnkStruct_020397e8;

extern UnkStruct_027e011c_020397e8 data_027e011c;
extern u8 data_027e0124[];
extern u32 data_02113a80;

void func_020d5158(void *a, void *b);
void func_020393a8(void);
void func_02039878(void *);
void func_020d4fb0(u32 ch, const void *src, u32 size, void (*cb)(void *), void *arg);

static inline void VecSet(s32 *a, s32 x, s32 y, s32 z)
{
    a[0] = x;
    a[1] = y;
    a[2] = z;
}

#pragma thumb on
void func_020397e8(UnkStruct_020397e8 *o)
{
    Vec_020397e8 s;
    s32 sh = *(s32 *)(o->f14[o->f18].m->f20 + 4);
    Vec_020397e8 *v = o->f28;
    VecSet((s32 *)&s, v->x << sh, v->y << sh, v->z << sh);
    data_027e011c.f38 = s.x >> 3;
    data_027e011c.f3c = s.y >> 3;
    data_027e011c.f40 = s.z >> 3;
    func_020d5158(o->f24, data_027e0124);
    {
        Vec_020397e8 *p = o->f20;
        s32 y = p->y;
        s32 z = p->z;
        data_027e011c.f2c = p->x >> 3;
        data_027e011c.f30 = y >> 3;
        data_027e011c.f34 = z >> 3;
    }
    func_020393a8();
    {
        u8 *b = o->f14[o->f18].m->f20;
        func_020d4fb0(data_02113a80, b + 0x4bc, *(u32 *)(b + 0x4b8), func_02039878, 0);
    }
}
#pragma thumb reset
