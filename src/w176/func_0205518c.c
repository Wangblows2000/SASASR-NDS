#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

void func_0204b6a0(s32 a, s32 b);

void func_0205518c(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode == 1) {
        func_0204b6a0(p1->val[0], 1);
    } else {
        func_0204b6a0(p1->val[0], p1->val[1]);
    }
}

#pragma thumb reset
