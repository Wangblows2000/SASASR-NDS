#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 data_02118c0c[];
void *func_02064ca4(void *p, s32 a, s32 b);
void *func_0206c9c0(void *s);
void func_0206c6e0(void *dst, void *s);

void func_02055f68(s32 p0, UnkStruct_w15arg *p1) {
    void *s = func_02064ca4(data_02118c0c, p1->val[0], p1->val[1]);
    if (s != NULL) {
        func_0206c6e0(p1->f14, func_0206c9c0(s));
    }
}

#pragma thumb reset
