#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

void ScriptVariant_SetString(void *dst, char *s);

void Script_ToUpper(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    char *p = s;
    if (*p != 0) {
        do {
            char c = *p;
            if (c >= 'a' && c <= 'z') {
                *p = c - 0x20;
            }
            p++;
        } while (*p != 0);
    }
    ScriptVariant_SetString(p1->f14, s);
}

#pragma thumb reset
