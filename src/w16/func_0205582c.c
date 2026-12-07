#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

void func_0206c68c(void *dst, s32 n);

void func_0205582c(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    s32 n = 1;
    if (*s != 0) {
        do {
            if (*s == '$' && s[1] == 'n') {
                n++;
            }
            s++;
        } while (*s != 0);
    }
    func_0206c68c(p1->f14, n);
}

#pragma thumb reset
