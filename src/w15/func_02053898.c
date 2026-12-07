#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct {
    u32 x;
    u32 mul;
    u32 add;
} UnkRand_02053898;

extern UnkRand_02053898 data_02118a08;
void func_0206c68c(void *p, s32 v);

static inline u16 Rand16_02053898(UnkRand_02053898 *c, u16 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return c->x >> 16;
    }
    return ((c->x >> 16) * max) >> 16;
}

void func_02053898(s32 p0, UnkStruct_w15arg *p1) {
    u16 lo = p1->val[0];
    u16 hi = p1->val[1];
    func_0206c68c(p1->f14, lo + Rand16_02053898(&data_02118a08, hi - lo));
}

#pragma thumb reset
