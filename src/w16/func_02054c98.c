#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { s32 f[8]; } UnkG_02054c98;
extern UnkG_02054c98 *data_02114f18;
extern void *data_021151ec;
BOOL func_0203c8f8(void *p);
void func_0203c8fc(void *p, s32 v);
void func_0206c650(void *p, s32 v);

static inline BOOL CheckA_02054c98(void) {
    UnkG_02054c98 *g = data_02114f18;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (g->f[0] == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL CheckB_02054c98(void) {
    UnkG_02054c98 *g = data_02114f18;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (g->f[4] == 1) {
        return TRUE;
    }
    return FALSE;
}

void func_02054c98(s32 p0, UnkStruct_w15arg *p1) {
    if (CheckA_02054c98() || CheckB_02054c98()) {
        func_0206c650(p1->f14, 1);
    } else {
        func_0206c650(p1->f14, 0);
    }
}

#pragma thumb reset
