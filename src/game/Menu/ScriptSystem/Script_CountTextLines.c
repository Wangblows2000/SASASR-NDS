#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

void ScriptVariant_SetUlong(void *dst, s32 n);

void Script_CountTextLines(s32 p0, UnkStruct_w15arg *p1) {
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
    ScriptVariant_SetUlong(p1->f14, n);
}

#pragma thumb reset
