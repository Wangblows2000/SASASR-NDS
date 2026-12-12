// bss: 0x02120424-0x0212043c
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} UnkRand_02120424;

UnkRand_02120424 data_02120424 = {0};

void func_020d8564(u64 *mac);
u64 func_020d7dd8(void);

static inline u32 Next(UnkRand_02120424 *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

u32 func_0208f65c(u32 max) {
    if (data_02120424.x == 0 && data_02120424.mul == 0 && data_02120424.add == 0) {
        u64 seed;
        u64 tick;
        func_020d8564(&seed);
        tick = func_020d7dd8();
        seed = ((seed >> 24) & 0xffffff) | (tick << 24);
        data_02120424.x = seed;
        data_02120424.mul = 0x5d588b656c078965ULL;
        data_02120424.add = 0x269ec3;
    }
    return Next(&data_02120424, max);
}

#pragma thumb reset
