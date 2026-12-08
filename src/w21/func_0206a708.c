#include <nitro/types.h>
typedef struct {
    u8 pad0[0xc];
    u32 *vals;
    u8 *types;
    u8 pad14[2];
    u16 sp;
} UnkVm_0206a708;
void func_0206c21c(u32 v, u8 t);
#pragma thumb on
void func_0206a708(UnkVm_0206a708 *vm, u32 n) {
    while (n-- != 0) {
        vm->sp--;
        func_0206c21c(vm->vals[vm->sp], vm->types[vm->sp]);
    }
}
#pragma thumb reset
