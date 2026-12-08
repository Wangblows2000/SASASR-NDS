#include <nitro/types.h>
#include <w13/rand.h>

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
} UnkPart_0200a984;

typedef struct {
    s32 x;
    s32 y;
} UnkPos_0200a984;

typedef struct {
    u8 pad0[0xc];
    UnkPos_0200a984 pos[4];
    UnkPart_0200a984 *parts[4];
} UnkObj_0200a984;

extern UnkRand_w13 data_02115134;

s32 func_020ce0b0(s32 y, s32 x);

static inline void SetPos_0200a984(UnkPart_0200a984 *p, s32 x, s32 y)
{
    p->f10 = x;
    p->f14 = y;
}

static inline void SetScale_0200a984(UnkPart_0200a984 *p, s32 v)
{
    p->f18 = v;
    p->f1c = v;
}

#pragma thumb on

void func_0200a984(UnkObj_0200a984 *o)
{
    UnkRand_w13 *r;
    s32 i;

    r = &data_02115134;
    o->pos[0].x = Rand32_w13(r, 0x100) << 12;
    o->pos[0].y = 0xc0000;
    o->pos[1].x = 0x100000;
    o->pos[1].y = Rand32_w13(r, 0xc0) << 12;
    o->pos[2].x = Rand32_w13(r, 0x100) << 12;
    o->pos[2].y = 0x1000;
    o->pos[3].x = 0;
    o->pos[3].y = Rand32_w13(r, 0xc0) << 12;
    for (i = 0; i < 4; i++) {
        if (o->parts[i] != 0) {
            SetPos_0200a984(o->parts[i], o->pos[i].x, o->pos[i].y);
            SetScale_0200a984(o->parts[i], Rand32_w13(r, 0x1000) + 0x800);
            o->parts[i]->f20 = (u16)(func_020ce0b0(0x60000 - o->pos[i].y, 0x80000 - o->pos[i].x) + 0x4000);
        }
    }
}

#pragma thumb reset
