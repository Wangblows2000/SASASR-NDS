#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

void ScriptVariant_SetInt(void *p, s32 v);

void Script_IsStringBlank(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    do {
        if (*s > 0x20 && *s != 0x7f) {
            ScriptVariant_SetInt(p1->f14, 0);
            return;
        }
        s++;
    } while (*s != 0);
    ScriptVariant_SetInt(p1->f14, 1);
}

#pragma thumb reset
