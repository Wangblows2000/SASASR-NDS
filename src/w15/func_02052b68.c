#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

s32 func_02013048(s32 i);
void func_0206c650(void *p, s32 v);

void func_02052b68(s32 p0, UnkStruct_w15arg *p1) {
    s32 x;
    s32 i;
    x = p1->val[0];
    for (i = 0; i < 7; i++) {
        if (x < func_02013048(i)) {
            s32 j = i - 1;
            if (j < 0) {
                j = 0;
            }
            func_0206c650(p1->f14, func_02013048(j));
            return;
        }
    }
    func_0206c650(p1->f14, 0);
}

#pragma thumb reset
