#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206ccb4;
typedef struct {
    s32 n;
    u32 f4;
    UnkVar_0206ccb4 *e;
} UnkTab_0206ccb4;
typedef struct {
    u32 a;
} UnkVal_0206ccb4;
s32 ScriptVariant_ToInt(UnkVar_0206ccb4 *key);
void ScriptVariant_Assign(UnkVar_0206ccb4 *dst, UnkVar_0206ccb4 *src);
#pragma thumb on
BOOL ScriptArrayType_GetElement(void *self, UnkVal_0206ccb4 v, UnkVar_0206ccb4 *key, UnkVar_0206ccb4 *out) {
    UnkTab_0206ccb4 *t = (UnkTab_0206ccb4 *)v.a;
    s32 i = ScriptVariant_ToInt(key);
    if (i < 0 || i >= t->n) {
        return FALSE;
    }
    ScriptVariant_Assign(out, &t->e[i]);
    return TRUE;
}
#pragma thumb reset
