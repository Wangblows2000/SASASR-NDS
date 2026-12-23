#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopUint(void *vm);

void ScriptVm_PushUint(void *vm, s32 v);

void ScriptOp_MulUint(void *vm) {
    s32 a = ScriptOp_PopUint(vm);
    s32 b = ScriptOp_PopUint(vm);
    ScriptVm_PushUint(vm, b * a);
}

#pragma thumb reset
