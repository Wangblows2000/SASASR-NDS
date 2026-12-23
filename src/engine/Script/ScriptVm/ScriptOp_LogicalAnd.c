#include <nitro/types.h>
BOOL ScriptOp_PopInt(void *vm);
void ScriptVm_PushInt(void *vm, BOOL v);
#pragma thumb on
void ScriptOp_LogicalAnd(void *vm) {
    BOOL a = ScriptOp_PopInt(vm);
    BOOL b = ScriptOp_PopInt(vm);
    ScriptVm_PushInt(vm, a && b);
}
#pragma thumb reset
