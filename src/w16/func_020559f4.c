#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 data_02118c0c[];
void func_02064ac0(void *p, s32 a, s32 b, s32 c, u8 d, BOOL e);

void func_020559f4(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    if (p1->mode > 4) {
        func_02064ac0(data_02118c0c, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], v[4] != 0);
    } else {
        func_02064ac0(data_02118c0c, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], TRUE);
    }
}

#pragma thumb reset
