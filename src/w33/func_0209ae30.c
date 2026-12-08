#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void func_0209ae30(W33Arr *a) {
    s32 i;
    for (i = 0; i < a->count; i++) {
        func_0209adb0(a, i);
    }
    func_0209c69c(a->list);
    func_0209c69c(a);
}

#pragma thumb reset
