#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xa80];
    u64 x;
    u64 mul;
    u64 add;
} UnkOwner_02019698;

static inline u32 Rand_02019698(UnkOwner_02019698 *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

typedef struct {
    u8 pad0[4];
    UnkOwner_02019698 *f4;
    u8 pad8[0x68 - 8];
    s32 f68;
    u8 pad6c[0x74 - 0x6c];
    u8 f74;
    u8 pad75[0x88 - 0x75];
    s32 f88;
    s32 f8c;
} UnkStruct_02019698;

extern u8 *data_027e0064;

void func_02019698(UnkStruct_02019698 *p, s32 mode) {
    if (*(s32 *)(data_027e0064 + 0xb08) != 0) {
        return;
    }
    p->f8c = mode;
    if (mode == 0) {
        p->f68 -= 0x33;
    }
    if (p->f8c != 2) {
        return;
    }
    switch (p->f88) {
    case 0:
        p->f68 += 0x66;
        if (Rand_02019698(p->f4, 100) < 50) {
            p->f74 = 1;
        }
        break;
    case 1:
        p->f68 += 0x9a;
        if (Rand_02019698(p->f4, 100) < 75) {
            p->f74 = 1;
        }
        break;
    case 2:
        p->f68 += 0xcd;
        p->f74 = 1;
        break;
    }
}

#pragma thumb reset
