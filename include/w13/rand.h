/* w13: 64-bit LCG random context (data_02115134) and the g-state at data_027e0064+0xb0c. */
#ifndef W13_RAND_H
#define W13_RAND_H

#include <nitro/types.h>

typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} UnkRand_w13;

static inline u32 Rand32_w13(UnkRand_w13 *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

typedef struct {
    u8 pad[0xadc];
    u32 fadc;
    u32 fae0;
    u8 padae4[0x28];
    s32 n;
    u8 padb10[0x14];
    u32 flags[8];
    u32 vals[8];
    u32 extra[8];
} UnkG_w13;

#endif
