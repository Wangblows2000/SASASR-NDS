#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

u32 strlen(const char *s);
void ScriptVariant_SetString(void *dst, char *s);

void Script_RemoveLastChar(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    s[(u32)(strlen(s) - 1)] = 0;
    ScriptVariant_SetString(p1->f14, s);
}

#pragma thumb reset
