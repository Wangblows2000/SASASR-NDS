#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 *data_02114f18;

void func_02052cf0(s32 p0, UnkStruct_w15arg *p1) {
    data_02114f18[0x50] = p1->val[0] ? TRUE : FALSE;
}

#pragma thumb reset
