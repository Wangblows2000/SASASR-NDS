#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206cc28;
typedef struct {
    s32 n;
} UnkTab_0206cc28;
typedef struct {
    u32 a;
} UnkVal_0206cc28;
void ScriptArrayType_CreateArray(void *self, void *vm, s32 n);
void ScriptArrayType_SetAt(void *self, void *vm, s32 i, UnkVar_0206cc28 *v);
void ScriptVariant_dtor(UnkVar_0206cc28 *v);
#pragma thumb on
BOOL ScriptArrayType_GetKeys(void *self, UnkVal_0206cc28 v, void *vm) {
    UnkTab_0206cc28 *t = (UnkTab_0206cc28 *)v.a;
    s32 i;
    UnkVar_0206cc28 tmp;
    ScriptArrayType_CreateArray(self, vm, t->n);
    for (i = 0; i < t->n; i++) {
        tmp.type = 2;
        tmp.a = i;
        ScriptArrayType_SetAt(self, vm, i, &tmp);
        ScriptVariant_dtor(&tmp);
    }
    return TRUE;
}
#pragma thumb reset
