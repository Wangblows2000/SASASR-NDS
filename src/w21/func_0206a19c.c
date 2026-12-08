#include <nitro/types.h>
#include "w15/var.h"
void func_0206a158(UnkVar_w15 *out, void *vm);
void func_0206c5a0(void *vm, UnkVar_w15 *v);
#pragma thumb on
void func_0206a19c(void *vm) {
    UnkVar_w15 t;
    func_0206a158(&t, vm);
    func_0206c5a0(vm, &t);
    func_0206c784(&t);
}
#pragma thumb reset
