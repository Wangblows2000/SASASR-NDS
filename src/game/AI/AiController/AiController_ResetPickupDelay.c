#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x938];
    s32 f938;
    u8 pad93c[0xa80 - 0x93c];
    u64 x;
    u64 mul;
    u64 add;
} UnkOwner_0201a5e4;

typedef struct {
    u8 pad0[4];
    UnkOwner_0201a5e4 *f4;
    u8 pad8[0x78 - 8];
    u32 f78;
    u8 pad7c[0x84 - 0x7c];
    u8 f84;
    u8 pad85[0x88 - 0x85];
    s32 f88;
} UnkStruct_0201a5e4;

static inline u32 Rand_0201a5e4(UnkOwner_0201a5e4 *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

void AiController_ResetPickupDelay(UnkStruct_0201a5e4 *p) {
    UnkOwner_0201a5e4 *o;
    p->f78 = 2;
    if (p->f84 != 0) {
        return;
    }
    o = p->f4;
    switch (o->f938) {
    case 7:
    case 8:
    case 10:
        p->f78 = (Rand_0201a5e4(o, 0x3c) + 0x3c) / 5;
        break;
    case 9:
        p->f78 = (Rand_0201a5e4(o, 0x78) + 0x78) / 5;
        break;
    case 13:
    case 14:
    case 15:
        p->f78 = (Rand_0201a5e4(o, 0x78) + 0x78) / 5;
        break;
    case 3:
        p->f78 = (Rand_0201a5e4(o, 0xb4) + 0x3c) / 5;
        break;
    case 4:
    case 16:
        p->f78 = (Rand_0201a5e4(o, 0x78) + 0x3c) / 5;
        break;
    case 18:
        p->f78 = (Rand_0201a5e4(o, 0x3c) + 0x3c) / 5;
        break;
    }
    switch (p->f88) {
    case 0:
        p->f78 += 0x78;
        break;
    case 1:
        p->f78 += 0x3c;
        break;
    case 2:
        break;
    }
}

#pragma thumb reset
