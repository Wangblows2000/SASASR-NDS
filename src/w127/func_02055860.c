#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

u32 func_020e378c(const char *s);
void func_0206c650(void *p, s32 v);

void func_02055860(s32 p0, UnkStruct_w15arg *p1) {
    char *s = *(char **)p1->val;
    u32 len;
    if (!s) {
        func_0206c650(p1->f14, FALSE);
    } else if ((len = func_020e378c(s)) < 2) {
        func_0206c650(p1->f14, FALSE);
    } else {
        u32 last = len - 1;
        if (s[len - 2] == '$' && s[last] == 'h') {
            func_0206c650(p1->f14, TRUE);
        } else {
            func_0206c650(p1->f14, FALSE);
        }
    }
}
#pragma thumb reset
