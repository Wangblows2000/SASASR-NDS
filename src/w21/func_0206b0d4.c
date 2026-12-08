#include <nitro/types.h>
float func_0206a148(void *vm);
void func_0206c500(void *vm, BOOL v);
#pragma thumb on
void func_0206b0d4(void *vm) {
    float a = func_0206a148(vm);
    float b = func_0206a148(vm);
    func_0206c500(vm, b != a);
}
#pragma thumb reset
