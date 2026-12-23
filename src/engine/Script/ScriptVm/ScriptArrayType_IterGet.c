#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206cc7c;
typedef struct {
    s32 n;
    u32 f4;
    UnkVar_0206cc7c *e;
} UnkTab_0206cc7c;
typedef struct {
    u32 a;
} UnkVal_0206cc7c;
void ScriptVariant_SetInt(UnkVar_0206cc7c *out, s32 x);
void ScriptVariant_Assign(UnkVar_0206cc7c *dst, UnkVar_0206cc7c *src);
#pragma thumb on
BOOL ScriptArrayType_IterGet(void *self, UnkVal_0206cc7c v, s32 idx, UnkVar_0206cc7c *key, UnkVar_0206cc7c *val) {
    UnkTab_0206cc7c *t = (UnkTab_0206cc7c *)v.a;
    if (idx >= 0 && idx < t->n) {
        ScriptVariant_SetInt(key, idx);
        ScriptVariant_Assign(val, &t->e[idx]);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
