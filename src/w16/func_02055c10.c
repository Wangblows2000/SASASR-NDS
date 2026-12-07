#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064c18(void *p, s32 a, s32 b);
s32 func_02064c38(void *p, s32 a, s32 b, s32 c);
void func_0206c650(void *p, s32 v);

void func_02055c10(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode == 2) {
        func_0206c650(p1->f14, func_02064c18(data_02118c0c, p1->val[0], p1->val[1]));
    } else if (p1->mode == 3) {
        func_0206c650(p1->f14, func_02064c38(data_02118c0c, p1->val[0], p1->val[1], p1->val[2]));
    } else {
        func_0206c650(p1->f14, 0);
    }
}

#pragma thumb reset
