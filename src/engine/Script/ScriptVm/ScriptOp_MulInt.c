#include <nitro/types.h>

#pragma thumb on

s32 ScriptOp_PopInt(void *vm);

void ScriptVm_PushInt(void *vm, s32 v);

void ScriptOp_MulInt(void *vm) {
    s32 a = ScriptOp_PopInt(vm);
    s32 b = ScriptOp_PopInt(vm);
    ScriptVm_PushInt(vm, b * a);
}

#pragma thumb reset
