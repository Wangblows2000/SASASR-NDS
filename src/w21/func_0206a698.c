#include <nitro/types.h>
typedef struct { u32 v; } UnkVal_0206a698;
typedef struct {
    u8 pad0[0xc];
    UnkVal_0206a698 *vals;
    u8 *types;
    u8 pad14[2];
    u16 sp;
} UnkVm_0206a698;
void func_0206c460(UnkVm_0206a698 *vm);
void func_0206c1e8(u32 v, u8 t);
#pragma thumb on
void func_0206a698(UnkVm_0206a698 *vm, u32 idx) {
    func_0206c460(vm);
    vm->vals[vm->sp] = vm->vals[idx];
    vm->types[vm->sp] = vm->types[idx];
    func_0206c1e8(vm->vals[idx].v, vm->types[idx]);
    vm->sp++;
}
#pragma thumb reset
