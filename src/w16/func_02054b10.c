#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { u32 f[16]; } UnkG_02054b10;
extern UnkG_02054b10 *data_02114f18;
extern void *data_021151ec;
BOOL func_0203c8f8(void *p);
void func_0203c8fc(void *p, s32 v);
void func_0206c650(void *p, s32 v);

static inline BOOL Check_02054b10(void) {
    UnkG_02054b10 *g = data_02114f18;
    BOOL ret = FALSE;
    u32 v;
    BOOL r;
    BOOL b;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    v = g->f[12];
    r = TRUE;
    b = TRUE;
    if (v != 1 && v != 16) b = ret;
    if (!b) {
        if (v <= 16 || ((v - 16) & 3) != 0) {
            r = FALSE;
        }
    }
    return r;
}

void func_02054b10(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054b10()) {
        func_0206c650(p1->f14, 1);
    } else {
        func_0206c650(p1->f14, 0);
    }
}

#pragma thumb reset
