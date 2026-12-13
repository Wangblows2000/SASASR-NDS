#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

u32 func_020e378c(const char *s);
void func_0206c6bc(void *dst, char *s);

void func_02055554(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    s[(u32)(func_020e378c(s) - 1)] = 0;
    func_0206c6bc(p1->f14, s);
}

#pragma thumb reset
