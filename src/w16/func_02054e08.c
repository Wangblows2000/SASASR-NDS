#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { s32 f[19]; u8 b4c; } UnkG_02054e08;
extern UnkG_02054e08 *data_02114f18;
extern void *data_021151ec;
BOOL func_0203c8f8(void *p);
void func_0203c8fc(void *p, s32 v);
void func_0206c650(void *p, s32 v);

static inline s32 Check_02054e08(void) {
    UnkG_02054e08 *g = data_02114f18;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return -1;
    }
    return g->f[15];
}

void func_02054e08(s32 p0, UnkStruct_w15arg *p1) {
    func_0206c650(p1->f14, Check_02054e08());
}

#pragma thumb reset
