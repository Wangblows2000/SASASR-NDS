#include <nitro/types.h>
#include "w15/var.h"
void ScriptOp_PopString(UnkVar_w15 *out, void *vm);
void ScriptVm_PushVariant(void *vm, UnkVar_w15 *v);
#pragma thumb on
void ScriptOp_ToString(void *vm) {
    UnkVar_w15 t;
    ScriptOp_PopString(&t, vm);
    ScriptVm_PushVariant(vm, &t);
    ScriptVariant_dtor(&t);
}
#pragma thumb reset
