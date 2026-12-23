#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
    u32 type;
} UnkVar_0206c6a0;

void ScriptVariant_Release(UnkVar_0206c6a0 *v);
void ScriptValue_ctorPointer(u32 *out, void *p);

void ScriptVariant_SetConstString(UnkVar_0206c6a0 *v, void *p) {
    u32 h;
    ScriptVariant_Release(v);
    v->type = 6;
    ScriptValue_ctorPointer(&h, p);
    v->v = h;
}

#pragma thumb reset
