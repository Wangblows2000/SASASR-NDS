#include <nitro/types.h>
typedef struct { u32 v; } UnkVal_0206a698;
typedef struct {
    u8 pad0[0xc];
    UnkVal_0206a698 *vals;
    u8 *types;
    u8 pad14[2];
    u16 sp;
} UnkVm_0206a698;
void ScriptVm_GrowStack(UnkVm_0206a698 *vm);
void ScriptValue_AddRef(u32 v, u8 t);
#pragma thumb on
void ScriptVm_PushStackValue(UnkVm_0206a698 *vm, u32 idx) {
    ScriptVm_GrowStack(vm);
    vm->vals[vm->sp] = vm->vals[idx];
    vm->types[vm->sp] = vm->types[idx];
    ScriptValue_AddRef(vm->vals[idx].v, vm->types[idx]);
    vm->sp++;
}
#pragma thumb reset
