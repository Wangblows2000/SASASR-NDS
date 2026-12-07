#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

void func_0206c650(void *p, s32 v);

void func_0205567c(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    do {
        if (*s > 0x20 && *s != 0x7f) {
            func_0206c650(p1->f14, 0);
            return;
        }
        s++;
    } while (*s != 0);
    func_0206c650(p1->f14, 1);
}

#pragma thumb reset
