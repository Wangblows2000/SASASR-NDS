#include <nitro/types.h>
float ScriptOp_PopFloat(void *vm);
void ScriptVm_PushInt(void *vm, BOOL v);
#pragma thumb on
void ScriptOp_GreaterEqualFloat(void *vm) {
    float a = ScriptOp_PopFloat(vm);
    float b = ScriptOp_PopFloat(vm);
    ScriptVm_PushInt(vm, b >= a);
}
#pragma thumb reset
