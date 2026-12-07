#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { s32 f[8]; } UnkG_02054828;
extern UnkG_02054828 *data_02114f18;
extern void *data_021151ec;
BOOL func_0203c8f8(void *p);
void func_0203c8fc(void *p, s32 v);
void func_0206c650(void *p, s32 v);

static inline BOOL Check_02054828(void) {
    UnkG_02054828 *g = data_02114f18;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (g->f[4] != 0) {
        return TRUE;
    }
    return FALSE;
}

void func_02054828(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054828()) {
        func_0206c650(p1->f14, 1);
    } else {
        func_0206c650(p1->f14, 0);
    }
}

#pragma thumb reset
