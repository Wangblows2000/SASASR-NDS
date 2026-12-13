#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_0200fa28;

typedef struct {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
} UnkStruct_027e011c_0200fa28;

typedef struct {
    u8 pad0[4];
    u32 f4;
} UnkCnt_0200fa28;

typedef struct {
    void *src;
    u8 pad4[4];
    u32 size;
} UnkDma_0200fa28;

typedef struct {
    u8 pad0[0x10];
    Vec_0200fa28 pos;
    u16 f1c;
    u8 pad1e[2];
    s32 f20;
    s32 f24;
} UnkStruct_0200fa28;

extern UnkStruct_027e011c_0200fa28 data_027e011c;
extern UnkCnt_0200fa28 *data_027e0098;
extern u8 data_027e0124[];
extern u8 data_01ffff48[];
extern u32 data_02113a80;
extern UnkDma_0200fa28 data_02114630;

void func_020d5158(void *a, void *b);
void func_020393a8(void);
void func_020c6050(void);
void func_01fffa40(u32 ch, const void *src, u32 size);

static inline void Set(u32 *d, u32 v)
{
    *d = v;
}

static inline void PolyAttr(s32 light, s32 mode, s32 cull, s32 id, s32 alpha, s32 misc)
{
    *(vu32 *)0x040004a4 = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16);
}

#pragma thumb on
void func_0200fa28(UnkStruct_0200fa28 *o)
{
    if (o->f20 != 0) {
        Vec_0200fa28 s;
        s32 sc = o->f24;
        Set((u32 *)&s.x, sc);
        Set((u32 *)&s.y, sc);
        Set((u32 *)&s.z, sc);
        data_027e011c.f38 = s.x >> 3;
        data_027e011c.f3c = s.y >> 3;
        data_027e011c.f40 = s.z >> 3;
        func_020d5158(data_01ffff48, data_027e0124);
        {
            Vec_0200fa28 *p = &o->pos;
            s32 y = p->y;
            s32 z = p->z;
            data_027e011c.f2c = o->pos.x >> 3;
            data_027e011c.f30 = y >> 3;
            data_027e011c.f34 = z >> 3;
        }
        func_020393a8();
        func_020c6050();
        {
            s32 alpha = o->f20;
            UnkCnt_0200fa28 *c = data_027e0098;
            u32 n = c->f4 + 1;
            c->f4 = n;
            PolyAttr(0, 0, 3, n % 63, alpha, 0x8000);
        }
        *(vu32 *)0x040004c4 = 0x8000;
        *(vu32 *)0x040004c0 = 0x8000 | o->f1c;
        func_01fffa40(data_02113a80, data_02114630.src, data_02114630.size);
    }
}
#pragma thumb reset
