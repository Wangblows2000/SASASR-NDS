#include <nitro/types.h>

#pragma thumb on

s32 func_0206a140(void *vm);
s32 func_0206a150(void *vm);
void func_0206c524(void *vm, s32 v);

void func_0206a8fc(void *vm) {
    s32 a = func_0206a140(vm);
    s32 b = func_0206a150(vm);
    func_0206c524(vm, b * a);
}

#pragma thumb reset
