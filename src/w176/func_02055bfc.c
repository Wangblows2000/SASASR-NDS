#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 data_02118c0c[];
void func_02064bf8(void *o, s32 a, s32 b);

void func_02055bfc(s32 p0, UnkStruct_w15arg *p1) {
    func_02064bf8(data_02118c0c, p1->val[0], p1->val[1]);
}

#pragma thumb reset
