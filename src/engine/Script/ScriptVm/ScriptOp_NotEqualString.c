#include <nitro/types.h>
#include "w15/var.h"
void ScriptOp_PopString(UnkVar_w15 *out, void *vm);
s32 strcmp(const char *a, const char *b);
void ScriptVm_PushInt(void *vm, BOOL v);
#pragma thumb on
void ScriptOp_NotEqualString(void *vm) {
    UnkVar_w15 a;
    UnkVar_w15 b;
    ScriptOp_PopString(&a, vm);
    ScriptOp_PopString(&b, vm);
    ScriptVm_PushInt(vm, strcmp((const char *)b.a, (const char *)a.a) != 0);
    ScriptVariant_dtor(&b);
    ScriptVariant_dtor(&a);
}
#pragma thumb reset
