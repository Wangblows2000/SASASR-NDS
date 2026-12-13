#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 data_02118ac8;

void func_02055800(s32 p0, UnkStruct_w15arg *p1) {
    data_02118ac8 = p1->val[0] ? TRUE : FALSE;
}

#pragma thumb reset
