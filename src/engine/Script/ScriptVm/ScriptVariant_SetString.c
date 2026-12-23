#include <nitro/types.h>
typedef struct {
    u32 a;
    u32 b;
} UnkVar_0206c6bc;
typedef struct {
    u32 p;
} UnkStr_0206c6bc;
void ScriptVariant_Release(UnkVar_0206c6bc *v);
void ScriptVariant_AddRef(UnkVar_0206c6bc *v);
UnkStr_0206c6bc *ScriptValue_ctorText(UnkStr_0206c6bc *out, s32 x);
#pragma thumb on
void ScriptVariant_SetString(UnkVar_0206c6bc *v, s32 x) {
    UnkStr_0206c6bc s;
    ScriptVariant_Release(v);
    v->b = 5;
    ScriptValue_ctorText(&s, x);
    v->a = s.p;
    ScriptVariant_AddRef(v);
}
#pragma thumb reset
