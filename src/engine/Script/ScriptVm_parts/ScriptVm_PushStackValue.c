#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"

typedef struct UnkVm_0206c460 UnkVm_0206c460;

#pragma thumb on
void ScriptVm_PushStackValue(UnkVm_0206a698 *vm, u32 idx) {
    ScriptVm_GrowStack((UnkVm_0206c460 *)vm);
    vm->vals[vm->sp] = vm->vals[idx];
    vm->types[vm->sp] = vm->types[idx];
    ((void (*)(u32, u8))ScriptValue_AddRef)(vm->vals[idx].v, vm->types[idx]);
    vm->sp++;
}
#pragma thumb reset
