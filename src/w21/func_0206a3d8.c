#include <nitro/types.h>
BOOL func_0206a140(void *vm);
void func_0206c500(void *vm, BOOL v);
#pragma thumb on
void func_0206a3d8(void *vm) {
    BOOL a = func_0206a140(vm);
    BOOL b = func_0206a140(vm);
    func_0206c500(vm, a || b);
}
#pragma thumb reset
