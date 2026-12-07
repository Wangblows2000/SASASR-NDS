#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { u8 pad[0x10]; s32 f10; } UnkG_020545a8;
extern UnkG_020545a8 *data_02114f18;
extern void *data_021151ec;
BOOL func_0203c8f8(void *p);
void func_0203c8fc(void *p, s32 v);
void func_0206c650(void *p, s32 v);

static inline BOOL Check_020545a8(void) {
    UnkG_020545a8 *g = data_02114f18;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (g->f10 == 1) {
        return TRUE;
    }
    return FALSE;
}

void func_020545a8(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_020545a8()) {
        func_0206c650(p1->f14, 1);
    } else {
        func_0206c650(p1->f14, 0);
    }
}

#pragma thumb reset
