#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 data_02118c0c[];
void func_02037fe0(s32 a);
void func_02037ff8(void);
void func_02064a0c(void *p, s32 a, s32 b, u8 c);

void func_02055964(s32 p0, UnkStruct_w15arg *p1) {
    func_02037fe0(1);
    func_02064a0c(data_02118c0c, p1->val[0], 1, p1->val[1]);
    func_02037ff8();
}

#pragma thumb reset
