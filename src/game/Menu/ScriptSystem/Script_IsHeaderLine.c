#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

u32 strlen(const char *s);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_IsHeaderLine(s32 p0, UnkStruct_w15arg *p1) {
    char *s = *(char **)p1->val;
    u32 len;
    if (!s) {
        ScriptVariant_SetInt(p1->f14, FALSE);
    } else if ((len = strlen(s)) < 2) {
        ScriptVariant_SetInt(p1->f14, FALSE);
    } else {
        u32 last = len - 1;
        if (s[len - 2] == '$' && s[last] == 'h') {
            ScriptVariant_SetInt(p1->f14, TRUE);
        } else {
            ScriptVariant_SetInt(p1->f14, FALSE);
        }
    }
}
#pragma thumb reset
